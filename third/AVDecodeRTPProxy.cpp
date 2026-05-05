#include "StdAfx.h"
#include "AVDecodeRTPProxy.h"
#include "RtpLib.h"
#include "Sdp.h"
#include "AVDecode.h"
#include "log.h"

CAVDecodeRTPProxy* CAVDecodeRTPProxy::m_pInstance;
CAVDecodeRTPProxy::CAVDecodeRTPProxy(void)
: m_bInitialize(false)
{
	m_mapOpenIDDevPlayInfo.clear();
	InitializeCriticalSection(&m_crMapOpenIDDevPlayInfo);
	InitializeCriticalSection(&m_crMapOpenIDRTCPTimeoutFunc);
}

CAVDecodeRTPProxy::~CAVDecodeRTPProxy(void)
{
}


CAVDecodeRTPProxy* CAVDecodeRTPProxy::Instance()
{
	if (m_pInstance == NULL)
	{
		m_pInstance = new CAVDecodeRTPProxy;
	}

	return m_pInstance;
}

int CAVDecodeRTPProxy::OpenServer(tagDevInfo devInfo,HWND hWnd,int& nLocalPort)
{
	int nPort = 0;
	CLog::GetInstance()->Print("OpenServer Begin: devInfo localip is %s ,decodeTag is %d, hwnd is %d", devInfo.strLocalIp.c_str(),devInfo.nDecodeTag, hWnd);

	int nLocalRTPOpenID = RTP_OpenServer(0,(char*)devInfo.strLocalIp.c_str(),&nPort,0);

	if (nLocalRTPOpenID >= 0)
	{
		nLocalPort = nPort;
	}
	else
	{
		CLog::GetInstance()->Print("OpenServer: RTP_OpenServer Failed");
		return -1;
	}

	tagDevPlayInfo* playInfo = new tagDevPlayInfo;

	playInfo->hWnd = hWnd;
	playInfo->nDecodeTag = devInfo.nDecodeTag;
	EnterCriticalSection(&m_crMapOpenIDDevPlayInfo);
	m_mapOpenIDDevPlayInfo.insert(std::map<int,tagDevPlayInfo*>::value_type(nLocalRTPOpenID, playInfo));
	LeaveCriticalSection(&m_crMapOpenIDDevPlayInfo);

	CLog::GetInstance()->Print("OpenServer End: devInfo localip is %s , hwnd is %d, localport is %d", devInfo.strLocalIp.c_str(), hWnd, nPort);

	return nLocalRTPOpenID;

}

bool CAVDecodeRTPProxy::CloseServer(int nOpenID)
{
	CLog::GetInstance()->Print("CloseServer Begin: openid is %d ", nOpenID);

	EnterCriticalSection(&m_crMapOpenIDDevPlayInfo);
	std::map<int,tagDevPlayInfo*>::iterator iter = m_mapOpenIDDevPlayInfo.find(nOpenID);
	if (iter == m_mapOpenIDDevPlayInfo.end())
	{
		LeaveCriticalSection(&m_crMapOpenIDDevPlayInfo);
		CLog::GetInstance()->Print("CloseServer: can't find DevPlayInfo by openid %d ", nOpenID);
		return false;
	}

	tagDevPlayInfo* pPlayInfo = iter->second;

	if (NULL != pPlayInfo->hDecodeHandle)
	{
		if (FALSE == CAvDecodeInstance::GetDecoderInstance()->Stop(pPlayInfo->nDecodeTag, pPlayInfo->hDecodeHandle))
		{
			CLog::GetInstance()->Print("CloseServer: openid is %d Stop Failed", nOpenID);
		}
		
		if (FALSE == CAvDecodeInstance::GetDecoderInstance()->StreamClose(pPlayInfo->nDecodeTag, pPlayInfo->hDecodeHandle))
		{
			CLog::GetInstance()->Print("OnPlay openid is %d, decode StreamClose failed", nOpenID);
		}

		if (FALSE == CAvDecodeInstance::GetDecoderInstance()->DestroyHandle(pPlayInfo->nDecodeTag,pPlayInfo->hDecodeHandle))
		{
			CLog::GetInstance()->Print("OnPlay openid is %d, decode destroy handle failed", nOpenID);
		}
	}
	else
	{
		CLog::GetInstance()->Print("CloseServer : pPlayInfo->hDecodeHandle is NULL ");
	}
	delete iter->second;
	m_mapOpenIDDevPlayInfo.erase(iter);
	LeaveCriticalSection(&m_crMapOpenIDDevPlayInfo);

	EnterCriticalSection(&m_crMapOpenIDRTCPTimeoutFunc);
	std::map<int,RecvMsg>::iterator iterFunc = m_mapRtpOpenIDRtcpTimeoutFunc.find(nOpenID);
	if (iterFunc != m_mapRtpOpenIDRtcpTimeoutFunc.end())
	{
		m_mapRtpOpenIDRtcpTimeoutFunc.erase(iterFunc);
	}

	LeaveCriticalSection(&m_crMapOpenIDRTCPTimeoutFunc);

	CLog::GetInstance()->Print("CloseServer End: openid is %d ", nOpenID);

	return RTP_CloseServer(nOpenID);
}

