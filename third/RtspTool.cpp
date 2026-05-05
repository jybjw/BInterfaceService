#include "StdAfx.h"
#include "RtspTool.h"
#include "CPtsLog.h"
#include "Sdp.h"
#include "log.h"

CRtspTool::CRtspTool(void)
{
	InitializeCriticalSection(&m_ctrlMapHwndRtspCritical);
	InitializeCriticalSection(&m_ctrlMapRTSPOpenIDCritical);
	InitializeCriticalSection(&m_ctrlMapRTPOpenIDRTSPCritical);
}

CRtspTool::~CRtspTool(void)
{
	EnterCriticalSection(&m_ctrlMapHwndRtspCritical);
	std::map<HWND,TRtspPlayInfo*>::iterator iter = m_mapHwndRtspInfo.begin();
	while (iter != m_mapHwndRtspInfo.end())
	{
		TRtspPlayInfo* pRtspPlayInfo = iter->second;
		pRtspPlayInfo->nUserCount--;
		if (pRtspPlayInfo->nUserCount <= 0)
		{
			delete pRtspPlayInfo;
		}

		iter++;
	}
	m_mapHwndRtspInfo.clear();
	LeaveCriticalSection(&m_ctrlMapHwndRtspCritical);


	EnterCriticalSection(&m_ctrlMapRTPOpenIDRTSPCritical);
	std::map<int,TRtspPlayInfo*>::iterator iterTmp = m_mapRTPOpenIDRTSPInfo.begin();
	while(iterTmp != m_mapRTPOpenIDRTSPInfo.end())
	{
		iterTmp->second->nUserCount--;
		if (iterTmp->second->nUserCount <= 0)
		{
			delete iterTmp->second;
		}
		iterTmp++;
	}

	m_mapRTPOpenIDRTSPInfo.clear();
	LeaveCriticalSection(&m_ctrlMapRTPOpenIDRTSPCritical);


	EnterCriticalSection(&m_ctrlMapRTSPOpenIDCritical);
	std::map<int,TRtspPlayInfo*>::iterator iterTemp = m_mapRTSPOpenIDRTSPInfo.begin();
	while(iterTemp != m_mapRTSPOpenIDRTSPInfo.end())
	{
		iterTemp->second->nUserCount--;
		if (iterTemp->second->nUserCount <= 0)
		{
			delete iterTemp->second;
		}
		iterTemp++;
	}

	m_mapRTSPOpenIDRTSPInfo.clear();
	LeaveCriticalSection(&m_ctrlMapRTSPOpenIDCritical);

	DeleteCriticalSection(&m_ctrlMapHwndRtspCritical);
	DeleteCriticalSection(&m_ctrlMapRTSPOpenIDCritical);
	DeleteCriticalSection(&m_ctrlMapRTPOpenIDRTSPCritical);

}


void CRtspTool::AddRTSPInfoByHWND(TRtspPlayInfo* pRtspPlayInfo, HWND hWnd)
{
	if (pRtspPlayInfo == NULL || hWnd == NULL)
	{
		return;
	}

	EnterCriticalSection(&m_ctrlMapHwndRtspCritical);
	m_mapHwndRtspInfo.insert(std::map<HWND,TRtspPlayInfo*>::value_type(hWnd, pRtspPlayInfo));
	LeaveCriticalSection(&m_ctrlMapHwndRtspCritical);

}

void CRtspTool::DelRTSPInfoByHWND(HWND hWnd)
{
	if (NULL == hWnd)
	{
		return;
	}

	EnterCriticalSection(&m_ctrlMapHwndRtspCritical);
	std::map<HWND, TRtspPlayInfo*>::iterator iter = m_mapHwndRtspInfo.find(hWnd);
	if (iter != m_mapHwndRtspInfo.end())
	{
		iter->second->nUserCount--;
		if (iter->second->nUserCount <= 0)
		{
			delete iter->second;
		}
		m_mapHwndRtspInfo.erase(iter);
	}
	LeaveCriticalSection(&m_ctrlMapHwndRtspCritical);
}

void CRtspTool::AddRTSPInfoByRTSPOpenID(TRtspPlayInfo* pRtspPlayInfo, int nOpenID)
{
	if (pRtspPlayInfo == NULL || nOpenID <= -1)
	{
		return;
	}

	EnterCriticalSection(&m_ctrlMapRTSPOpenIDCritical);
	m_mapRTPOpenIDRTSPInfo.insert(std::map<int,TRtspPlayInfo*>::value_type(nOpenID, pRtspPlayInfo));
	LeaveCriticalSection(&m_ctrlMapRTSPOpenIDCritical);
}

void CRtspTool::DelRTSPInfoByRTSPOpenID(int nOpenID)
{
	if (nOpenID <= -1)
	{
		return;
	}

	EnterCriticalSection(&m_ctrlMapRTSPOpenIDCritical);
	std::map<int,TRtspPlayInfo*>::iterator iter = m_mapRTSPOpenIDRTSPInfo.find(nOpenID);
	if (iter != m_mapRTSPOpenIDRTSPInfo.end())
	{
		iter->second->nUserCount--;
		if (iter->second->nUserCount <= 0)
		{
			delete iter->second;
		}
		m_mapRTSPOpenIDRTSPInfo.erase(iter);
	}
	LeaveCriticalSection(&m_ctrlMapRTSPOpenIDCritical);
}

void CRtspTool::AddRTSPInfoByRTPOpenID(TRtspPlayInfo* pRtspPlayInfo, int nOpenID)
{
	if (pRtspPlayInfo == NULL || nOpenID <= -1)
	{
		return;
	}

	EnterCriticalSection(&m_ctrlMapRTPOpenIDRTSPCritical);
	m_mapRTPOpenIDRTSPInfo.insert(std::map<int,TRtspPlayInfo*>::value_type(nOpenID, pRtspPlayInfo));
	LeaveCriticalSection(&m_ctrlMapRTPOpenIDRTSPCritical);
}

void CRtspTool::DelRTSPInfoByRTPOpenID(int nOpenID)
{
	if (nOpenID <= -1)
	{
		return;
	}

	EnterCriticalSection(&m_ctrlMapRTPOpenIDRTSPCritical);
	std::map<int,TRtspPlayInfo*>::iterator iter = m_mapRTPOpenIDRTSPInfo.find(nOpenID);
	if (iter != m_mapRTPOpenIDRTSPInfo.end())
	{
		iter->second->nUserCount--;
		if (iter->second->nUserCount <= 0)
		{
			delete iter->second;
		}
		m_mapRTPOpenIDRTSPInfo.erase(iter);
	}
	LeaveCriticalSection(&m_ctrlMapRTPOpenIDRTSPCritical);
}

std::map<HWND, TRtspPlayInfo*>& CRtspTool::GetHwndRtspInfo()
{
	return m_mapHwndRtspInfo;
}

std::map<int,TRtspPlayInfo*>& CRtspTool::GetRTPOpenIDRTSPInfo()
{
	return m_mapRTPOpenIDRTSPInfo;
}

std::map<int,TRtspPlayInfo*>& CRtspTool::GetRTSPOpenIDRTSPInfo()
{
	return m_mapRTSPOpenIDRTSPInfo;
}

