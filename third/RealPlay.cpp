#include "StdAfx.h"
#include "RealPlay.h"
#include "log.h"

CSipProcesser*    CRealPlay::     m_sip = NULL;
mapRealPlayData   CRealPlay::     m_mapRealPlayData;
xbase::XCritical    CRealPlay::        m_mapRealPlayData_cs;


// 全局函数定义
void _init_log()
{
	XLogParam param;
	param.uOptions = XLOG_OPTION_FILE;
	param.strPath = "C://CRealPlayLog";
	param.strIdent = "CRealPlayLog";
	param.uKeepDays = 15;
	param.uListenPort = 0; 
	XLog::Init(param);
	XLog::Printf(XLOG_NOTICE, "CRealPlay Log system init OK!");
}

void CRealPlay::SIPProFun(PkgMessage *pInfo)
{
	if(pInfo == NULL) return ;
	switch(pInfo->GetCmd())
	{
	case ID_CMD_REAL_VIDEO:
		{
			pstRealVideo pReg =  (pstRealVideo)pInfo->PkgBuffer();
			//CLog::GetInstance()->Print("ID_CMD_REAL_VIDEO --------------------------\n szUacID:%s,szID:%s,szSendIP:%s,szRecvIP:%s,szSps:%s,nSendPort:%d,nRecvPort:%d,nDecodeTag:%d,nRet:%d\n\n",pReg->szUacID,pReg->szID,pReg->szSendIP,pReg->szRecvIP,pReg->szSps,pReg->nSendPort,pReg->nRecvPort,pReg->nDecodeTag,pReg->nRet);
			//
			{					

			}
			break;
		}
	case ID_CMD_REAL_VIDEO_BYE:
		{
			pstRealVideoBye pReg =  (pstRealVideoBye)pInfo->PkgBuffer();
			//CLog::GetInstance()->Print("ID_CMD_REAL_VIDEO_BYE --------------------------\n szUacID:%s,szID:%s,nRet:%d\n\n",pReg->szUacID,pReg->szID,pReg->nRet);

			{				

			}
			break;
		}
	case ID_CMD_REGISTER:
		{
			pstRegister pReg =  (pstRegister)pInfo->PkgBuffer();
			CLog::GetInstance()->Print("ID_CMD_REGISTER --------------------------\n uacID:%s.uacIP:%s,uacPort:%d,IPType:%d,result:%d\n\n",pReg->szUacID,pReg->szUacIP,pReg->nUacPort,pReg->nIPType,pReg->nResult);
			system("pause");
			break;
		}
	default:
		CLog::GetInstance()->Print("error code:%d--------------------------\r\n",pInfo->GetCmd());
		break;
	}

}

CRealPlay::CRealPlay(void)
{
	m_sip = CSipProcesser::Instance();
	CAVDecodeRTPProxy::Instance()->Initiallize();
	//_init_log();
	
}

CRealPlay::~CRealPlay(void)
{
	//CAVDecodeRTPProxy::Instance()->Unitiallize();
}


int CRealPlay::StartRealPlay(pstStartRealPlay srp)
{
	//校验
	if(srp == NULL || srp->hWnd == NULL)
	{
		//LOG_ERROR("StartRealPlay: parameter error");
		CLog::GetInstance()->Print("StartRealPlay: parameter error");
		return 1;
	}
	CLog::GetInstance()->Print("StartRealPlay:Uac[%s],dev[%s],dstIP[%s],hwnd[%d]",srp->szUacID,srp->szDevID,srp->szRTPDstIP,srp->hWnd);


	//维护m_mapRealPlayData
	m_mapRealPlayData_cs.Lock();
	IterMapRealPlayData iterReal =  m_mapRealPlayData.find(srp->szDevID);
	if (iterReal == m_mapRealPlayData.end())
	{
		//调rtp库 获取本定端口
		int   nLocalPort = 0;
		int   nOpenID = 0;
		tagDevInfo devInfo;
		devInfo.strLocalIp = srp->szRTPDstIP;
		devInfo.nDecodeTag = 100;
		nOpenID = CAVDecodeRTPProxy::Instance()->OpenServer(devInfo,srp->hWnd,nLocalPort);
		if (nOpenID<0)
		{
			CLog::GetInstance()->Print("StartRealPlay:openserver fail,strLocalIp:%s,hwnd:%d,openID:%d",srp->szRTPDstIP,srp->hWnd,nOpenID);
			return 2;
		}


		//调sip库
		stGetRealVideoStart rvs;
		sprintf_s(rvs.szUacID,SG_DEVICE_CODE_LEN,"%s",srp->szUacID);
		sprintf_s(rvs.szID,SG_DEVICE_CODE_LEN,"%s",srp->szDevID);
		rvs.nUasPort = nLocalPort;
		rvs.nDecodertag = 100;
		if (!m_sip->RequestGetRealVideoStart(&rvs))
		{
			CLog::GetInstance()->Print("StartRealPlay: RequestGetRealVideoStart fail");
			return 3;
		}

		CLog::GetInstance()->Print("StartRealPlay:OpenServer success:dev[%s] openID[%d] localport[%d]",srp->szDevID,nOpenID,nLocalPort);
		pstRealPlayData pRealData = new stRealPlayData;
		pRealData->hWnd = srp->hWnd;
		pRealData->nOpenID = nOpenID;
		pRealData->nRecvPort = nLocalPort;
		pRealData->nStatus = 1;
		sprintf_s(pRealData->szRecvIP,MAX_FIELD_BYTES,"%s",srp->szRTPDstIP);
		sprintf_s(pRealData->szUacID,SG_DEVICE_CODE_LEN,"%s",srp->szUacID);
		sprintf_s(pRealData->szDevID,SG_DEVICE_CODE_LEN,"%s",srp->szDevID);
		m_mapRealPlayData.insert(mapRealPlayData::value_type(srp->szDevID,pRealData));
	}
	else
	{
		CLog::GetInstance()->Print("StartRealPlay:devID:%s is playing,status[%d]",srp->szDevID,iterReal->second->nStatus);
		m_mapRealPlayData_cs.UnLock();
		return 4;
	}
	m_mapRealPlayData_cs.UnLock();

	return 0;
}

