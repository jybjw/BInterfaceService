#pragma once
#ifndef SIPWRAPPER_H
#define  SIPWRAPPER_H

#include "XLog.h"
#include "XThread.h"
#include "TaskThread.h" 
#include "TaskProcesser.h"
#include "SipDefine.h"
#include "NotifyManager.h"
#include "PkgMessage.h"
#include "Sdp.h"
#pragma  comment(lib,"../lib/Sdp.lib")
#pragma comment(lib,"ws2_32.lib")
#ifdef _DEBUG
#pragma comment(lib,"../lib/XmlLib_1.0.0_MDd.lib")
#pragma comment(lib, "../lib/SipLib_d.lib")
#else
#pragma comment(lib,"../lib/XmlLib_1.0.0_Md.lib")
#pragma comment(lib, "../lib/SipLib.lib")
#endif //_DEBUG

typedef enum{
	SIP_IDLE     = 0,
	SIP_REGISTER_ACCOUNT,//鉴权
	SIP_REGISTER,  //sip注册收到回复,注册完成
	SIP_UNREGISTER,    //注销 
}SIPACTION;    

//uac信息
struct SipUac{
	int     nState;
	int     nIPType;
	int     nUacPort;           //UasPort
	time_t  tRefresh;
	int     nExpires;
	char    szUacID[SG_DEVICE_CODE_LEN];	    //UasID
	char    szUacIP[MAX_FIELD_BYTES]; 	         //UasIP
	char    szSipHandler[MAX_FIELD_BYTES];
	char    szCallID[MAX_FIELD_BYTES];
	SipUac()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szUacIP,0,MAX_FIELD_BYTES);
		memset(szSipHandler,0,MAX_FIELD_BYTES);
		nState = 0;
		nIPType = 0;
		nUacPort =0;
		tRefresh = 0;
		nExpires =0;
	}

};
typedef SipUac* pSipUac;

//realdata信息
struct RealData{
	char    szID[SG_DEVICE_CODE_LEN];
	char    szUacID[SG_DEVICE_CODE_LEN];	    //UasID
	int     nUasPort;
	int     nDecoderTag;
	time_t  lTime;
	RealData()
	{
		memset(szID,0,SG_DEVICE_CODE_LEN);
		nUasPort = 0;
		nDecoderTag = 0;
		lTime = 0;
	}
};
typedef RealData* pRealData;

//订阅告警
struct stSubAlarmItem{
	int     nType;
	char    szDevID[SG_DEVICE_CODE_LEN];
	stSubAlarmItem()
	{
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		nType = 0;
	}
};
typedef stSubAlarmItem* pstSubAlarmItem;

struct stSubAlarm{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char	szCallID[MAX_FIELD_BYTES];			    //handle
	int     nExpires;
	int nNowExpire;
	time_t  lTime;
	time_t  lStartTime;
	int     nStatus;
	std::vector<stGetSubAlarmItem> SubAlarmItem;
	stSubAlarm()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szCallID,0,MAX_FIELD_BYTES);
		nStatus = 0;
		lStartTime =0;
		lTime = 0;
		nExpires =0;
	}
};
typedef stSubAlarm* pstSubAlarm;

//订阅设备
struct stSubDevItem{
	int     nState;
	char    szDevID[SG_DEVICE_CODE_LEN];
	stSubDevItem()
	{
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		nState = 0;
	}
};
typedef stSubDevItem* pstSubDevItem;

struct stSubDev{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char	szCallID[MAX_FIELD_BYTES];			    //handle
	int     nExpires; //设定值
	int     nNowExpire; //实时值
	time_t  lTime;//订阅成功事件
	time_t  lStartTime;//开始处理订阅事件时间
	int     nStatus;//0 初始化 1 请求订阅 2 订阅成功
 	std::vector<stGetSubDevItem> SubDevItem;
	stSubDev()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szCallID,0,MAX_FIELD_BYTES);
		nStatus = 0;
		lStartTime =0;
		lTime = 0;
		nExpires =0;
	}
};
typedef stSubDev* pstSubDev;

//reqID信息
struct ReqIDFLowTime{
	int     nFlowID;
	time_t  lTime;
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szDevID[SG_DEVICE_CODE_LEN];
	ReqIDFLowTime()
	{
		nFlowID = 0;
		lTime =0 ;
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
	}
};
typedef ReqIDFLowTime* pReqIDFLowTime;

//callID信息
struct CallIDFLowTime{
	int     nFlowID;
	time_t  lTime;
	CallIDFLowTime()
	{
		nFlowID = 0;
		lTime =0 ;
	}
};
typedef CallIDFLowTime* pCallIDFLowTime;

//realplay dev
struct stRealPlayDev{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char	szCallID[MAX_FIELD_BYTES];	
	char    szSipCallID[MAX_FIELD_BYTES];
	int     nstate;//0 初始化 1 发送开始视频消息 2 收到开始视频消息  3 发送停止视频消息 4 接受停止视频消息
	time_t  tStartPlay;//码流开始发送时间
	time_t  tStopPlay;//请求停止视频消息发送时间
	stRealPlayDev()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szCallID,0,MAX_FIELD_BYTES);
		nstate = 0;
		tStartPlay = 0;
		tStopPlay =0;
	}
};
typedef stRealPlayDev* pstRealPlayDev;