bool CAVDecodeRTPProxy::Initiallize()
{
	SYSTEMTIME sysTime;
	GetLocalTime(&sysTime);
	char chFileName[256] = {0};
	sprintf(chFileName, "AVDecodeRTPProxy%d%d%d%d%d%d.txt", sysTime.wYear, sysTime.wMonth, sysTime.wDay, sysTime.wHour, sysTime.wMinute, sysTime.wSecond);
	
	if (m_bInitialize)
	{
		CLog::GetInstance()->Print("CAVDecodeRTPProxy Already Initialize");
		return true;
	}

	if (false == RTP_Initialize())
	{
		CLog::GetInstance()->Print("RTP_Initialize Failed");
		return false;
	}

	if (false == RTP_SetPortRange(3000,4000))
	{
		CLog::GetInstance()->Print("RTP_SetPortRange Failed");
		return false;
	}

	if (false == SDP_Initialize())
	{
		CLog::GetInstance()->Print("SDP_Initialize Failed");
		return false;
	}

	m_bInitialize = true;
	return true;
}

bool CAVDecodeRTPProxy::Unitiallize()
{
	CLog::GetInstance()->Print("Unitiallize Begin");
	if (false == RTP_Uninitialize())
	{
		CLog::GetInstance()->Print("RTP_Uninitialize Failed");
		return false;
	}

	if (false == RTP_SetPortRange(3000,4000))
	{
		CLog::GetInstance()->Print("RTP_SetPortRange Failed");
		return false;
	}

	if (false == SDP_Uninitialize())
	{
		CLog::GetInstance()->Print("SDP_Initialize Failed");
		return false;
	}

	//CAvDecodeInstance::GetDecoderInstance()->Uninitialize();

	//CLog::GetInstance()->Print("Unitiallize End");
	return true;
}