int CRealPlay::StopRealPlay(pstStopRealPlay srp)
{
	//校验
	if(srp == NULL )
	{
		CLog::GetInstance()->Print("StopRealPlay: parameter error");
		return 4;
	}
	CLog::GetInstance()->Print("StopRealPlay:Uac[%s],dev[%s]",srp->szUacID,srp->szDevID);
	//维护m_mapRealPlayData
	m_mapRealPlayData_cs.Lock();
	IterMapRealPlayData iterReal =  m_mapRealPlayData.find(srp->szDevID);
	if (iterReal == m_mapRealPlayData.end())
	{
		CLog::GetInstance()->Print("StopRealPlay:find RealPlayData fail:dev[%s]",srp->szDevID);
		m_mapRealPlayData_cs.UnLock();
		return 1; 
	}
	else
	{		
		if (iterReal->second->nStatus != 2)
		{
			CLog::GetInstance()->Print("StopRealPlay:stop RealPlayData fail:dev[%s] status[%d]",srp->szDevID,iterReal->second->nStatus);
			m_mapRealPlayData_cs.UnLock();
			return 2;
		}

		CLog::GetInstance()->Print("StopRealPlay:devID:%s SendIP[%s] SendPort[%d] RecvIP[%s] RecvPort[%d] decodeTag[%d] sps[%s]",\
			srp->szDevID,iterReal->second->szSendIP,iterReal->second->nSendPort,iterReal->second->szRecvIP,\
			iterReal->second->nRecvPort,iterReal->second->nDecodeTag,iterReal->second->szSps);
		//sip
		stGetRealVideoEnd rvs;
		sprintf_s(rvs.szUacID,SG_DEVICE_CODE_LEN,"%s",srp->szUacID);
		sprintf_s(rvs.szID,SG_DEVICE_CODE_LEN,"%s",srp->szDevID);
		if (!m_sip->RequestGetRealVideoEnd(&rvs))
		{
			CLog::GetInstance()->Print("StopRealPlay: RequestGetRealVideoEnd fail");
			return 3;
		}

		iterReal->second->nStatus = 3;
	}
	m_mapRealPlayData_cs.UnLock();

	return 0;
}

