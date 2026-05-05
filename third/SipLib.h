#ifndef _SIP_LIB_H_
#define _SIP_LIB_H_

#ifdef SIP_Dll_Export
#define Export_Func extern "C" __declspec(dllexport)
#endif

//如果是导入

#ifdef SIP_DLL_Import
#define Export_Func extern "C" __declspec(dllimport)
//#ifdef _DEBUG
//#pragma comment(lib,"../lib/SipLib_d.lib")
//#else
//#pragma comment(lib,"../lib/SipLib.lib")
//#endif//_DEBUG
//#ifdef _DEBUG
//#pragma comment(lib,"SipLib_d.lib")
//#else
//#pragma comment(lib,"SipLib.lib")
//#endif//_DEBUG

#endif// SIP_DLL_Import

#if !defined(SIP_Dll_Export) && !defined(SIP_DLL_Import)
#define Export_Func 
#endif




#define MAX_FIELD_BYTES 256

#ifndef MAX_BODY_LEN
#define MAX_BODY_LEN 65535
#endif

typedef enum _tagSIP_METHOD
{
    SIP_METHOD_REGISTER				=  1,
    SIP_METHOD_INVITE				=  2,
    SIP_METHOD_ACK					=  3,
    SIP_METHOD_BYE					=  4,
    SIP_METHOD_INFO					=  5,
    SIP_METHOD_MESSAGE				=  6,
    SIP_METHOD_SUBSCRIBE			=  7,
    SIP_METHOD_NOTIFY				=  8,
    SIP_METHOD_UNUSED               = -1
}SIP_METHOD;

typedef enum _tagSipRetCode
{
    SIP_SUCCESS                     = 0,
    SIP_FAIL                        = -1,
    SIP_PARAMETER_ERROR             = -2,
    SIP_BUSINESS_NOT_FOUND          = -3,
    SIP_BODY_ERROR                  = -4,
    SIP_REQUEST_FAIL                = -5,
    SIP_CAMERA_HANDLE_NOT_FOUND     = -6,
    SIP_REQUEST_ID_NO_FOUND         = -7,
    SIP_INITIALIZE_FAIL             = -8,
    SIP_INNER_ERROR                 = -100
}SipRetCode;
typedef struct _tagTSIPGeneralHeader
{
    char	szFrom[MAX_FIELD_BYTES];  				//地址编码@域名或IP地址:端口号
    char	szTo[MAX_FIELD_BYTES];	 				//地址编码@域名或IP地址:端口号
    char	szContact[MAX_FIELD_BYTES];	 			//地址编码@域名或IP地址:端口号，或为空，<可选>
    char	szContentType[MAX_FIELD_BYTES];			//application/sdp, application/xml，或其他，或为空，<可选>
    char	szCallID[MAX_FIELD_BYTES];			    //handle
	char	szSipMessageCallID[MAX_FIELD_BYTES];	//sip报文中的callID	
}TSIPGeneralHeader,*TSIPGeneralHeaderPtr;

typedef struct _tagAuthorizationExt
{
    //char	szAuthorization[MAX_FIELD_BYTES];
    char	szUsername[MAX_FIELD_BYTES];
    char	szRealm[MAX_FIELD_BYTES];
    char	szNonce[MAX_FIELD_BYTES];
    char	szURI[MAX_FIELD_BYTES];
    char	szResponse[MAX_FIELD_BYTES];
    char	szAlgorithm[MAX_FIELD_BYTES];
}TSIPAuthorization,*TSIPAuthorizationPtr;

typedef struct _tagTSIPRegisterRequestExt
{
    TSIPAuthorization*	pAuthorization;
    int		nExpires;		
}TSIPRegisterRequestExt,*TSIPRegisterExtPtr;

typedef struct _tagTSIPInviteExt
{
    char	szSubject[MAX_FIELD_BYTES];							
}TSIPInviteExt,*TSIPInviteExtPtr;

typedef struct _tagTSIPSubscribeExt
{
    char	szEvent[MAX_FIELD_BYTES];		//Alarm，presence
    int		nExpires;	
}TSIPSubscribeExt,*TSIPSubscribeExtPtr;