bool CAVDecodeRTPProxy::StartPlay(int nOpenID,tagDevInfo devInfo, int nPlayType)
{

	CLog::GetInstance()->Print("StartPlay Begin: openid is %d, rtpdestAddress is %s, rtpDstProt is %d, playType is %d", nOpenID, devInfo.strRTPDstAddress.c_str(), devInfo.nRTPDstPort, nPlayType);

	EnterCriticalSection(&m_crMapOpenIDDevPlayInfo);
	std::map<int,tagDevPlayInfo*>::iterator iter = m_mapOpenIDDevPlayInfo.find(nOpenID);
	if (iter == m_mapOpenIDDevPlayInfo.end())
	{
		LeaveCriticalSection(&m_crMapOpenIDDevPlayInfo);
		return false;
	}

	LeaveCriticalSection(&m_crMapOpenIDDevPlayInfo);

	if(false == RTP_AddRTPSourceAddr(nOpenID, const_cast<char*>(devInfo.strRTPDstAddress.c_str()), devInfo.nRTPDstPort))
	{
		CLog::GetInstance()->Print("RTSPS_RequestOut SETUP RTP_AddRTPSourceAddr Failed");
		return false;
	}

	if (false == RTP_AddRTPDestAddr(nOpenID, const_cast<char*>(devInfo.strRTPDstAddress.c_str()), devInfo.nRTPDstPort))
	{
		CLog::GetInstance()->Print("RTP_AddRTPDestAddr SETUP RTP_AddRTPSourceAddr Failed");
		return false;
	}

	if (false == RTP_SetRTPRecvCallback(nOpenID, CAVDecodeRTPProxy::RTP_RecvRTPCBFunc, (void*)this))
	{
		CLog::GetInstance()->Print("RTSPS_RequestOut SETUP RTP_SetRTPRecvCallback Failed");
		return false;
	}

	if (false == RTP_SetRTCPRecvCallback(nOpenID, CAVDecodeRTPProxy::RTP_RecvRTCPCBFunc, (void*)this))
	{
		CLog::GetInstance()->Print("RTSPS_RequestOut SETUP RTP_SetRTCPRecvCallback Failed");
		return false;
	}


	if ( false == RTP_SetRTCPTimeOutCallback(nOpenID, CAVDecodeRTPProxy::RTP_RecvRTCPTimeOutCBFunc,60,60,(void*)this))
	{
		CLog::GetInstance()->Print("RTSPS_RequestOut SETUP RTP_SetRTCPTimeOutCallback Failed");
		return false;
	}

	if (false == CAvDecodeInstance::GetDecoderInstance()->LoadAVDecode(devInfo.nDecodeTag))
	{
		CLog::GetInstance()->Print("RTSPS_RequestOut AVDecode LoadAVDecode error , decodetag is %d ", devInfo.nDecodeTag);
		return false;
	}

	HANDLE hHandle =  CAvDecodeInstance::GetDecoderInstance()->CreateHandle(devInfo.nDecodeTag);
	if (NULL == hHandle)
	{
		CLog::GetInstance()->Print("RTSPS_RequestOut AVDecode CreateHandle Failed, decodetag is %d", devInfo.nDecodeTag);
		return false;
	}

	tagDevPlayInfo* pPlayInfo = iter->second;		
	pPlayInfo->hDecodeHandle = hHandle;
	
	BYTE spsTmp[1024] = {0};
	int nChangeLen = ChangeSPS(devInfo.strSpsInfo.c_str(),spsTmp);
	if (false == CAvDecodeInstance::GetDecoderInstance()->StreamOpen(devInfo.nDecodeTag, hHandle, (char*)spsTmp, nChangeLen,nPlayType,0))
	{						
		CLog::GetInstance()->Print("RTSPS_RequestOut AVDecode SETUP StreamOpen Failed,error is %d,spslen is %d,changelen is %d",CAvDecodeInstance::GetDecoderInstance()->GetLastError(devInfo.nDecodeTag, hHandle), devInfo.strSpsInfo.length(),nChangeLen);
		return false;
	}

	if (false == CAvDecodeInstance::GetDecoderInstance()->StreamSetPlayBuffer(devInfo.nDecodeTag, hHandle, 2 * 1024 * 1024))
	{
		CLog::GetInstance()->Print("RTSPS_RequestOut AVDecode SETUP StreamSetPlayBuffer Failed,error is %d",CAvDecodeInstance::GetDecoderInstance()->GetLastError(devInfo.nDecodeTag, hHandle));
		return false;
	}

	CLog::GetInstance()->Print("StartPlay End: openid is %d, rtpdestAddress is %s, rtpDstProt is %d, playType is %d,hDecodeandle is %d", nOpenID, devInfo.strRTPDstAddress.c_str(), devInfo.nRTPDstPort, nPlayType,hHandle);

	return true;
}