void CRealPlay::StartRealPlayResp(pstRealVideo pReg)
{
	m_mapRealPlayData_cs.Lock();
	IterMapRealPlayData iterReal =  m_mapRealPlayData.find(pReg->szID);
	if (iterReal == m_mapRealPlayData.end())
	{
		CLog::GetInstance()->Print("CRealPlay SIPProFun:start real play:find RealPlayData fail:dev[%s]",pReg->szID);
		m_mapRealPlayData_cs.UnLock();
		return ;
	}
	else
	{
		if (iterReal->second->nStatus != 1)
		{
			CLog::GetInstance()->Print("CRealPlay SIPProFun:start real play  fail:dev[%s] status:%d",pReg->szID,iterReal->second->nStatus);
			m_mapRealPlayData_cs.UnLock();
			return ;
		}

		if (pReg->nRet == RET_START_REALVIDEO_OK)//开始视频成功
		{
			//维护m_mapRealPlayData
			sprintf_s(iterReal->second->szSendIP,SG_DEVICE_CODE_LEN,"%s",pReg->szSendIP);
			sprintf_s(iterReal->second->szSps,SG_SPS_LEN,"%s",pReg->szSps);
			iterReal->second->nStatus = 2;
			iterReal->second->nSendPort = pReg->nSendPort;
			iterReal->second->nDecodeTag = pReg->nDecodeTag;

			//rtp库
			tagDevInfo devInfo;
			devInfo.strLocalIp = pReg->szRecvIP;
			devInfo.strRTPDstAddress = pReg->szSendIP;
			devInfo.strSpsInfo = pReg->szSps;
			devInfo.nRTPDstPort = pReg->nSendPort;
			devInfo.nDecodeTag = pReg->nDecodeTag;
			devInfo.nLocalPort = pReg->nRecvPort;
			CLog::GetInstance()->Print("CRealPlay SIPProFun:devID:%s SendIP[%s] SendPort[%d] RecvIP[%s] RecvPort[%d] decodeTag[%d] sps[%s]",\
				pReg->szID,pReg->szSendIP,pReg->nSendPort,pReg->szRecvIP,pReg->nRecvPort,pReg->nDecodeTag,pReg->szSps);
			int nOpen = iterReal->second->nOpenID;
			if (nOpen > 0)
			{
				bool bRet = CAVDecodeRTPProxy::Instance()->StartPlay(nOpen,devInfo,0);
				CLog::GetInstance()->Print("CRealPlay SIPProFun:dev[%s] openid[%d] hwnd[%d] start realplay return:%d",pReg->szID,nOpen,iterReal->second->hWnd,bRet);

				if (bRet)
				{
					tagOptionInfo opt;
					opt.nType = EM_PLAY;
					bRet = CAVDecodeRTPProxy::Instance()->OptionPlay(nOpen,opt);
					CLog::GetInstance()->Print("CRealPlay SIPProFun:OptionPlay:dev[%s] openid[%d] nType:%d return:%d",pReg->szID,nOpen,opt.nType,bRet);
				}
				else{

				}

			}
			else
			{
				CLog::GetInstance()->Print("CRealPlay SIPProFun:dev[%s] openid[%d] start realplay fail",pReg->szID,nOpen);
			}	
		}
		else
		{
			CLog::GetInstance()->Print("CRealPlay SIPProFun:dev[%s]  start realplay fail,return %d",pReg->szID,pReg->nRet);
		}


	}
	m_mapRealPlayData_cs.UnLock();

}

void CRealPlay::StopRealPlayResp(pstRealVideoBye pReg)
{
	m_mapRealPlayData_cs.Lock();
	IterMapRealPlayData iterReal =  m_mapRealPlayData.find(pReg->szID);
	if (iterReal == m_mapRealPlayData.end())
	{
		CLog::GetInstance()->Print("CRealPlay SIPProFun:stop real video :find RealPlayData fail:dev[%s]",pReg->szID);
		m_mapRealPlayData_cs.UnLock();
		return ;
	}
	else
	{
		if (iterReal->second->nStatus != 3)
		{
			CLog::GetInstance()->Print("CRealPlay SIPProFun:stop real play  fail:dev[%s] status:%d",pReg->szID,iterReal->second->nStatus);
			m_mapRealPlayData_cs.UnLock();
			return ;

		}


		if (pReg->nRet == RET_START_REALVIDEO_BYE_OK)//开始视频成功
		{
			int nOpen = iterReal->second->nOpenID;
			if (nOpen > 0)
			{
				bool bRet = CAVDecodeRTPProxy::Instance()->CloseServer(nOpen);
				iterReal->second->nStatus = 4;
				delete iterReal->second;
				iterReal->second = NULL;
				m_mapRealPlayData.erase(iterReal);
				CLog::GetInstance()->Print("CRealPlay SIPProFun:dev[%s] openid[%d] stop realplay return:%d",pReg->szID,nOpen,bRet);

			}
			else
			{
				CLog::GetInstance()->Print("CRealPlay SIPProFun:dev[%s] openid[%d] stop realplay fail",pReg->szID,nOpen);
			}	

		}
		else
		{
			CLog::GetInstance()->Print("CRealPlay SIPProFun:dev[%s]  stop realplay fail,return %d",pReg->szID,pReg->nRet);

		}
	}
	m_mapRealPlayData_cs.UnLock();
}

int CRealPlay::OperatorPTZ(pstGetPTZ pPTZ)
{
	return m_sip->RequestGetPTZ(pPTZ);
}

int CRealPlay::RequestGetSubAlarm(pstGetSubAlarm subAlarm)
{
	return m_sip->RequestGetSubAlarm(subAlarm);
}

int CRealPlay::RequestGetSubDev(pstGetSubDev subDev)
{
	return m_sip->RequestGetSubDev(subDev);
}

int CRealPlay::RequestGetResource(pstGetResource res)
{
	return m_sip->RequestGetResource(res);
}

//pstRealPlayData CRealPlay::FindbyDevID(std::string strDevID)
//{
//	m_mapRealPlayData_cs.Lock();
//	IterMapRealPlayData iterReal =  m_mapRealPlayData.find(strDevID);
//	if (iterReal == m_mapRealPlayData.end())
//	{
//		LOG_ERROR("SIPProFun:stop real video :find RealPlayData fail:dev[%s]",strDevID);
//		m_mapRealPlayData_cs.UnLock();
//		return NULL;
//	}
//	return iterReal->second;
//
//}