typedef struct _tagTSIPNotifyExt
{
    char	szEvent[MAX_FIELD_BYTES];					
    char	szSubscriptionState[MAX_FIELD_BYTES];		//active
    int		nExpires;	
    int 	nRetryAfter;		
}TSIPNotifyExt,*TSIPNotifyExtPtr;

typedef struct _tagTSIPHeader
{
    TSIPGeneralHeaderPtr	pGeneralHeader;	
    void*		            pExtendHeader;				//TSIPRegisterRequestExt, TSIPRegisterResponseExt, TSIPSubscribeExt, 或为空, <可选>
}TSIPHeader,*TSIPHeaderPtr;

typedef struct _tagTSIPMessage
{
    TSIPHeader*	pSIPHeader;	
    char*		pSIPBody;					//<可选>
}TSIPMessage,*TSIPMessagePtr;

typedef void (*SIP_RequestCBFun)(int nOpenID, int nPeerID, int nMethodType, TSIPMessage *pSIPMessage, void *pUser);

typedef void (*SIP_ResponseCBFun)(int nOpenID, int nSessionID, int nStatusCode, int nMethodType,TSIPMessage *pSIPMessage, void *pUser);
typedef void (*SIP_LogCBFun)(int nOpenID, int nLevel, char *szMessage, void *pUser);
typedef void (*SIP_RawMessageCBFun)(int nOpenID, int nPeerID,char *pRawMessage, void *pUser);


Export_Func int SIP_Initialize(void);

Export_Func int SIP_Uninitialize(void);

//如果nLocalPort = 0,底层自动分配端口，由nLocalPort返回。
Export_Func int SIP_Open(char * szIPv4, char * szIPv6, int* nLocalPort);

Export_Func int SIP_Close(int nOpenID);

Export_Func int SIP_SetRequestCallback(int nOpenID, SIP_RequestCBFun pFunction, void *pUser);

Export_Func int SIP_SetResponseCallback(int nOpenID, SIP_ResponseCBFun pFunction, void *pUser);

Export_Func int SIP_SendRequestMessage(int nOpenID, int nSessionID, SIP_METHOD nMethodType, char *szRequestURI, TSIPMessage *pSIPMessage);

Export_Func int	SIP_SendResponseMessage(int nOpenID,int nPeerID, SIP_METHOD nMethodType,int nStatusCode, TSIPMessage *pSIPMessage);

Export_Func int SIP_SetLogCallback( int nOpenID, SIP_LogCBFun pFunction, void *pUser);

Export_Func int SIP_SetRawMessageCallback(int nOpenID,SIP_RawMessageCBFun pFunction,void *pUser);

Export_Func int SIP_EncodePassword(char **dest,const char *userName, 
                                   const char *pwd,const char *method,
                                   const char *nonce, const char *requestURI,
                                   const char *realm, const char *alg);

Export_Func TSIPMessagePtr SIP_SIPMessage_Malloc(SIP_METHOD method);

Export_Func TSIPMessagePtr SIP_Message_Copy(TSIPMessagePtr ptr,SIP_METHOD method);

Export_Func void SIP_SIPMessage_Free(TSIPMessagePtr *ptr,SIP_METHOD method);

Export_Func char* SIP_String_Malloc(int len);

Export_Func void SIP_String_Free(char** str);


//////////////////////////////////////////////////////////////////////////隔离装置调用
//这个是映射地址，如果有多个，可以多次调用
//如果需要把发向192.168.22.100 的消息转发到192.168.22.200:6000
//调用函数为SIP_AddSendMapAddress("192.168.22.100",-1,"192.168.22.200",-1) 和 SIP_AddMyRouteAddress("192.168.22.200",6000);
Export_Func void SIP_AddSendMapAddress(int nOpenID ,char* srcIp,int srcPort,char* dstIp,int dstPort);

Export_Func void SIP_AddMyRouteAddress(int nOpenID ,char* ip,int port);

//如果确定只向某个IP发送SIP信令。调用该函数。
Export_Func void SIP_SetSingleRoute(int nOpenID ,char* srcIp,int srcPort,char* dstIp,int dstPort);
Export_Func void SIP_RegisterSipEncode(int nOpenID);





#endif