bool CRtspTool::Initialize()
{

	if (false == RTSPC_Initialize())
	{
		
		CLog::GetInstance()->Print("RTSPC_Initialize Failed");
		return false;
	}

	if (false == RTSPC_SetPortRange(2000,3000))
	{
		CLog::GetInstance()->Print("RTSPC_SetPortRange Failed");
		return false;
	}

	if (false == CAVDecodeRTPProxy::Instance()->Initiallize())
	{
		CLog::GetInstance()->Print("DecodeTool Initiallize Failed");
		return false;
	}
	 
	m_RtspProcesser.Init(20,4);
	m_RtspProcesser.Start(&CRtspTool::RTSPS_RequestOut, this);

	return true;
}

bool CRtspTool::UnInitialize()
{
	if (false == RTSPC_Uninitialize())
	{
		CLog::GetInstance()->Print("CRtspTool::UnInitialize() RTSPC_Uninitialize Failed");
		return false;
	}

	if (false == CAVDecodeRTPProxy::Instance()->Unitiallize())
	{
		CLog::GetInstance()->Print("CRtspTool::UnInitialize() m_decodeTool Unitiallize Failed");
	}

	m_RtspProcesser.Cleanup();

	return true;
}

const char* CRtspTool::getRtspMethod(const int nMethodType)
{
	switch(nMethodType)
	{
	case DESCRIBE: return       "DESCRIBE";
	case OPTIONS:  return       "OPTIONS";
	case PAUSE:    return       "PAUSE";
	case PLAY:	   return       "PLAY";
	case SETUP:    return       "SETUP";
	case TEARDOWN: return       "TEARDOWN";
	case ANNOUNCE: return       "ANNOUNCE";
	case GETPARAMETER: return   "GETPARAMETER";
	case SETPARAMETER: return   "SETPARAMETER";
	case PING:         return 	"PING";
	case REDIRECT:     return   "REDIRECT";
	default:
		return "unknown rtsp method";
	};
}



void CRtspTool::OnOptions(int nOpenID, TOptionsResponse* pOptionsRes,int nStatusCode)
{
	if (pOptionsRes == NULL)
	{
		return;
	}

	if (200 != nStatusCode)
	{
		CLog::GetInstance()->Print("OnDescribe openid is %d, status code is error, %d", nOpenID, nStatusCode);
		std::map<int,TRtspPlayInfo*>::iterator iter = m_mapRTSPOpenIDRTSPInfo.find(nOpenID);
		if (iter != m_mapRTSPOpenIDRTSPInfo.end())
		{
			TRtspPlayInfo* pRtspPlayInfo = iter->second;
			if (false == RTSPC_CloseClient(pRtspPlayInfo->nLocalRTSPOpenID))
			{
				CLog::GetInstance()->Print("OnSetup openid is %d,RTSPC_CloseClient Failed");
			}

			DelRTSPInfoByHWND(pRtspPlayInfo->hWnd);
			DelRTSPInfoByRTSPOpenID(pRtspPlayInfo->nLocalRTSPOpenID);
		}
		return;
	}

	CLog::GetInstance()->Print("OnOptions openid is %d,options is %s", nOpenID, pOptionsRes->szMethod);

	TDescribeRequest tDescribeReq;
	std::map<int,TRtspPlayInfo*>::iterator iter = m_mapRTSPOpenIDRTSPInfo.find(nOpenID);
	if (iter != m_mapRTSPOpenIDRTSPInfo.end())
	{
		TRtspPlayInfo* pRtspPlayInfo = iter->second;
		strncpy(tDescribeReq.szURI, pRtspPlayInfo->strRtspFileUrl.c_str(), 1024);

		if (false == RTSPC_SendRequest(nOpenID, DESCRIBE, (void *)&tDescribeReq, sizeof(tDescribeReq)))
		{
			CLog::GetInstance()->Print("OnOptions openid is %d,options is %s", nOpenID, pOptionsRes->szMethod);
			return;
		}

	}
}

void CRtspTool::OnDescribe(int nOpenID, TDescribeResponse* pDescribeRes,int nStatusCode)
{
	if (NULL == pDescribeRes)
	{
		return;
	}

	if (200 != nStatusCode)
	{
		CLog::GetInstance()->Print("OnDescribe openid is %d, status code is error, %d", nOpenID, nStatusCode);
		std::map<int,TRtspPlayInfo*>::iterator iter = m_mapRTSPOpenIDRTSPInfo.find(nOpenID);
		if (iter != m_mapRTSPOpenIDRTSPInfo.end())
		{
			TRtspPlayInfo* pRtspPlayInfo = iter->second;
			if (false == RTSPC_CloseClient(pRtspPlayInfo->nLocalRTSPOpenID))
			{
				CLog::GetInstance()->Print("OnSetup openid is %d,RTSPC_CloseClient Failed");
			}

			DelRTSPInfoByHWND(pRtspPlayInfo->hWnd);
			DelRTSPInfoByRTSPOpenID(pRtspPlayInfo->nLocalRTSPOpenID);
		}
		return;
	}

	TSDPInfo tSdpInfo;
	if (false == SDP_Decode(pDescribeRes->szSDPInfo, &tSdpInfo))
	{
		CLog::GetInstance()->Print("OnDescribe openid is %d,SDP_Decode Failed, %s", nOpenID,pDescribeRes->szSDPInfo);
		return;
	}
	std::map<int,TRtspPlayInfo*>::iterator iter = m_mapRTSPOpenIDRTSPInfo.find(nOpenID);
	if (iter != m_mapRTSPOpenIDRTSPInfo.end())
	{
		TRtspPlayInfo* pRtspPlayInfo = iter->second;

		if (NULL != tSdpInfo.szSPS )
		{
			int nSPSLen = strlen(tSdpInfo.szSPS) + 1;
			char* pchSPS = new char[nSPSLen];
			memset(pchSPS, 0, nSPSLen);
			strncpy(pchSPS, tSdpInfo.szSPS, nSPSLen - 1);
			pRtspPlayInfo->pchSPS = pchSPS;
			pRtspPlayInfo->chrange_start = tSdpInfo.chrange_start;
			pRtspPlayInfo->range_end = tSdpInfo.range_end;
		}


		//decodeTool.LoadAVDecode(tSdpInfo.nVideoPayload);
		pRtspPlayInfo->nDecodeTag = tSdpInfo.nVideoPayload;
		TSetupRequest tSetupReq;
		strncpy(tSetupReq.szURI,pRtspPlayInfo->strRtspFileUrl.c_str(), pRtspPlayInfo->strRtspFileUrl.length());

		int nLocalPort = 0;

		TDevInfo tDevInfo;
		tDevInfo.nDecodeTag = pRtspPlayInfo->nDecodeTag;
		tDevInfo.strLocalIp = pRtspPlayInfo->strLocalIP;
		tDevInfo.strSpsInfo = string(pRtspPlayInfo->pchSPS);

		int nLocalRTPOpenID = CAVDecodeRTPProxy::Instance()->OpenServer(tDevInfo,pRtspPlayInfo->hWnd,nLocalPort);
			//RTP_OpenServer(0,(char*)pRtspPlayInfo->strLocalIP.c_str(),&nLocalPort,0);
		if(-1 != nLocalRTPOpenID)
		{
			pRtspPlayInfo->nLocalRTPOpenID = nLocalRTPOpenID;
			tSetupReq.nRTPPort = nLocalPort;
			tSetupReq.nTransType=2;

			tSetupReq.nCastType=UNICAST;
			memcpy(tSetupReq.szRTPIP,pRtspPlayInfo->strLocalIP.c_str(),pRtspPlayInfo->strLocalIP.length());
			tSetupReq.pReserved=NULL;
			pRtspPlayInfo->nUserCount++;
			AddRTSPInfoByRTPOpenID(pRtspPlayInfo, nLocalRTPOpenID);
			CLog::GetInstance()->Print("OnDescribe RTP Openid is %d", nLocalRTPOpenID);
			if(false == RTSPC_SendRequest(nOpenID, SETUP, (void*)&tSetupReq, sizeof(tSetupReq)))
			{
				CLog::GetInstance()->Print("OnDescribe openid is %d RTSPC_SendRequest SETUP Failed",pRtspPlayInfo->nLocalRTSPOpenID);
			}
			
		}
		else
		{
			CLog::GetInstance()->Print("OnDescribe openid is %d,RTP_OpenServer Failed", pRtspPlayInfo->nLocalRTSPOpenID);
			return;
		}

	}
}