bool CAVDecodeRTPProxy::OptionPlay(int nOpenID,tagOptionInfo tOptionInfo)
{
	CLog::GetInstance()->Print("OptionPlay Begin: nOpenID is %d, optiontype is %d", nOpenID, tOptionInfo.nType);
	EnterCriticalSection(&m_crMapOpenIDDevPlayInfo);
	std::map<int,tagDevPlayInfo*>::iterator iter = m_mapOpenIDDevPlayInfo.find(nOpenID);
	if (iter == m_mapOpenIDDevPlayInfo.end())
	{
		LeaveCriticalSection(&m_crMapOpenIDDevPlayInfo);
		CLog::GetInstance()->Print("can't find devinfo by openID", nOpenID);
		return false;
	}

	LeaveCriticalSection(&m_crMapOpenIDDevPlayInfo);
	tagDevPlayInfo* pPlayInfo = iter->second;
	switch(tOptionInfo.nType)
	{
	case EM_PLAY:
		{
			if (false == CAvDecodeInstance::GetDecoderInstance()->Play(pPlayInfo->nDecodeTag,pPlayInfo->hDecodeHandle, pPlayInfo->hWnd))
			{
				CLog::GetInstance()->Print("OptionPlay: Play Failed, error is %d", CAvDecodeInstance::GetDecoderInstance()->GetLastError(pPlayInfo->nDecodeTag, pPlayInfo->hDecodeHandle));
				return false;
			}
			
			pPlayInfo->bPlay = true;
			break;
		}
	case EM_PLAY_PLAYBYPOS:
		{
			if (false == CAvDecodeInstance::GetDecoderInstance()->StreamResetBuffer(pPlayInfo->nDecodeTag, pPlayInfo->hDecodeHandle))
			{
				CLog::GetInstance()->Print("OptionPlay: EM_PLAY_PLAYBYPOS StreamResetBuffer Failed, error is %d", CAvDecodeInstance::GetDecoderInstance()->GetLastError(pPlayInfo->nDecodeTag, pPlayInfo->hDecodeHandle));
				return false;
			}
			break;
		}
	case EM_PAUSE:
		{
			if(false == CAvDecodeInstance::GetDecoderInstance()->Pause(pPlayInfo->nDecodeTag,pPlayInfo->hDecodeHandle, true))
			{
				CLog::GetInstance()->Print("OptionPlay: Pause Failed, error is %d", CAvDecodeInstance::GetDecoderInstance()->GetLastError(pPlayInfo->nDecodeTag, pPlayInfo->hDecodeHandle));
				return false;
			}

			pPlayInfo->bPlay = false;
			break;
		}
	case EM_FAST:
		{
			if(false == CAvDecodeInstance::GetDecoderInstance()->Fast(pPlayInfo->nDecodeTag, pPlayInfo->hDecodeHandle))
			{
				CLog::GetInstance()->Print("OptionPlay: Fast Failed, error is %d", CAvDecodeInstance::GetDecoderInstance()->GetLastError(pPlayInfo->nDecodeTag, pPlayInfo->hDecodeHandle));
				return false;
			}
			break;
		}
	case EM_SLOW:
		{
			if(false == CAvDecodeInstance::GetDecoderInstance()->Slow(pPlayInfo->nDecodeTag, pPlayInfo->hDecodeHandle))
			{
				CLog::GetInstance()->Print("OptionPlay: Slow Failed, error is %d", CAvDecodeInstance::GetDecoderInstance()->GetLastError(pPlayInfo->nDecodeTag, pPlayInfo->hDecodeHandle));
				return false;
			}
			break;
		}
	default:
		{
			CLog::GetInstance()->Print("Don't support the option, optiontype is %d", tOptionInfo.nType);
			break;
		}
	}

	CLog::GetInstance()->Print("OptionPlay End: nOpenID is %d, optiontype is %d", nOpenID, tOptionInfo.nType);
	return true;
}

