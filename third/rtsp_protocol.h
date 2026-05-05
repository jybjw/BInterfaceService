

#ifndef   _RTSP_PROTOCOL_H 
#define   _RTSP_PROTOCOL_H


#ifdef WIN32
	#ifdef RTSP_PROTOCOL_EXPORTS
		#define RTSP_PROTOCOL_EXPORTS extern "C" __declspec(dllexport)
	#else
		#define RTSP_PROTOCOL_EXPORTS extern "C" __declspec(dllimport)
	#endif
#else
	#define RTSP_PROTOCOL_EXPORTS
#endif


extern "C" {

	/*
* @brief Client端接收Server请求消息的回调函数
* @param1 [in] nOpenID		RTSPC_OpenClient的返回值
* @param2 [in] nIPType      IP类型
* @param3 [in] szSessionID  RTSPC_RecvResponseCBFun的返回值
* @param4 [in] nMethodType  消息类型
* @param5 [in] pRequestData 消息内容指针
* @param6 [in] nDataLen		消息长度
* @param7 [in] pUser		用户数据
* @return 返回值 : 无
*/
	typedef int  (*RTSPC_RecvRequestCBFun )( int nOpenID, int nIPType, char * szSessionID, 
		int nMethodType, void *pRequestData, int nDataLen, void *pUser);

/*
* @brief 接收到Server端针对Client端请求的响应消息
* @param1 [in] nOpenID		RTSPC_OpenClient的返回值
* @param2 [in] nIPType      IP类型
* @param3 [in] szSessionID  RTSPC_RecvResponseCBFun的返回值
* @param4 [in] szSessionID  函数类型
* @param5 [in] nStatusCode  状态码
* @param6 [in] pRequestData 消息内容指针
* @param7 [in] nDataLen		消息长度
* @param8 [in] pUser		用户数据
* @return 返回值 : 无
*/
	typedef int  (*RTSPC_RecvResponseCBFun)( int nOpenID, int nIPType, char * szSessionID,  int nMethodType,
		int nStatusCode, void *pRequestData, int nDataLen, void* pUser);
/*
* @brief 日志打印回调函数
* @param1 [in] nOpenID    RTSPC_OpenClient的返回值
* @param2 [in] nErrorCode 错误码
* @param3 [in] szMessage  日志内容
* @param4 [in] pUser	  用户数据
* @return 返回值: void
*/
	typedef void (*RTSPC_LogCBFun)( int nOpenID, int nErrorCode, char *szMessage, void *pUser);

/*
* @brief SDK初始化函数
* @return 返回值:true  成功
*			     false 失败
*/
	RTSP_PROTOCOL_EXPORTS bool RTSPC_Initialize();
/*
* @brief SDK反初始化函数
* @return 返回值:true  成功
*			     false 失败
*/
	RTSP_PROTOCOL_EXPORTS bool RTSPC_Uninitialize();
/*
* @brief 打开连接客户端
* @param1 [in] szServerAddr 服务器IP地址
* @param2 [in] nServerPort  服务器端口号
* @param3 [in] szLocalAddr  本地IP地址
* @param4 [in] nLocalPort   本地端口号
* @param5 [in] pResponseFun 接受回应回调指针
* @param6 [in] pRequestFun	接受请求回调指针
* @param7 [in] pUser		用户数据
* @return 返回值: >0 ,返回客户端ID
*				  <0 ,创建失败
*/
	RTSP_PROTOCOL_EXPORTS int RTSPC_OpenClient( char *szServerAddr, 
		int nServerPort, 
		char *szLocalAddr, 
		int nLocalPort, 
		RTSPC_RecvResponseCBFun pResponseFun,
		RTSPC_RecvRequestCBFun  pRequestFun, 
		void*pUser
		);
/*
* @brief 发送RTSP客户端请求消息
* @param1 [in] nOpenID		RTSPC_OpenClient的返回值
* @param2 [in] nMethodType  方法类型
* @param3 [in] pRequestData 对应类型的数据指针
* @param4 [in] nRequestLen  请求消息长度
* @return 返回值:true  成功
*			     false 失败
*/
	RTSP_PROTOCOL_EXPORTS bool RTSPC_SendRequest( int nOpenID, int nMethodType, void * pRequestData, int nRequestLen);
/*
* @brief 发送Server端请求响应消息
* @param1 [in] nOpenID		RTSPC_OpenClient的返回值
* @param2 [in] szSessionID  RTSPC_RecvResponseCBFun的返回值
* @param3 [in] nStatusCode  状态码
* @param4 [in] nMethodType  方法类型
* @param5 [in] pResponseData对应类型的数据指针
* @param6 [in] nDataLen		消息长度
* @return 返回值:true  成功
*			     false 失败
*/
	RTSP_PROTOCOL_EXPORTS bool RTSPC_SendResponse( int nOpenID, char * szSessionID, int nStatusCode,
		int nMethodType, void * pResponseData, int nDataLen);
/*
* @brief 关闭与服务端的连接
* @param1 [in] nOpenID	RTSPC_OpenClient的返回值
* @return 返回值:true  成功
*			     false 失败
*/
	RTSP_PROTOCOL_EXPORTS bool RTSPC_CloseClient( int nOpenID);
/*
* @brief 设置端口选择范围
* @param1 [in] nMinPort	最小端口（包含此最小值）
* @param2 [in] nMaxPort	最大端口（包含此最大值）
* @return 返回值:true  成功
*			     false 失败
*/
	RTSP_PROTOCOL_EXPORTS bool RTSPC_SetPortRange( int nMinPort, int nMaxPort);
/*
* @brief 日志打印回调函数
* @param1 [in] nOpenID	 RTSPC_OpenClient的返回值
* @param2 [in] pFunction 日志回调函数
* @param3 [in] pUser	 用户数据
* @return 返回值:true  成功
*			     false 失败
*/
	RTSP_PROTOCOL_EXPORTS bool RTSPC_SetLogCallback( int nOpenID, RTSPC_LogCBFun pFunction, void *pUser);

}

#endif