void CRtspTool::OnSetup(int nOpenID, TSetupResponse* pSetupRes, int nStatusCode)
{
	if (NULL == pSetupRes)
	{
		return;
	}

	if (200 != nStatusCode)
	{
		CLog::GetInstance()->Print("OnSetup openid is %d, status code is error, %d", nOpenID, nStatusCode);

		std::map<int,TRtspPlayInfo*>::iterator iter = m_mapRTSPOpenIDRTSPInfo.find(nOpenID);
		if (iter != m_mapRTSPOpenIDRTSPInfo.end())
		{

			if (false == CAVDecodeRTPProxy::Instance()->CloseServer(iter->second->nLocalRTPOpenID))
			{
				CLog::GetInstance()->Print("OnSetup openid is %d,RTP_CloseServer Failed", nOpenID);
			}
// 			if (false == RTP_CloseServer(iter->second->nLocalRTPOpenID))
// 			{
// 				CLog::GetInstance()->Print("OnSetup openid is %d,RTP_CloseServer Failed", nOpenID);
// 			}

			TTearDownRequest tTearDownReq;
			memset(tTearDownReq.szURI, 0,1024);
			tTearDownReq.pReserved = NULL;

			if(RTSPC_SendRequest(iter->second->nLocalRTSPOpenID, TEARDOWN, (void*)&tTearDownReq, sizeof(TTearDownRequest)))
			{
				CLog::GetInstance()->Print("RTSPS_RequestOut SETUP RTSPC_SendRequest TEARDOWN Failed");
			}

			if (false == RTSPC_CloseClient(iter->second->nLocalRTSPOpenID))
			{
				CLog::GetInstance()->Print("OnSetup openid is %d,RTSPC_CloseClient Failed");
			}

			DelRTSPInfoByRTPOpenID(iter->second->nLocalRTPOpenID);
			DelRTSPInfoByHWND(iter->second->hWnd);
			DelRTSPInfoByRTSPOpenID(iter->second->nLocalRTSPOpenID);
		}
		else
		{
			CLog::GetInstance()->Print("OnSetup openid is %d, can't find rtsp play info ", nOpenID);

		}

		return;
	}
	char szSourceIP[128] = {0};
	int nServerPort = 0;
	strncpy(szSourceIP, pSetupRes->szSource, 128);
	nServerPort = pSetupRes->nServerPort;

	CLog::GetInstance()->Print("RTSPS_RequestOut SETUP openid is %d, sourceip %s, server port %d,destip %s, client port %d", nOpenID,pSetupRes->szSource,
		pSetupRes->nServerPort,pSetupRes->szDestIP, pSetupRes->nDestPort);
	std::map<int,TRtspPlayInfo*>::iterator iter = m_mapRTSPOpenIDRTSPInfo.find(nOpenID);
	if (iter != m_mapRTSPOpenIDRTSPInfo.end())
	{
		TRtspPlayInfo* pRtspPlayInfo = iter->second;

		TDevInfo tDevInfo;
		tDevInfo.nDecodeTag = pRtspPlayInfo->nDecodeTag;
		tDevInfo.strRTPDstAddress = string(pSetupRes->szSource);
		tDevInfo.nRTPDstPort = pSetupRes->nServerPort;
		tDevInfo.strSpsInfo = string(pRtspPlayInfo->pchSPS);

		if (false == CAVDecodeRTPProxy::Instance()->StartPlay(pRtspPlayInfo->nLocalRTPOpenID,tDevInfo,1))
		{
			CLog::GetInstance()->Print("AVDeocdeRTPProxy Play Failed!");
		}
	
		
// 		if(false == RTP_AddRTPSourceAddr(pRtspPlayInfo->nLocalRTPOpenID, pSetupRes->szSource, pSetupRes->nServerPort))
// 		{
// 			CLog::GetInstance()->Print("RTSPS_RequestOut SETUP RTP_AddRTPSourceAddr Failed");
// 			return;
// 		}
// 
// 		if (false == RTP_AddRTPDestAddr(pRtspPlayInfo->nLocalRTPOpenID, pSetupRes->szSource, pSetupRes->nServerPort))
// 		{
// 			CLog::GetInstance()->Print("RTP_AddRTPDestAddr SETUP RTP_AddRTPSourceAddr Failed");
// 			return;
// 		}
// 
// 		if (false == RTP_SetRTPRecvCallback(pRtspPlayInfo->nLocalRTPOpenID, CRtspTool::RTP_RecvRTPCBFunc, (void*)this))
// 		{
// 			CLog::GetInstance()->Print("RTSPS_RequestOut SETUP RTP_SetRTPRecvCallback Failed");
// 			return;
// 		}
// 
// 		if (false == RTP_SetRTCPRecvCallback(pRtspPlayInfo->nLocalRTPOpenID, CRtspTool::RTP_RecvRTCPCBFunc, (void*)this))
// 		{
// 			CLog::GetInstance()->Print("RTSPS_RequestOut SETUP RTP_SetRTCPRecvCallback Failed");
// 			return;
// 		}
// 
// 
// 		if ( false == RTP_SetRTCPTimeOutCallback(pRtspPlayInfo->nLocalRTPOpenID, CRtspTool::RTP_RecvRTCPTimeOutCBFunc,60,60,(void*)this))
// 		{
// 			CLog::GetInstance()->Print("RTSPS_RequestOut SETUP RTP_SetRTCPTimeOutCallback Failed");
// 			return;
// 		}
// 
// 		if (false == CAvDecodeInstance::GetDecoderInstance()->LoadAVDecode(pRtspPlayInfo->nDecodeTag))
// 		{
// 			CLog::GetInstance()->Print("RTSPS_RequestOut AVDecode LoadAVDecode error , decodetag is %d ", pRtspPlayInfo->nDecodeTag);
// 			return;
// 		}
// 
// 		HANDLE hHandle =  CAvDecodeInstance::GetDecoderInstance()->CreateHandle(pRtspPlayInfo->nDecodeTag);
// 		if (NULL == hHandle)
// 		{
// 			CLog::GetInstance()->Print("RTSPS_RequestOut AVDecode CreateHandle Failed");
// 			return;
// 		}
// 
// 		pRtspPlayInfo->hDecodeHandle = hHandle;
// 		BYTE spsTmp[1024] = {0};
// 		int nChangeLen = ChangeSPS(pRtspPlayInfo->pchSPS,spsTmp);
// 		if (false == CAvDecodeInstance::GetDecoderInstance()->StreamOpen(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle, (char*)spsTmp, nChangeLen,1,0))
// 		{						
// 			CLog::GetInstance()->Print("RTSPS_RequestOut AVDecode SETUP StreamOpen Failed,error is %d",CAvDecodeInstance::GetDecoderInstance()->GetLastError(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle));
// 			return ;
// 		}
// 
// 		if (false == CAvDecodeInstance::GetDecoderInstance()->StreamSetPlayBuffer(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle, 2 * 1024 * 1024))
// 		{
// 			CLog::GetInstance()->Print("RTSPS_RequestOut AVDecode SETUP StreamSetPlayBuffer Failed,error is %d",CAvDecodeInstance::GetDecoderInstance()->GetLastError(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle));
// 			return ;
// 		}


		TPlayRequest tPlayRequest;
		strncpy(tPlayRequest.szURI, pRtspPlayInfo->strRtspFileUrl.c_str(), pRtspPlayInfo->strRtspFileUrl.length());
		TDateTimeList *datetimelist = new TDateTimeList;
		datetimelist->fSeconds=0;
		tPlayRequest.pDateTimeList = datetimelist;
		tPlayRequest.fScale = 0.0;
		tPlayRequest.nTimeType = NPT;
		pRtspPlayInfo->nTimeType = NPT;
		pRtspPlayInfo->fScale = 0.0;
		pRtspPlayInfo->fPreScale = 0.0;
		tPlayRequest.pReserved = NULL;
		if(false == RTSPC_SendRequest(nOpenID, PLAY, (void*)&tPlayRequest, sizeof(TPlayRequest)))
		{
			delete tPlayRequest.pDateTimeList;
			tPlayRequest.pDateTimeList = NULL;
			CLog::GetInstance()->Print("RTSPS_RequestOut SETUP RTSPC_SendRequest Failed");
			return;
		}

		delete tPlayRequest.pDateTimeList;
		tPlayRequest.pDateTimeList = NULL;
	}
	else
	{
		CLog::GetInstance()->Print("RTSPS_RequestOut SETUP can't find rtspinfo by rtspopenid");
	}
}