typedef std::map<std::string,SipUac> mapSipUac;
typedef std::map<std::string,SipUac>::iterator IterMapSipUac;


//需管理的结构类型

typedef std::map<std::string,CallIDFLowTime> mapCallIDFlow; //callid,流程id
typedef std::map<std::string,CallIDFLowTime>::iterator ItermapCallIDFlow; 

typedef std::map<int,ReqIDFLowTime> mapReqIDFlow; //requestID,流程id
typedef std::map<int,ReqIDFLowTime>::iterator ItermapReqIDFlow;

typedef std::map<int,RealData> mapReqIDRealData; //requestID,流程id
typedef std::map<int,RealData>::iterator ItermapReqIDRealData;


typedef std::map<std::string,stRealPlayDev>  mapDevCallID;//devID real信息
typedef std::map<std::string,stRealPlayDev>::iterator  ItermapDevCallID;

//typedef std::map<std::string,stSubAlarm> mapSubAlarm; //设备id,订阅信息
//typedef std::map<std::string,stSubAlarm>::iterator ItermapSubAlarm;
//
//typedef std::map<std::string,stSubDev> mapSubDev; //设备id,订阅信息
//typedef std::map<std::string,stSubDev>::iterator ItermapSubDev;


typedef std::list<stSubAlarm> listSubAlarm;
typedef std::list<stSubAlarm>::iterator IterlistSubAlarm;

typedef std::list<stSubDev> listSubDev;
typedef std::list<stSubDev>::iterator IterlistSubDev;


typedef std::deque<PkgMessage> QuePkgMessage;
typedef void(*SIPProcessFunction)(PkgMessage *pInfo);//回调函数，调用方在此函数中处理从sip库中获取的信息

class CSipWrapper
{
public:
	static SIPProcessFunction            m_funSipProcess;
	static CSipWrapper*     Instance();
	static void             Destory();	
	//测试接口
	int  Test(int nArg);		

	//提供给业务层的接口
	void SetParam(SipProcesserParam* st,SIPProcessFunction fun);
	int  OpenProcesser();
	int  CloseProcesser();	

	bool RequestSetNetCfg(pstSetNetCfg Odev);
	bool RequestGetNetCfg(pstGetNetCfg Odev);
	bool RequestOperateDev(pstOperateDev Odev);
	bool RequestSetDevTime(pstSetDevTime tm);
	bool RequestGetResource(pstGetResource res);	
	bool RequestGetHistoryVideo(pstGetHistoryVideo hisVideo);
	bool RequestGetRealVideoStart(pstGetRealVideoStart RealVideo);
	bool RequestGetRealVideoEnd(pstGetRealVideoEnd RealVideo);
	bool RequestGetPTZ(pstGetPTZ PTZ);
	bool RequestGetSubAlarm(pstGetSubAlarm SubAlarm);
	bool RequestGetSubDev(pstGetSubDev SubDev);
protected:
	//发送给业务层的接口	
	template<typename T>
	void SendToBusiness(int nType,T& st,int nCseqNo = -1);

	//响应协议层 各流程处理函数
	void SIPResponseAck(SipRequestInfo *pSipInfo);
	void SIPResponseMessage(SipRequestInfo* pSipInfo);	
	void SIPResponseSub(SipRequestInfo* pSipInfo);


	void SIPResponseGetNetCfg(SipRequestInfo* pSipInfo,string strUac);
	void SIPResponseSetNetCfg(SipRequestInfo* pSipInfo,string strUac);
	void SIPResponseOperateDevAck(SipRequestInfo* pSipInfo,string strUac);
	void SIPResponseSetDevTime(SipRequestInfo* pSipInfo,string strUac);
	void SIPResponseRegister(SipRequestInfo *pSipInfo);
	void SIPResponseNotify(SipRequestInfo *pSipInfo);	
	void SIPResponseGetResource(SipRequestInfo *pSipInfo);
	void SIPResponseGetHistory(SipRequestInfo* pSipInfo);
	void SIPResponseGetPTZ(SipRequestInfo* pSipInfo,string strUac,string strDev);
	void SIPResponseSubAlarm(SipRequestInfo* pSipInfo);
	void SIPResponseSubDev(SipRequestInfo* pSipInfo);	
	void SIPResponseRealVideoStart(SipRequestInfo* pSipInfo);
	void SIPResponseRealVideoEnd(SipRequestInfo* pSipInfo);		

