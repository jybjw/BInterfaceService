#ifndef _RTPLIB_H_
#define _RTPLIB_H_


#ifdef __cplusplus
extern "C" {
#endif

#ifdef RTPLIB_EXPORTS
#define RTPLIB_API __declspec(dllexport)
#else
#define RTPLIB_API __declspec(dllimport)

#pragma comment(lib,"Rtplib.lib")
#endif

enum ErrorCode{
	ERROR_NORMAL	  = 0,
	ERR_FUNCTION_NOT  = 700,	//对应功能暂未实现
	ERR_INVALID_PARAM = 701,	//参数输入错误
	ERR_ALREADY_LOAD  = 702,	//SDK已经加载
	ERR_PORT_USED	  =	703,	//端口被占用
	ERR_SERVER_LINK   = 704,	//服务端连接失败
	ERR_NET_LINK	  = 705		//网络异常，断开连接
};



//接收RTCP数据回调函数
typedef void (*RTP_RecvRTCPCBFun)( int nOpenID, int nClientID, char * szPacketData, int nPacketLen, void*pUser);

//接收RTCP数据超时回调函数
typedef void (*RTP_RecvRTCPTimeOutCBFun) (int nOpenID, char * szDestIPAddr, int nDestPort, void* pUser);

//接收RTP数据回调函数
typedef void (*RTP_RecvRTPCBFun) ( int nOpenID, int nClientID, unsigned int nSeqNo, int nPayLoadType, char * szPacketData, int nPacketLen, int nTimeStamp, void*pUser);


//日志打印回调函数
typedef void (*RTP_LogCBFun)( int nOpenID, int nErrorCode, char *szMessage, void *pUser);


//SDK初始化函数
RTPLIB_API bool RTP_Initialize();

//SDK反初始化函数
RTPLIB_API bool RTP_Uninitialize();

//客户端

//打开连接客户端
RTPLIB_API int RTP_OpenClient( int nTimeStampUnit, char * szLocalIP, int *pLocalPort, bool bMulticast, int nBuffSize);

//设置接收到RTCP数据回调函数
RTPLIB_API bool RTP_SetRTCPRecvCallback ( int nOpenID, RTP_RecvRTCPCBFun pFunction, void * pUser);

//设置接收到RTCP数据超时回调函数
RTPLIB_API bool RTP_SetRTCPTimeOutCallback ( int nOpenID, RTP_RecvRTCPTimeOutCBFun pFunction, int nRecvTimeOut, int nSendTimeOut, void* pUser);

//发送RTP数据包
RTPLIB_API bool RTP_SendRTPPacket( int nOpenID, char *szPacketData, int nDataLen, int nPayloadType=0, bool bMark=false, int nTimestampInc=10);

//发送RTCP数据包(暂时不用)
RTPLIB_API bool RTP_SendRTCPPacket(int nOpenID, int nRTCPType, char *szPacketData, int nDataLen);

//设置本地端口选择范围
RTPLIB_API bool RTP_SetPortRange( int nMinPort, int nMaxPort);

//设置RTP收发网络缓冲区大小
RTPLIB_API bool RTP_SetRTPBuffSize( int nOpenID, int nBuffType, int nBuffSize);

//添加发送目标地址
RTPLIB_API bool RTP_AddRTPDestAddr ( int nOpenID, char *szDestAddr, int nDestPort);

//删除发送目标地址
RTPLIB_API bool RTP_RemoveRTPDestAddr ( int nOpenID, char *szDestAddr, int nDestPort);

//关闭本地客户端
RTPLIB_API bool RTP_CloseClient( int nOpenID);

//服务端

//打开（创建）本地服务
RTPLIB_API int RTP_OpenServer( int nTimeStampUnit, char * szLocalIP, int *pLocalPort, int nBuffSize);

//添加发送源地址
RTPLIB_API bool RTP_AddRTPSourceAddr ( int nOpenID, char *szSourceAddr, int nSourcePort);

//删除发送源地址
RTPLIB_API bool RTP_RemoveRTPSourceAddr ( int nOpenID, char *szSourceAddr, int nSourcePort);

//设置接收到RTP数据回调函数
RTPLIB_API bool RTP_SetRTPRecvCallback ( int nOpenID, RTP_RecvRTPCBFun pFunction, void*pUser);

//关闭本地服务端
RTPLIB_API bool RTP_CloseServer( int nOpenID);

//设置日志打印回调
RTPLIB_API bool RTP_SetLogCallback( int nOpenID, RTP_LogCBFun pFunction, void *pUser);

//获取丢包数
RTPLIB_API int RTP_GetLostPactNum( int nOpenID);

//获取视频速率
RTPLIB_API double RTP_GetVideoRate( int nOpenID);



#ifdef __cplusplus
}
#endif
#endif