void CRtspTool::OnPlay(int nOpenID, TPlayResponse* pPlayRes, int nStatusCode)
{

	if (NULL == pPlayRes)
	{
		return;
	}

	if (200 != nStatusCode)
	{
		CLog::GetInstance()->Print("OnPlay openid is %d, status code is error, %d", nOpenID, nStatusCode);

		std::map<int,TRtspPlayInfo*>::iterator iter = m_mapRTSPOpenIDRTSPInfo.find(nOpenID);
		if (iter != m_mapRTSPOpenIDRTSPInfo.end())
		{
			TRtspPlayInfo* pRtspPlayInfo = iter->second;
			if (false == CAVDecodeRTPProxy::Instance()->CloseServer(pRtspPlayInfo->nLocalRTPOpenID))
			{
				CLog::GetInstance()->Print("OnPlay openid is %d,RTP_CloseServer Failed", nOpenID);
			}
// 			if (false == RTP_CloseServer(pRtspPlayInfo->nLocalRTPOpenID))
// 			{
// 				CLog::GetInstance()->Print("OnPlay openid is %d,RTP_CloseServer Failed", nOpenID);
// 			}


			if (false == RTSPC_CloseClient(iter->second->nLocalRTSPOpenID))
			{
				CLog::GetInstance()->Print("OnSetup openid is %d,RTSPC_CloseClient Failed");
			}

			DelRTSPInfoByRTPOpenID(pRtspPlayInfo->nLocalRTPOpenID);


// 			if (FALSE == CAvDecodeInstance::GetDecoderInstance()->StreamClose(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle))
// 			{
// 				CLog::GetInstance()->Print("OnPlay openid is %d, decode StreamClose failed", nOpenID);
// 			}
// 
// 			if (FALSE == CAvDecodeInstance::GetDecoderInstance()->DestroyHandle(pRtspPlayInfo->nDecodeTag,pRtspPlayInfo->hDecodeHandle))
// 			{
// 				CLog::GetInstance()->Print("OnPlay openid is %d, decode destroy handle failed", nOpenID);
// 			}

			TTearDownRequest tTearDownReq;
			memset(tTearDownReq.szURI, 0,1024);
			memcpy(tTearDownReq.szURI, pRtspPlayInfo->strRtspFileUrl.c_str(), pRtspPlayInfo->strRtspFileUrl.length());
			tTearDownReq.pReserved = NULL;

			if(RTSPC_SendRequest(pRtspPlayInfo->nLocalRTSPOpenID, TEARDOWN, (void*)&tTearDownReq, sizeof(TTearDownRequest)))
			{
				CLog::GetInstance()->Print("OnPlay PLAY RTSPC_SendRequest TEARDOWN Failed");
			}
			return;

		}
		else
		{
			CLog::GetInstance()->Print("OnPlay openid is %d, can't find rtsp play info ", nOpenID);

		}

		return;
	}

	std::map<int,TRtspPlayInfo*>::iterator iterTmp = m_mapRTSPOpenIDRTSPInfo.find(nOpenID);
	if (iterTmp != m_mapRTSPOpenIDRTSPInfo.end())
	{
		TRtspPlayInfo* pRtspPlayInfo = iterTmp->second;


		pRtspPlayInfo->bPlay = true;
		int nType = 0;
		TOptionInfo tOptionInfo;
	
		if (pRtspPlayInfo->fScale == pRtspPlayInfo->fPreScale)
		{
			tOptionInfo.nType = EM_PLAY;

			if (false == CAVDecodeRTPProxy::Instance()->OptionPlay(pRtspPlayInfo->nLocalRTPOpenID,tOptionInfo))
			{
				CLog::GetInstance()->Print("OnSetup PLAY AVDecode OptionPlay Play Failed,");
				return;
			}
			 
// 			if (false == CAvDecodeInstance::GetDecoderInstance()->Play(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle,pRtspPlayInfo->hWnd))
// 			{
// 				CLog::GetInstance()->Print("RTSPS_RequestOut PLAY AVDecode Play Failed,error is %d",CAvDecodeInstance::GetDecoderInstance()->GetLastError(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle));
// 				return;
// 			}
		}
		else if (pRtspPlayInfo->fScale > pRtspPlayInfo->fPreScale)
		{
			tOptionInfo.nType = EM_FAST;
			if (false == CAVDecodeRTPProxy::Instance()->OptionPlay(pRtspPlayInfo->nLocalRTPOpenID, tOptionInfo))
			{
				CLog::GetInstance()->Print("OnSetup PLAY decodetool OptionPlay Fast Failed");

			}

// 			if (false == CAvDecodeInstance::GetDecoderInstance()->Fast(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle))
// 			{
// 				CLog::GetInstance()->Print("RTSPS_RequestOut PLAY decodetool Fast Failed");
// 			}
		}
		else
		{
			tOptionInfo.nType = EM_SLOW;
			if (false == CAVDecodeRTPProxy::Instance()->OptionPlay(pRtspPlayInfo->nLocalRTPOpenID, tOptionInfo))
			{
				CLog::GetInstance()->Print("OnSetup PLAY decodetool OptionPlay Slow Failed");

			}
// 			if (false == CAvDecodeInstance::GetDecoderInstance()->Slow(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle))
// 			{
// 				CLog::GetInstance()->Print("RTSPS_RequestOut PLAY decodetool Fast Failed");
// 			}

		}


	}
}