	bool ParseNotify(char *xmlbuf, char* szEvtType,pstVecNotify pSipNotify);
	bool ParseNotifyAlarm(char *xmlbuf, char* szEvtType,pstNotifyAlarm pSipNotify);
	bool ParseResource(char *xmlbuf, pstVecResource pSipResource);
	bool ParseGetHistory(char *xmlbuf, pstVecHistoryVideo pSipHistoryVideo);	
	bool ParseRealVideoAckSdp(string& strBody, pstRealVideo pSipRealVideo);
	bool ParseSetDevTime(char *xmlbuf, pstSetDevTimeAck pDevTime);
	bool ParseOperDev(char *xmlbuf, pstOperateDevAck pOperDev);
	bool ParseGetNetCfg(char *xmlbuf, pstGetNetCfgAck pOperDev);
	bool ParseSetNetCfg(char *xmlbuf, pstSetNetCfgAck pOperDev);

	//发送给协议层处理函数
	int  SendNotify(int nRequestId ,TSIPMessage *pMessage, const std::string& sContext);
	int  SendRequest(SIP_METHOD nMethodType,int& nRequestID,TSIPMessagePtr pSIPMessage, char* szBody);
	int  SendResponse(int nRequestID, SIP_METHOD nMethodType,int nStatusCode, TSIPMessagePtr pMessage, char* szBody);
	//数据封装层内部函数
	SipUac* GetSipUacByUacID(std::string& UacCode);
	int  GetRtpPort();
	bool BuildContentType(TSIPMessage *pSipMessage,const std::string& uacCode,char* pszContent);
	bool BuildMessageDevURI(TSIPMessage *pSIPMessage,const std::string& uacCode,const std::string& DevCode);
	bool BuildMessageURI(TSIPMessage *pSIPMessage,const std::string& uacCode);
	bool BuildInviteURI(TSIPMessage *pSIPMessage,const std::string& uacCode,const std::string& DevCode);
	bool BuildContact(TSIPMessage *pSIPMessage, std::string uacCode);
	//bool BuildDevContact(TSIPMessage *pSIPMessage, std::string DecCode);
	bool IsValidDevID(char* pCh);
	int  JudgeDevType(char* pCh);

	void   SIPWrapperProcess(SipRequestInfo *pInfo);
	static  void ProcessSipRequestMsgCallBack(int nOpenID, int nPeerID, int nMethodType, TSIPMessage *pSIPMessage, void *pUser);
	static  void ProcessSipResponseMsgCallBack(int nOpenID, int nPeerID, int nStatusCode, int nMethodType, TSIPMessage *pSIPMessage, void *pUser);
	static  void SIP_InfoIn(int nOpenID, int nClientID, int nMethodType, int nStatusCode, TSIPMessage *pSIPMessage, void *pUser);
	static void  __stdcall  SIP_InfoOut(int num, void *p1, void *p);
	static void  SipLogCallBack(int nOpenID, int nErrorCode, char *szMessage, void *pUser);  

	//线程函数及相关
	static  unsigned __stdcall   ReqTimeThreadFun(void* pParam);  
	static  unsigned __stdcall   OtherTimeThreadFun(void* pParam);  
	static  unsigned __stdcall   RefreshSubThreadFun(void* pParam); 
	static  unsigned __stdcall	 CheckRegisterThreadFun(void* pParam); 
	void    CheckReqIDTimeout();
	void    CheckCallIDTimeout();
	void    CheckRealVideoTimeout();
	void    RefreshSub(); 
	void    CheckRegister();
	void    SendRefreshSubDev(pstSubDev pSubDevm,time_t expire);
	void    SendRefreshSubAlarm(pstSubAlarm pSubAlarm,time_t expire);
private:
	//固定变量
	xbase::XThread                       m_ThreadReqTime;		// 维护线程 监测reqid  
	xbase::XThread                       m_ThreadOtherTime;		// 维护线程 监测callid 以及 realvideo
	xbase::XThread                       m_ThreadRefreshSub;	// 定时线程 刷新订阅
	xbase::XThread                       m_ThreadCheckRegister; // 定时线程 监测注册是否超时

	CTaskProcesser<SipRequestInfo>       m_SipTaskProcesser;
	static CSipWrapper*                  m_pSipWrapper;		
	SipProcesserParam                    m_stSipParam;
	//运行时变量
	int									 m_nOpenClientId; 
	bool                                 m_bIsV4;
	std::string                          m_strUasID;
	char*                                m_pUriFormat;

	mapSipUac                            m_mapSipUac;//仅注册成功才添加，过期或者注销才删除
	XCritical                            m_mapSipUac_cs;	

	mapReqIDFlow                         m_mapReqIDFlow;
	XCritical                            m_mapReqIDFlow_cs;

	listSubDev							 m_listSubDev;
	XCritical                            m_mapSubDev_cs;

	listSubAlarm                         m_listSubAlarm;
	XCritical                            m_mapSubAlarm_cs;

	mapReqIDRealData                     m_mapReqIDRealData;
	XCritical                            m_mapReqIDRealData_cs;

	mapCallIDFlow                        m_mapCallIDFlow;
	XCritical                            m_mapCallIDFlow_cs;

	mapDevCallID                         m_mapDevCallID;
	XCritical							 m_mapDevCallID_cs;

	

	int                                  m_nRtpDstPort;
	XCritical                            m_rtp_cs;

public:
	CSipWrapper();
	~CSipWrapper();
};

#endif