int CAVDecodeRTPProxy::ChangeSPS(const char * strsps,BYTE *sps)
{
	int len = strlen(strsps);
	if(len == 0)
		return 0;
	string cstr = strsps;
	string tmp = "";
	for(int i = 0;i<len/2;i++)
	{

		//tmp = cstr.Mid(i*2,2);
		tmp = cstr.substr(i*2,2);
		int bit = atoi(tmp.c_str());

		sscanf(tmp.c_str(),"%02X ",&bit);
		sps[i] = bit;
	}
	return len/2;
}

void CAVDecodeRTPProxy::SetRecvMsgCallBack(int nOpenID,RecvMsg Recvfunc)
{
	CLog::GetInstance()->Print("SetRecvMsgCallBack Begin: openid is %d", nOpenID);
	if (Recvfunc == NULL)
	{
		CLog::GetInstance()->Print("SetRecvMsgCallBack : openid is %d, Recvfunc is NULL", nOpenID, Recvfunc);
		return ;
	}
	EnterCriticalSection(&m_crMapOpenIDRTCPTimeoutFunc);
	std::map<int,RecvMsg>::iterator iter = m_mapRtpOpenIDRtcpTimeoutFunc.find(nOpenID);
	if (iter == m_mapRtpOpenIDRtcpTimeoutFunc.end())
	{
		m_mapRtpOpenIDRtcpTimeoutFunc.insert(std::map<int,RecvMsg>::value_type(nOpenID, Recvfunc));
	}
	else
	{
		CLog::GetInstance()->Print("the openid %d func is existed!!!", nOpenID);
	}
	LeaveCriticalSection(&m_crMapOpenIDRTCPTimeoutFunc);

	CLog::GetInstance()->Print("SetRecvMsgCallBack End: openid is %d", nOpenID);

}

void CAVDecodeRTPProxy::InputData(int decodeTag,HANDLE hHandle, TStreamDataParams* pStreamInData)
{
	//CLog::GetInstance()->Print("Input Data Thread id is %d£¬[%d,%d]", GetThreadId(GetCurrentThread()), decodeTag, hHandle, pStreamInData->nSize);
	
	if (false == CAvDecodeInstance::GetDecoderInstance()->StreamInputData(decodeTag, hHandle, pStreamInData))
	{
		CLog::GetInstance()->Print("CAVDecodeRTPProxy::InputData Failed");
	}

}

RecvMsg CAVDecodeRTPProxy::GetRTCPTimeOutFuncByOpenID(int nOpenID)
{
	EnterCriticalSection(&m_crMapOpenIDRTCPTimeoutFunc);
	std::map<int,RecvMsg>::iterator iter = m_mapRtpOpenIDRtcpTimeoutFunc.find(nOpenID);
	if (iter != m_mapRtpOpenIDRtcpTimeoutFunc.end())
	{
		LeaveCriticalSection(&m_crMapOpenIDRTCPTimeoutFunc);
		return iter->second;
	}
	
	CLog::GetInstance()->Print("GetRTCPTimeOutFuncByOpenID:Can't find RTCPTimeoutFunc by openid %d", nOpenID);
	LeaveCriticalSection(&m_crMapOpenIDRTCPTimeoutFunc);
	return NULL;
}

tagDevPlayInfo* CAVDecodeRTPProxy::GetDevPlayInfoByOpenID(int nOpenID)
{
	EnterCriticalSection(&m_crMapOpenIDDevPlayInfo);
	std::map<int,tagDevPlayInfo*>::iterator iter = m_mapOpenIDDevPlayInfo.find(nOpenID);
	if (iter != m_mapOpenIDDevPlayInfo.end())
	{
		LeaveCriticalSection(&m_crMapOpenIDDevPlayInfo);
		return iter->second;
	}
	CLog::GetInstance()->Print("GetDevPlayInfoByOpenID:Can't find playDevInfo by openid %d", nOpenID);
	LeaveCriticalSection(&m_crMapOpenIDDevPlayInfo);
	return NULL;
}

