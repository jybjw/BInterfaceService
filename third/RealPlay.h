#pragma once

#include "AVDecodeRTPProxy.h"
#include "XCritical.h"
#include "SipProcesser.h"
//#include "XLog.h"

struct DevInfo
{
	char szUacID[SG_DEVICE_CODE_LEN];
	char szChanID[SG_DEVICE_CODE_LEN];
	DevInfo()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szChanID,0,SG_DEVICE_CODE_LEN);
	}
};

struct stStartRealPlay
{
	HWND	hWnd;
	char    szRTPDstIP[MAX_FIELD_BYTES];
	char    szDevID[SG_DEVICE_CODE_LEN];
	char    szUacID[SG_DEVICE_CODE_LEN];

	stStartRealPlay()
	{
		hWnd = NULL;
		memset(szRTPDstIP,0,MAX_FIELD_BYTES);
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		memset(szUacID,0,SG_DEVICE_CODE_LEN);

	}
};
typedef stStartRealPlay* pstStartRealPlay;

struct stRealPlayData
{
	HWND	hWnd;
	int     nOpenID;
	int     nStatus;//0 初始化 1 开始视频
	int     nSendPort;
	int     nRecvPort;
	int     nDecodeTag;

	char    szDevID[SG_DEVICE_CODE_LEN];
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szSendIP[MAX_FIELD_BYTES];
	char    szRecvIP[MAX_FIELD_BYTES];	
	char    szSps[SG_SPS_LEN];


	stRealPlayData()
	{
		hWnd = NULL;
		nOpenID = 0;
		nStatus = 0;
		nSendPort = 0;
		nRecvPort = 0;
		nDecodeTag = 0;
		memset(szSps,0,SG_SPS_LEN);
		memset(szSendIP,0,MAX_FIELD_BYTES);
		memset(szRecvIP,0,MAX_FIELD_BYTES);
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
	}
};
typedef stRealPlayData* pstRealPlayData;

struct stStopRealPlay
{
	char    szDevID[SG_DEVICE_CODE_LEN];
	char    szUacID[SG_DEVICE_CODE_LEN];
	stStopRealPlay()
	{
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
	}
};
typedef stStopRealPlay* pstStopRealPlay;

typedef map<std::string,pstRealPlayData> mapRealPlayData;
typedef map<std::string,pstRealPlayData>::iterator IterMapRealPlayData;

class CRealPlay
{
public:
	CRealPlay(void);
	~CRealPlay(void);
public:
	static void SIPProFun(PkgMessage *pInfo);
	int StartRealPlay(pstStartRealPlay srp);
	int StopRealPlay(pstStopRealPlay srp);

	int OperatorPTZ(pstGetPTZ pPTZ);
	int RequestGetSubAlarm(pstGetSubAlarm subAlarm);
	int RequestGetSubDev(pstGetSubDev subDev);
	int RequestGetResource(pstGetResource res);


	static void StartRealPlayResp(pstRealVideo pReg);
	static void StopRealPlayResp(pstRealVideoBye pReg);
	//pstRealPlayData FindbyDevID(std::string strDevID);
private:
	static CAVDecodeRTPProxy      m_rtp;
	static CSipProcesser*         m_sip;

	static mapRealPlayData        m_mapRealPlayData;
	static xbase::XCritical       m_mapRealPlayData_cs;
};
