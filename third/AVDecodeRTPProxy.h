#pragma once

#include <string>
#include <map>
#include "SGPlayer_Struct.h"

using namespace std;
enum emOptionType
{
	EM_PLAY = 0,
	EM_PLAY_PLAYBYPOS,
	EM_PAUSE,
	EM_FAST,
	EM_SLOW
};
typedef struct tagOptionInfo
{
	emOptionType nType;
	int nSeconds;
}TOptionInfo;

typedef struct tagDevInfo
{
	string strLocalIp;
	string strRTPDstAddress;
	string strSpsInfo;
	int    nRTPDstPort;
	int    nDecodeTag;
	int    nLocalPort;  //实时视频需要

}TDevInfo;

struct tagMsgInfo
{
	int nOpenID;
	int nType;   // 0 timeout
};

struct tagDevPlayInfo
{
	HWND hWnd;
	HANDLE hDecodeHandle;
	int nDecodeTag;
	bool bPlay;

	tagDevPlayInfo()
	{
		hWnd = NULL;
		hDecodeHandle = NULL;
		nDecodeTag = -1;
		bPlay = false;
	}
};

typedef void (*RecvMsg)(tagMsgInfo tMsg);

class CAVDecodeRTPProxy
{
public:
	static CAVDecodeRTPProxy* Instance();
private:
	static CAVDecodeRTPProxy* m_pInstance;
private:
	CAVDecodeRTPProxy(void);
	~CAVDecodeRTPProxy(void);

public:
	int OpenServer(tagDevInfo devInfo,HWND hWnd,int& nLocalPort);      //devInfo 设备信息， 返回值为RTPOpenID   ,  nLocalPort 本端LocalPort
	bool CloseServer(int nOpenID);    //devInfo 同上   
	bool StartPlay(int nOpenID,tagDevInfo devInfo, int nPlayType);      //devInfo 开始播放 nPlayType 0 实时  1 历史视频
	bool OptionPlay(int nOpenID,tagOptionInfo tOptionInfo); // nType 为 FAST,SLOW,SUSPEND,PLAY,PLAYBYPOS; nSecond 为时间
	bool Initiallize();
	bool Unitiallize();
	void SetRecvMsgCallBack(int nOpenID,RecvMsg Recvfunc);
	static void RTP_RecvRTPCBFunc( int nOpenID, int nClientID, unsigned int nSeqNo, int nPayLoadType, char * szPacketData, int nPacketLen, int nTimeStamp, void*pUser);
	static void RTP_RecvRTCPTimeOutCBFunc(int nOpenID, char * szDestIPAddr, int nDestPort, void* pUser);
	static void RTP_RecvRTCPCBFunc(int nOpenID, int nClientID, char * szPacketData, int nPacketLen, void*pUser);
	void InputData(int decodeTag,HANDLE hHandle, TStreamDataParams* pStreamInData);
	RecvMsg GetRTCPTimeOutFuncByOpenID(int nOpenID);
	tagDevPlayInfo* GetDevPlayInfoByOpenID(int nOpenID);
private:
	int ChangeSPS(const char * strsps,BYTE *sps);
	bool m_bInitialize;

private:
	std::map<int,tagDevPlayInfo*> m_mapOpenIDDevPlayInfo;	
	std::map<int, RecvMsg> m_mapRtpOpenIDRtcpTimeoutFunc;
	CRITICAL_SECTION m_crMapOpenIDDevPlayInfo;
	CRITICAL_SECTION m_crMapOpenIDRTCPTimeoutFunc;

	int m_nLogOpenID;

};