void CAVDecodeRTPProxy::RTP_RecvRTPCBFunc(int nOpenID, int nClientID, unsigned int nSeqNo, int nPayLoadType, char * szPacketData, int nPacketLen, int nTimeStamp, void*pUser)
{
#if 0//_DEBUG
	CLog::GetInstance()->Print("RTP_RecvRTPCBFunc Begin: openid is %d, payloadtype is %d", nOpenID, nPayLoadType);

	static FILE *pFile = NULL;
	if (NULL == pFile)
	{
		fopen_s(&pFile,"dat.dat","w+b");
	}
	
	if (pFile)
	{
		fwrite(szPacketData,nPacketLen,1,pFile);
	}
#endif

	if (pUser == NULL)
	{
		CLog::GetInstance()->Print("RTP_RecvRTPCBFunc user is NULL");
		return ;
	}



	CAVDecodeRTPProxy* pAVDeoceRtpProxy = (CAVDecodeRTPProxy*)pUser;
	tagDevPlayInfo* pPlayInfo = pAVDeoceRtpProxy->GetDevPlayInfoByOpenID(nOpenID);
	if (NULL != pPlayInfo)
	{

		if (NULL != pPlayInfo /*&& pPlayInfo->bPlay == true*/)
		{
			TStreamDataParams tStreamData;

			tStreamData.pBuffer = (BYTE*)szPacketData;
			tStreamData.nSize = nPacketLen;
			tStreamData.nReserved1 = 0;
			tStreamData.nReserved2 = 0;
			pAVDeoceRtpProxy->InputData(pPlayInfo->nDecodeTag, pPlayInfo->hDecodeHandle, &tStreamData);
		
		}
		else
		{
			CLog::GetInstance()->Print("bPlay is False\r\n\r\n\r\n\r\n");
		}

	}
	return ;
}

void CAVDecodeRTPProxy::RTP_RecvRTCPTimeOutCBFunc(int nOpenID, char * szDestIPAddr, int nDestPort, void* pUser)
{
	CLog::GetInstance()->Print("RTP_RecvRTCPTimeOutCBFunc Begin: openid is %d, dstip is %s, destport %d", nOpenID, szDestIPAddr, nDestPort);
	if (pUser == NULL)
	{
		CLog::GetInstance()->Print("RTP_RecvRTCPTimeOutCBFunc user is NULL");
		return ;
	}
	CAVDecodeRTPProxy* pAVDecodeProxy = (CAVDecodeRTPProxy*)pUser;
	
	RecvMsg func = pAVDecodeProxy->GetRTCPTimeOutFuncByOpenID(nOpenID);

	if (func != NULL)
	{
		tagMsgInfo tMsgInfo;
		tMsgInfo.nOpenID = nOpenID;
		tMsgInfo.nType = 0;
		func(tMsgInfo);

	}
	else
	{
		CLog::GetInstance()->Print("RTP_RecvRTCPTimeOutCBFunc: can't find RTCPTimeOut Func, open id is %d", nOpenID);
	}

	CLog::GetInstance()->Print("RTP_RecvRTCPTimeOutCBFunc End: openid is %d, dstip is %s, destport %d", nOpenID, szDestIPAddr, nDestPort);

	return ;

}

void CAVDecodeRTPProxy::RTP_RecvRTCPCBFunc(int nOpenID, int nClientID, char * szPacketData, int nPacketLen, void*pUser)
{
	//CLog::GetInstance()->Print("RTP_RecvRTCPCBFunc open id is %d", nOpenID);
	return;
}

