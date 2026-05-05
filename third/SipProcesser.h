// The following ifdef block is the standard way of creating macros which make exporting 
// from a DLL simpler. All files within this DLL are compiled with the SIPPROCESSER_EXPORTS
// symbol defined on the command line. this symbol should not be defined on any project
// that uses this DLL. This way any other project whose source files include this file see 
// SIPPROCESSER_API functions as being imported from a DLL, whereas this DLL sees symbols
// defined with this macro as being exported.

#pragma  once
#ifndef SIP_PROCESSER_H
#define SIP_PROCESSER_H


#ifdef SIPPROCESSER_EXPORTS
#define SIPPROCESSER_API __declspec(dllexport)
#else
#define SIPPROCESSER_API __declspec(dllimport)
#endif

extern SIPPROCESSER_API int nSipProcesser;
SIPPROCESSER_API int fnSipProcesser(void);

#include "SipDefine.h"
#include "SipWrapper.h"

#define  g_SipWrapper CSipWrapper::Instance()

class SIPPROCESSER_API CSipProcesser {
private:
	CSipProcesser();
	~CSipProcesser();	
public:
	static CSipProcesser*   Instance();
	static void             Destory();	
	int  Test(int nArg);

	//dll 对外接口
	void SetParam(SipProcesserParam* st,SIPProcessFunction fun);
	int  OpenProcesser();//打开sip库
	int  CloseProcesser();//关闭sip库

	bool RequestSetNetCfg(pstSetNetCfg Odev);
	bool RequestGetNetCfg(pstGetNetCfg Odev);
	bool RequestOperateDev(pstOperateDev Odev);
	bool RequestSetDevTime(pstSetDevTime tm);
	bool RequestGetResource(pstGetResource res);//获取资源
	bool RequestGetHistoryVideo(pstGetHistoryVideo hisVideo);//检索视频
	bool RequestGetRealVideoStart(pstGetRealVideoStart RealVideo);//开始实时视频
	bool RequestGetRealVideoEnd(pstGetRealVideoEnd RealVideo);//停止实时视频
	bool RequestGetPTZ(pstGetPTZ PTZ);//PTZ控制
	bool RequestGetSubAlarm(pstGetSubAlarm SubAlarm);//订阅告警
	bool RequestGetSubDev(pstGetSubDev SubDev);//订阅设备状态
private:
	static CSipProcesser*                m_pSipProcessor;
};

#endif