void CRtspTool::OnPause(int nOpenID, int nStatusCode)
{
	std::map<int,TRtspPlayInfo*>::iterator iter = m_mapRTSPOpenIDRTSPInfo.find(nOpenID);
	if (iter != m_mapRTSPOpenIDRTSPInfo.end())
	{
		TRtspPlayInfo* pRtspPlayInfo = iter->second;
		if (nStatusCode != 200)
		{
			CLog::GetInstance()->Print("OnPause openid is %d, status code is error, %d", nOpenID, nStatusCode);

			std::map<int,TRtspPlayInfo*>::iterator iter = m_mapRTSPOpenIDRTSPInfo.find(nOpenID);
			if (iter != m_mapRTSPOpenIDRTSPInfo.end())
			{
				TRtspPlayInfo* pRtspPlayInfo = iter->second;

				if (false == CAVDecodeRTPProxy::Instance()->CloseServer(pRtspPlayInfo->nLocalRTPOpenID))
				{
					CLog::GetInstance()->Print("OnPause openid is %d,RTP_CloseServer Failed", nOpenID);
				}

				DelRTSPInfoByRTPOpenID(pRtspPlayInfo->nLocalRTPOpenID);
				
			}

			TTearDownRequest tTearDownReq;
			memset(tTearDownReq.szURI, 0,1024);
			memcpy(tTearDownReq.szURI, pRtspPlayInfo->strRtspFileUrl.c_str(), pRtspPlayInfo->strRtspFileUrl.length());
			tTearDownReq.pReserved = NULL;

			if(RTSPC_SendRequest(pRtspPlayInfo->nLocalRTSPOpenID, TEARDOWN, (void*)&tTearDownReq, sizeof(TTearDownRequest)))
			{
				CLog::GetInstance()->Print("OnPause PAUSE RTSPC_SendRequest TEARDOWN Failed");
			}
			return;
		}
		else
		{
			TOptionInfo tOptionInfo;
			tOptionInfo.nType = EM_PAUSE;

			if (false == CAVDecodeRTPProxy::Instance()->OptionPlay(pRtspPlayInfo->nLocalRTPOpenID, tOptionInfo))
			{
				CLog::GetInstance()->Print("OnPause PAUSE Pause  Failed");
			}

// 			if (false == CAvDecodeInstance::GetDecoderInstance()->Pause(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle, TRUE))
// 			{
// 				CLog::GetInstance()->Print("OnPause PAUSE Pause  Failed");
// 			}

			pRtspPlayInfo->bPlay = false;
		}
	}

}

void CRtspTool::OnTearDown(int nOpenID, TTearDownResponse* pTearDownRes,int nStatusCode)
{
	CLog::GetInstance()->Print("OnTearDown Begin: nOpenID is %d, statusCode is %d", nOpenID, nStatusCode);

	if (NULL == pTearDownRes)
	{
		CLog::GetInstance()->Print("OnTearDown :pTearDownRes is NULL");
		return;
	}

	
	std::map<int,TRtspPlayInfo*>::iterator iter = m_mapRTSPOpenIDRTSPInfo.find(nOpenID);
	if (iter != m_mapRTSPOpenIDRTSPInfo.end())
	{
		TRtspPlayInfo* pRtspPlayInfo = iter->second;

		if (false == CAVDecodeRTPProxy::Instance()->CloseServer(pRtspPlayInfo->nLocalRTPOpenID))
		{
			CLog::GetInstance()->Print("OnTearDown :AVDecode CloseServer Failed");

		}
// 		if (false == RTP_CloseServer(pRtspPlayInfo->nLocalRTPOpenID))
// 		{
// 			CLog::GetInstance()->Print("OnTearDown RTP_CloseServer Failed, RTP Open id is %d", pRtspPlayInfo->nLocalRTPOpenID);
// 		}
// 
// 		if (false == RTSPC_CloseClient(pRtspPlayInfo->nLocalRTSPOpenID))
// 		{
// 			CLog::GetInstance()->Print("OnTearDown RTSPC_CloseClient Failed, RTP Open id is %d", pRtspPlayInfo->nLocalRTPOpenID);
// 		}
// 
// 		if (false == CAvDecodeInstance::GetDecoderInstance()->Stop(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle))
// 		{
// 			CLog::GetInstance()->Print("OnTearDown decodeTool stop Failed, RTSP Open id is %d", pRtspPlayInfo->nLocalRTSPOpenID);
// 		}
// 
// 
// 		if (false == CAvDecodeInstance::GetDecoderInstance()->StreamClose(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle))
// 		{
// 			CLog::GetInstance()->Print("OnTearDown decodeTool StreamClose Failed, RTSP Open id is %d", pRtspPlayInfo->nLocalRTSPOpenID);
// 		}
// 
// 		if (false == CAvDecodeInstance::GetDecoderInstance()->DestroyHandle(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle))
// 		{
// 			CLog::GetInstance()->Print("OnTearDown decodeTool destroyhandle Failed, RTSP Open id is %d", pRtspPlayInfo->nLocalRTSPOpenID);
// 		}

		DelRTSPInfoByRTPOpenID(pRtspPlayInfo->nLocalRTPOpenID);
		DelRTSPInfoByHWND(pRtspPlayInfo->hWnd);
		DelRTSPInfoByRTSPOpenID(pRtspPlayInfo->nLocalRTSPOpenID);


	}
	else
	{
		CLog::GetInstance()->Print("OnTearDown can't find rtspinfo by rtspopenid");
	}
}

void CRtspTool::OnAnnounce(int nOpenID, TAnnounceResponse* pAnnounceRes, int nStatusCode)
{
	CLog::GetInstance()->Print("OnTearDown Begin: nOpenID is %d, statusCode is %d", nOpenID, nStatusCode);

	if (NULL == pAnnounceRes)
	{
		CLog::GetInstance()->Print("OnTearDown :pAnnounceRes is NULL");
		return;
	}

	std::map<int,TRtspPlayInfo*>::iterator iter = m_mapRTSPOpenIDRTSPInfo.find(nOpenID);
	if (iter != m_mapRTSPOpenIDRTSPInfo.end())
	{
		TRtspPlayInfo* pRtspPlayInfo = iter->second;
		if (false == CAVDecodeRTPProxy::Instance()->CloseServer(pRtspPlayInfo->nLocalRTPOpenID))
		{
			CLog::GetInstance()->Print("OnAnnounce :AVDecodeRTPProxy CloseServer Failed");

		}

// 		if (false == RTP_CloseServer(pRtspPlayInfo->nLocalRTPOpenID))
// 		{
// 			CLog::GetInstance()->Print("OnAnnounce RTP_CloseServer Failed, RTP Open id is %d", pRtspPlayInfo->nLocalRTPOpenID);
// 		}
// 
// 
// 		if (false == RTSPC_CloseClient(pRtspPlayInfo->nLocalRTSPOpenID))
// 		{
// 			CLog::GetInstance()->Print("OnAnnounce RTSPC_CloseClient Failed, RTP Open id is %d", pRtspPlayInfo->nLocalRTPOpenID);
// 		}
// 
// 		if (false == CAvDecodeInstance::GetDecoderInstance()->Stop(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle))
// 		{
// 			CLog::GetInstance()->Print("OnAnnounce decodeTool stop Failed, RTP Open id is %d", pRtspPlayInfo->nLocalRTPOpenID);
// 		}
// 
// 		if (false == CAvDecodeInstance::GetDecoderInstance()->StreamClose(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle))
// 		{
// 			CLog::GetInstance()->Print("OnAnnounce decodeTool StreamClose Failed, RTP Open id is %d", pRtspPlayInfo->nLocalRTPOpenID);
// 		}

		DelRTSPInfoByHWND(pRtspPlayInfo->hWnd);
		DelRTSPInfoByRTPOpenID(pRtspPlayInfo->nLocalRTPOpenID);
		DelRTSPInfoByRTSPOpenID(pRtspPlayInfo->nLocalRTSPOpenID);


	}
	else
	{
		CLog::GetInstance()->Print("OnAnnounce can't find rtspinfo by rtspopenid");
	}
}

