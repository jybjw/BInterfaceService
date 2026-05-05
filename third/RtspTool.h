#pragma once

#include <string>
#include "TaskProcesser.h"
#include "rtsp_protocol.h"
#include "rtsp_base_struct.h"
#include "AVDecodeRTPProxy.h"
using namespace std;

enum emHistoryPlayOption
{
	EM_HISTORY_PLAY = 0,
	EM_HISTORY_PLAYBYPOS,
	EM_HISTORY_PAUSE,
	EM_HISTORY_FAST,
	EM_HISTORY_SLOW,
	EM_HISTORY_STOP
};
typedef struct tagRtspPlayInfo
{
	string strRtspFileUrl;
	string strLocalIP;
	int nServerPort;
	int nLocalRTPOpenID;
	int nLocalRTSPOpenID;
	int    nTimeType;
	int   nDecodeTag;
	bool  bPlay;
	HWND hWnd;
	HANDLE hDecodeHandle;
	double chrange_start;               //录像的开始时间
	double range_end;                   //录像的结束时间
	char* pchSPS;
	float fScale;                      //当前播放速率  
	float fPreScale;                   // 原来播放速率 
	int   nUserCount;                  //引用计数

	tagRtspPlayInfo(tagRtspPlayInfo& temp)
	{
		strRtspFileUrl = temp.strRtspFileUrl;
		strLocalIP = temp.strLocalIP;
		nServerPort = temp.nServerPort;
		nLocalRTPOpenID = temp.nLocalRTPOpenID;
		nLocalRTSPOpenID = temp.nLocalRTSPOpenID;
		nTimeType = temp.nTimeType;
		nDecodeTag = temp.nDecodeTag;
		hWnd = temp.hWnd;
		hDecodeHandle = temp.hDecodeHandle;
		chrange_start = temp.chrange_start;
		range_end = temp.range_end;
		fScale = temp.fScale;
		nUserCount = 1;
		if (temp.pchSPS != NULL)
		{
			pchSPS = new char[strlen(temp.pchSPS) + 1];
			memset(pchSPS, 0, strlen(temp.pchSPS) + 1);
			strncpy(pchSPS, temp.pchSPS, strlen(temp.pchSPS));
		}
		else
		{
			pchSPS = NULL;
		}

	}

	tagRtspPlayInfo()
	{
		strRtspFileUrl ="";
		strLocalIP="";
		nServerPort = 0;
		nLocalRTSPOpenID = -1;
		nLocalRTPOpenID = -1;
		nTimeType = -1;
		nDecodeTag = 0;
		hWnd = NULL;
		hDecodeHandle = NULL;
		chrange_start = 0;
		range_end = 0;
		pchSPS = NULL;
		fScale = 0;
		nUserCount = 0;
		bPlay = false;
	}

	~tagRtspPlayInfo()
	{
		if (pchSPS != NULL)
		{
			delete[] pchSPS;
			pchSPS = NULL;
		}
	}
}TRtspPlayInfo;

class CRTPInfo
{
public:
	char * szPacketData;
	int nPacketLen;
	int nOpenID;

	CRTPInfo()
	{
		nOpenID = -1;
		nPacketLen = 0;
		szPacketData = NULL;
	}

	~CRTPInfo()
	{

	}
};

class CRTSPInfo
{
public:
	int nOpenID;
	int nIPType;
	string szSessionID;
	int nMethodType;
	void *pRequestData;
	int nDataLen;
	int nStatusCode;
	void *pUser;
	CRTSPInfo()
	{
		nOpenID = -1;
		nIPType = -1;
		szSessionID = "";
		nMethodType = -1;
		pRequestData = NULL;
		nDataLen = -1;
		pUser = NULL;
		nStatusCode = 200;
	}
	~CRTSPInfo()
	{
	}
};

class CRtspTool
{
public:
	CRtspTool(void);
	~CRtspTool(void);

public:
	void StartHistoryPlay(HWND hWnd, TRtspPlayInfo tRtspPlayInfo);
	void StopHistoryPlay(HWND hWnd);
	void OptionHistoryPlay(HWND hWnd, emHistoryPlayOption emPlayOptionType, float fPos = 0);
	bool Initialize();
	bool UnInitialize();
	bool SetRtspPortRang(int nPortMin, int nPortMax);
	void AddRTSPInfoByRTPOpenID(TRtspPlayInfo* pRtspPlayInfo, int nOpenID);
	void DelRTSPInfoByRTPOpenID(int nOpenID);
	void AddRTSPInfoByRTSPOpenID(TRtspPlayInfo* pRtspPlayInfo, int nOpenID);
	void DelRTSPInfoByRTSPOpenID(int nOpenID);
	void AddRTSPInfoByHWND(TRtspPlayInfo* pRtspPlayInfo, HWND hWnd);
	void DelRTSPInfoByHWND(HWND hWnd);
	void OnOptions(int nOpenID, TOptionsResponse* pOptionsRes,int nStatusCode);
	void OnPlay(int nOpenID, TPlayResponse* pPlayRes, int nStatusCode);
	void OnDescribe(int nOpenID, TDescribeResponse* pDescribeRes,int nStatusCode);
	void OnSetup(int nOpenID, TSetupResponse* pSetupRes, int nStatusCode);
	void OnPause(int nOpenID, int nStatusCode);
	void OnTearDown(int nOpenID, TTearDownResponse* pTearDownRes,int nStatusCode);
	void OnAnnounce(int nOpenID, TAnnounceResponse* pAnnounceRes, int nStatusCode);
	std::map<int, TRtspPlayInfo*>& GetRTPOpenIDRTSPInfo();
	std::map<int,TRtspPlayInfo*>& GetRTSPOpenIDRTSPInfo();
	std::map<HWND, TRtspPlayInfo*>& GetHwndRtspInfo();
	CAVDecodeRTPProxy GetDecodeProxy();

	static int  RTSPC_RecvRequestCBFunc(int nOpenID, int nIPType, char * szSessionID, 
		int nMethodType, void *pRequestData, int nDataLen, void *pUser);
	static int  RTSPC_RecvResponseCBFunc(int nOpenID, int nIPType, char * szSessionID,  int nMethodType,
		int nStatusCode, void *pRequestData, int nDataLen, void* pUser);

	static void RTSPC_LogCBFunc( int nOpenID, int nErrorCode, char *szMessage, void *pUser );
	static void _stdcall RTSPS_RequestOut(int num, void *p1, void *p2);
	static const char* getRtspMethod(const int nMethodType);
	void DealNoDataDev();

public:
	CTaskProcesser<CRTSPInfo> m_RtspProcesser;                                //Rtsp消息多线程管理处理
	CTaskProcesser<CRTPInfo> m_MessageProcesser;

private:
	int  OpenClient(string strServerIP, string strLocalIP, int nServerPort);
	static int  ChangeSPS(const char * strsps,BYTE *sps);


private:
	CRITICAL_SECTION m_ctrlMapRTPOpenIDRTSPCritical;
	CRITICAL_SECTION m_ctrlMapHwndRtspCritical;
	CRITICAL_SECTION m_ctrlMapRTSPOpenIDCritical;
	std::map<int, TRtspPlayInfo*> m_mapRTPOpenIDRTSPInfo;
	std::map<int,TRtspPlayInfo*> m_mapRTSPOpenIDRTSPInfo;
	std::map<HWND,TRtspPlayInfo*> m_mapHwndRtspInfo;
	std::map<int,char*> m_mapOpenIDSPS;
};