void  CRtspTool::RTSPS_RequestOut(int num, void *pRtspInfo, void *pRtspServer_)
{	
	int nStatusCode = 200;

	void *pResponseData = NULL;
	int nResponseDataLen = 0;
	CRTSPInfo *pInfo = (CRTSPInfo*)pRtspInfo;
	CRtspTool * pRtspServer = (CRtspTool*)pInfo->pUser;
	int nOpenID = pInfo->nOpenID;
	void* pRequestData = pInfo->pRequestData;


	if (pInfo!=NULL)
	{
		switch (pInfo->nMethodType)
		{
		case OPTIONS:
			{
				pRtspServer->OnOptions(nOpenID, (TOptionsResponse*)pRequestData,pInfo->nStatusCode);
				break;
			}
		case DESCRIBE:
			{
				pRtspServer->OnDescribe(nOpenID, (TDescribeResponse*)pRequestData, pInfo->nStatusCode);
				break;
			}
		case SETUP:
			{ 
				pRtspServer->OnSetup(nOpenID, (TSetupResponse*)pRequestData, pInfo->nStatusCode);
				break;
			}
		case PLAY:
			{
				pRtspServer->OnPlay(nOpenID, (TPlayResponse*)pRequestData, pInfo->nStatusCode);
				break;
			}
		case PAUSE:
			{
				pRtspServer->OnPause(nOpenID,pInfo->nStatusCode);
				break;
			}
		case TEARDOWN:
			{
				pRtspServer->OnTearDown(nOpenID, (TTearDownResponse*)pRequestData,pInfo->nStatusCode);
				break;
			}
		case ANNOUNCE:
			{
				CLog::GetInstance()->Print("RTSPS_RequestOut ANNOUNCE can't find rtspinfo by rtspopenid");
				break;
			}
			break;
		default:
			{
				break;
			}
		}
	}	
	pRtspServer->m_RtspProcesser.FreeTask(pInfo);
}

int CRtspTool::ChangeSPS(const char * strsps,BYTE *sps)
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


bool CRtspTool::SetRtspPortRang(int nPortMin, int nPortMax)
{
	return RTSPC_SetPortRange(nPortMin, nPortMax);
}

int CRtspTool::OpenClient(string strServerIP, string strLocalIP, int nServerPort)
{
	CLog::GetInstance()->Print("OpenClient Begin: serverip is %s, localip is %s, serverport is %d", strServerIP.c_str(), strLocalIP.c_str(), nServerPort);

	int nOpenID = RTSPC_OpenClient((char *)strServerIP.c_str(), nServerPort, (char*)strLocalIP.c_str(), 10002,
		RTSPC_RecvResponseCBFunc,RTSPC_RecvRequestCBFunc, this);
	if (nOpenID < 0)
	{
		CLog::GetInstance()->Print("Create OpenID Failed! server ip %s, port is %d, local ip is %s", strServerIP.c_str(), nServerPort, 
			strLocalIP.c_str());

		return -1;
	}

	if (false == RTSPC_SetLogCallback(nOpenID, RTSPC_LogCBFunc,NULL))
	{
		CLog::GetInstance()->Print("RTSPC_SetLogCallback Failed!");
	}


	return nOpenID;
}


void CRtspTool::StartHistoryPlay(HWND hWnd, TRtspPlayInfo tRtspPlayInfo)
{
	CLog::GetInstance()->Print("StartHistoryPlay Begin: hwnd is %d, FileUrl is %s", hWnd, tRtspPlayInfo.strRtspFileUrl.c_str());
	if (NULL == hWnd)
	{
		CLog::GetInstance()->Print("StartHistoryPlay hWnd is NULL");
		return ;
	}
	std::map<HWND, TRtspPlayInfo*>::iterator iter = m_mapHwndRtspInfo.find(hWnd);

	if (iter != m_mapHwndRtspInfo.end())
	{
		TRtspPlayInfo* pRtspPlayInfo = iter->second;
		TPlayRequest tPlayRequest;
		strncpy(tPlayRequest.szURI, pRtspPlayInfo->strRtspFileUrl.c_str(), pRtspPlayInfo->strRtspFileUrl.length());
		TDateTimeList *datetimelist = new TDateTimeList;
		datetimelist->fSeconds=0;
		tPlayRequest.pDateTimeList = datetimelist;
		tPlayRequest.fScale = pRtspPlayInfo->fScale;
		tPlayRequest.nTimeType = pRtspPlayInfo->nTimeType;
		tPlayRequest.pReserved = NULL;
		if(false == RTSPC_SendRequest(pRtspPlayInfo->nLocalRTSPOpenID, PLAY, (void*)&tPlayRequest, sizeof(TPlayRequest)))
		{
			delete tPlayRequest.pDateTimeList;
			tPlayRequest.pDateTimeList = NULL;
			CLog::GetInstance()->Print("RTSPS_RequestOut SETUP RTSPC_SendRequest Failed");
		}

		delete tPlayRequest.pDateTimeList;
		tPlayRequest.pDateTimeList = NULL;

		return;
	}

	TRtspPlayInfo* pRtspInfo = new TRtspPlayInfo(tRtspPlayInfo);
	int nIndex = tRtspPlayInfo.strRtspFileUrl.find("//");
	if (-1 == nIndex)
	{
		CLog::GetInstance()->Print("StartHistoryPlay tRtspPlayInfo.strRtspFileUrl %s error,nIndex is -1", tRtspPlayInfo.strRtspFileUrl.c_str());
		return;
	}
	int nLastIndex = tRtspPlayInfo.strRtspFileUrl.find('/', nIndex + 2);
	if (-1 == nLastIndex)
	{
		CLog::GetInstance()->Print("StartHistoryPlay tRtspPlayInfo.strRtspFileUrl %s error, nLastIndex is -1", tRtspPlayInfo.strRtspFileUrl.c_str());
		return;
	}

	string strRtspIPInfo = tRtspPlayInfo.strRtspFileUrl.substr(nIndex + 2, nLastIndex - nIndex - 2);
	CLog::GetInstance()->Print("StartHistoryPlay rtspinfo is %s", strRtspIPInfo.c_str());
	nLastIndex = strRtspIPInfo.find(':');
	if (-1 == nLastIndex)
	{
		CLog::GetInstance()->Print("StartHistoryPlay rtspinfo is %s, nIndex is -1", strRtspIPInfo.c_str());
		return;
	}

	string strRtspServer = strRtspIPInfo.substr(0, nLastIndex);
	string strRtspPort = strRtspIPInfo.substr(nLastIndex + 1, strRtspIPInfo.length() - nLastIndex - 1);

	CLog::GetInstance()->Print("StartHistoryPlay strRtspServer is %s, strRtspPort is %d", strRtspServer.c_str(),atoi((char*)strRtspPort.c_str()));

	int nOpenID = OpenClient(strRtspServer, tRtspPlayInfo.strLocalIP, atoi((char*)strRtspPort.c_str()));
	if (nOpenID > 0)
	{
		pRtspInfo->hWnd = hWnd;
		pRtspInfo->nTimeType = 1;
		pRtspInfo->nLocalRTSPOpenID = nOpenID;
		EnterCriticalSection(&m_ctrlMapRTSPOpenIDCritical);
		m_mapRTSPOpenIDRTSPInfo.insert(std::map<int,TRtspPlayInfo*>::value_type(nOpenID, pRtspInfo));
		LeaveCriticalSection(&m_ctrlMapRTSPOpenIDCritical);
		pRtspInfo->nUserCount++;
		EnterCriticalSection(&m_ctrlMapHwndRtspCritical);
		m_mapHwndRtspInfo.insert(std::map<HWND,TRtspPlayInfo*>::value_type(hWnd, pRtspInfo));
		LeaveCriticalSection(&m_ctrlMapHwndRtspCritical);

		TOptionsRequest optionReq;
		strncpy(optionReq.szURI, tRtspPlayInfo.strRtspFileUrl.c_str(),1024); 
		if(false==RTSPC_SendRequest(nOpenID,OPTIONS, (void*)&optionReq, sizeof(TOptionsRequest)))
		{
			CLog::GetInstance()->Print("StartHistoryPlay send option error");
		}
	}
	else
	{
		CLog::GetInstance()->Print("StartHistoryPlay OpenClient Failed");
	}

}

void CRtspTool::OptionHistoryPlay(HWND hWnd, emHistoryPlayOption emPlayOptionType , float fPos /*=0*/)
{

	CLog::GetInstance()->Print("OptionHistoryPlay Begin: hwnd is %d, optiontype is %d, fPos is %f", hWnd, emPlayOptionType, fPos);

	std::map<HWND,TRtspPlayInfo*>::iterator iter = m_mapHwndRtspInfo.find(hWnd);
	if (iter == m_mapHwndRtspInfo.end())
	{
		CLog::GetInstance()->Print("OptionHistoryPlay can't find RtspInfo");
		return;
	}

	TRtspPlayInfo* pRtspPlayInfo = iter->second;
	switch(emPlayOptionType)
	{
	case EM_HISTORY_PLAY:
		{
			TPlayRequest tPlayReq;
			tPlayReq.fScale = pRtspPlayInfo->fScale;
			tPlayReq.nTimeType = pRtspPlayInfo->nTimeType;

			memset(tPlayReq.szURI, 0, 1024);
			strncpy(tPlayReq.szURI, pRtspPlayInfo->strRtspFileUrl.c_str(), pRtspPlayInfo->strRtspFileUrl.length());

			if (false == RTSPC_SendRequest(pRtspPlayInfo->nLocalRTSPOpenID, PLAY, (void*)&tPlayReq, sizeof(TPlayRequest)))
			{
				CLog::GetInstance()->Print("OptionHistoryPlay PLAY RTSPC_SendRequest Failed");
			}

		}
		break;
	case EM_HISTORY_STOP:
		{
			TTearDownRequest tTearDownReq;
			memset(tTearDownReq.szURI, 0, 1024);
			strncpy(tTearDownReq.szURI, pRtspPlayInfo->strRtspFileUrl.c_str(), pRtspPlayInfo->strRtspFileUrl.length());
			
			if (false == RTSPC_SendRequest(pRtspPlayInfo->nLocalRTSPOpenID, TEARDOWN, (void*)&tTearDownReq, sizeof(TTearDownRequest)))
			{
				CLog::GetInstance()->Print("OptionHistoryPlay STOP RTSPC_SendRequest Failed");
			}
		}
		break;
	case EM_HISTORY_PLAYBYPOS:
		{
			TPlayRequest tPlayReq;
			tPlayReq.fScale = pRtspPlayInfo->fScale;
			tPlayReq.nTimeType = pRtspPlayInfo->nTimeType;
			TDateTimeList datetimeBegin; 
			TDateTimeList datetimelistEnd;
			datetimeBegin.fSeconds = (pRtspPlayInfo->range_end - pRtspPlayInfo->chrange_start ) * fPos; 
			datetimelistEnd.fSeconds= pRtspPlayInfo->range_end - pRtspPlayInfo->chrange_start;
			datetimeBegin.pNext = &datetimelistEnd;
			tPlayReq.pDateTimeList = &datetimeBegin;

			memset(tPlayReq.szURI, 0, 1024);
			strncpy(tPlayReq.szURI, pRtspPlayInfo->strRtspFileUrl.c_str(), pRtspPlayInfo->strRtspFileUrl.length());

			if (false == RTSPC_SendRequest(pRtspPlayInfo->nLocalRTSPOpenID, PLAY, (void*)&tPlayReq, sizeof(TPlayRequest)))
			{
				CLog::GetInstance()->Print("OptionHistoryPlay PLAY RTSPC_SendRequest Failed");
			}

			TOptionInfo tOptionInfo;
			tOptionInfo.nType = EM_PLAY_PLAYBYPOS;
			if (false == CAVDecodeRTPProxy::Instance()->OptionPlay(pRtspPlayInfo->nLocalRTPOpenID,tOptionInfo))
			{
				CLog::GetInstance()->Print("OptionHistoryPlay EM_HISTORY_PLAYBYPOS  OptionPlay decode tool failed");

			}
// 			if (false == CAvDecodeInstance::GetDecoderInstance()->StreamResetBuffer(pRtspPlayInfo->nDecodeTag, pRtspPlayInfo->hDecodeHandle))
// 			{
// 				CLog::GetInstance()->Print("OptionHistoryPlay PLAY  decode tool reset bffer failed");
// 			}

			break;
		}
	case EM_HISTORY_PAUSE:
		{
			TPauseRequest tPauseReq;
			tPauseReq.nTimeType = pRtspPlayInfo->nTimeType;
			memset(tPauseReq.szURI, 0, 1024);
			strncpy(tPauseReq.szURI,pRtspPlayInfo->strRtspFileUrl.c_str(), pRtspPlayInfo->strRtspFileUrl.length());
			tPauseReq.pDateTimeList = NULL;
			tPauseReq.pReserved = NULL;
			if (false == RTSPC_SendRequest(pRtspPlayInfo->nLocalRTSPOpenID, PAUSE, (void*)&tPauseReq, sizeof(TPauseRequest)))
			{
				CLog::GetInstance()->Print("OptionHistoryPlay PAUSE RTSPC_SendRequest Failed");

			}
		}
		break;
	case EM_HISTORY_FAST:
		{
			float fScale = pRtspPlayInfo->fScale;
			TPlayRequest tPlayReq;
			if (fScale == 0)
			{
				pRtspPlayInfo->fScale = 2.0;
			}
			else if (fScale <= 4.0)
			{
				pRtspPlayInfo->fScale *= 2;
			}

			pRtspPlayInfo->fPreScale = fScale;
			tPlayReq.fScale = pRtspPlayInfo->fScale;
			tPlayReq.nTimeType = NPT;
			memset(tPlayReq.szURI, 0, 1024);
			strncpy(tPlayReq.szURI, pRtspPlayInfo->strRtspFileUrl.c_str(),pRtspPlayInfo->strRtspFileUrl.length());

			if (false == RTSPC_SendRequest(pRtspPlayInfo->nLocalRTSPOpenID, PLAY, (void*)&tPlayReq, sizeof(TPlayRequest)))
			{
				CLog::GetInstance()->Print("OptionHistoryPlay Fast RTSPC_SendRequest Failed");
			}


			CLog::GetInstance()->Print("OptionHistoryPlay FAST");

		}
		break;
	case EM_HISTORY_SLOW:
		{
			float fScale = pRtspPlayInfo->fScale;
			TPlayRequest tPlayReq;
			if (fScale == 0)
			{
				pRtspPlayInfo->fScale = 0.5;
			}
			else if (fScale >= 0.25)
			{
				pRtspPlayInfo->fScale *= 0.5;
			}

			pRtspPlayInfo->fPreScale = fScale;
			tPlayReq.fScale = pRtspPlayInfo->fScale;
			tPlayReq.nTimeType = NPT;
			memset(tPlayReq.szURI, 0, 1024);
			strncpy(tPlayReq.szURI, pRtspPlayInfo->strRtspFileUrl.c_str(),pRtspPlayInfo->strRtspFileUrl.length());

			if (false == RTSPC_SendRequest(iter->second->nLocalRTSPOpenID, PLAY, (void*)&tPlayReq, sizeof(TPlayRequest)))
			{
				CLog::GetInstance()->Print("OptionHistoryPlay PAUSE RTSPC_SendRequest Failed");
			}


			CLog::GetInstance()->Print("OptionHistoryPlay SLOW");
		}
		break;
	default:
		{

		}
		break;
	}

	CLog::GetInstance()->Print("OptionHistoryPlay End: hwnd is %d, optiontype is %d, fPos is %f", hWnd, emPlayOptionType, fPos);

}

void CRtspTool::StopHistoryPlay(HWND hWnd)
{
	CLog::GetInstance()->Print("StopHistoryPlay Begin: hwnd is %d", hWnd);

	std::map<HWND,TRtspPlayInfo*>::iterator iter = m_mapHwndRtspInfo.find(hWnd);
	if (iter == m_mapHwndRtspInfo.end())
	{
		CLog::GetInstance()->Print("StopHistoryPlay can't find RtspInfo");
		return;
	}

	TTearDownRequest tTearDownReq;
	memset(tTearDownReq.szURI, 0, 1024);
	tTearDownReq.pReserved = NULL;

	if (false == RTSPC_SendRequest(iter->second->nLocalRTSPOpenID, TEARDOWN, (void*)&tTearDownReq, sizeof(TTearDownRequest)))
	{
		CLog::GetInstance()->Print("StopHistoryPlay  RTSPC_SendRequest Failed");
	}

	CLog::GetInstance()->Print("StopHistoryPlay End: hwnd is %d", hWnd);


	return;
}

int CRtspTool::RTSPC_RecvRequestCBFunc(int nOpenID, int nIPType, char * szSessionID, int nMethodType, void *pRequestData, int nDataLen, void *pUser)
{
	CLog::GetInstance()->Print("RTSPC_RecvRequestCBFunc: openid is %d, ipType is %d, Method is %s", nOpenID, nIPType, getRtspMethod(nMethodType));
	return 0;
}

int CRtspTool::RTSPC_RecvResponseCBFunc(int nOpenID, int nIPType, char * szSessionID, int nMethodType, int nStatusCode, void *pRequestData, int nDataLen, void* pUser)
{
	if (NULL == szSessionID || NULL == pRequestData)
	{
		CLog::GetInstance()->Print("RTSPC_RecvResponseCBFunc Parameter error!");
		return -1;
	}

	CRtspTool* pRtspServer = (CRtspTool*)pUser;
	if (NULL == pRtspServer)
	{
		CLog::GetInstance()->Print("RTSPC_RecvResponseCBFunc openid is %d, pUser is NULL", nOpenID);
		return -1;
	}

	CLog::GetInstance()->Print("RTSPC_RecvResponseCBFunc openid is %d,sessionid is %s,methodtype is %s, status is %d", nOpenID, szSessionID,pRtspServer->getRtspMethod(nMethodType) , nStatusCode);

	if (pUser == NULL)
	{
		CLog::GetInstance()->Print("RTSPC_RecvResponseCBFunc pUser is NULL");
		return -1;
	}
	CRTSPInfo *info = pRtspServer->m_RtspProcesser.GetTask();
	if (info == NULL)
	{
		return 0;
	}
	info->nOpenID   = nOpenID;
	info->nIPType     = nIPType;
	info->szSessionID = szSessionID;
	info->nMethodType = nMethodType;
	info->nDataLen    = nDataLen;
	info->pUser       = pUser;
	info->nStatusCode = nStatusCode;
	switch(nMethodType)
	{
	case OPTIONS:
		{
			TOptionsResponse *pData = new TOptionsResponse;
			TOptionsResponse *pRes = (TOptionsResponse*)pRequestData;
			memcpy(pData->szMethod, pRes->szMethod, sizeof(pRes->szMethod));
			info->pRequestData = (void *)pData;
		}
		break;
	case DESCRIBE:
		{
			TDescribeResponse *pData = new TDescribeResponse;
			TDescribeResponse *pRes = (TDescribeResponse*)pRequestData;
			memcpy(pData->szSDPInfo, pRes->szSDPInfo, sizeof(pRes->szSDPInfo));
			memcpy(pData->szURI, pRes->szURI, sizeof(pRes->szURI));
			info->pRequestData = (void *)pData;
		}
		break;
	case SETUP:
		{
			TSetupResponse *pData = new TSetupResponse;
			TSetupResponse *pRes = (TSetupResponse*)pRequestData;
			memcpy(pData->szURI,pRes->szURI,sizeof(pRes->szURI));
			memcpy(pData->szDestIP, pRes->szDestIP, sizeof(pRes->szDestIP));
			memcpy(pData->szSource, pRes->szSource, sizeof(pRes->szSource));
			pData->nServerPort = pRes->nServerPort;
			pData->nCastType = pRes->nCastType;
			pData->nTransType = pRes->nTransType;
			pData->nDestPort = pRes->nDestPort;
			pData->pReserved = NULL;

			info->pRequestData = (void *)pData;
		}
		break;
	case PLAY:
		{
			TPlayResponse *pData = new TPlayResponse;
			TPlayResponse *pRes = (TPlayResponse*)pRequestData;

			pData->fScale = pRes->fScale;
			pData->nTimeType = pRes->nTimeType;
			memcpy(pData->szURI, pRes->szURI, sizeof(pRes->szURI));
			pData->pDateTimeList = pRes->pDateTimeList;
			info->pRequestData = pRequestData;

		}
		break;
	case PAUSE:
		{
			TPauseResponse *pData = new TPauseResponse;
			TPauseResponse *pRes = (TPauseResponse*)pRequestData;

			pData->nTimeType = pRes->nTimeType;
			pData->pDateTimeList = pRes->pDateTimeList;
			memcpy(pData->szURI,pRes->szURI,sizeof(pRes->szURI));

			info->pRequestData = (void *)pData;
		}
		break;
	case TEARDOWN:
		{
			TTearDownResponse *pData = new TTearDownResponse;
			TTearDownResponse *pRes = (TTearDownResponse*)pRequestData;
			memcpy(pData->szURI,pRes->szURI,sizeof(pRes->szURI));
			info->pRequestData = (void *)pData;
		}
		break;
	default:
		break;
	}

	pRtspServer->m_RtspProcesser.Input(info);
	return 0;



}

void CRtspTool::RTSPC_LogCBFunc( int nOpenID, int nErrorCode, char *szMessage, void *pUser)
{
	CLog::GetInstance()->Print("OpenID is %d, error code is %d,[RTSP] Message is %s", nOpenID,nErrorCode,szMessage);
}
