#ifndef _LOG_EXPORT_H_
#define _LOG_EXPORT_H_


#define LOG_EXPORTS

#ifdef LOG_EXPORTS
#define LOG_SDK_API __declspec(dllexport)
#else
#define LOG_SDK_API __declspec(dllimport)
#endif

// for test
//一些常量值
#define		LOG_FILE_NAME_MAX_LEN	256
#define		LOG_DEV_NET_ADDR_MAX_LEN	64
#define		LOG_DIR_NAME_MAX_LEN	256
#define		LOG_FTP_USER_NAME		256
#define		LOG_FTP_USER_PWD		64
#define		LOG_FTP_PORT_LEN		100

typedef struct _tag_TLogParam
{
	int iLogMode;
	int iLogLevel;
	char sLogDir[LOG_DIR_NAME_MAX_LEN];
	//文件的全文件名
	char sFileName[LOG_FILE_NAME_MAX_LEN];

	int iTransType;
	
	char sLocalAddress[LOG_DEV_NET_ADDR_MAX_LEN];
	int iLocalPort;

	char sSvrAddress[LOG_DEV_NET_ADDR_MAX_LEN];
	int	 iSvrPort;

	char sFtpDir[LOG_DIR_NAME_MAX_LEN];
	char sFtpAddress[LOG_DEV_NET_ADDR_MAX_LEN];
	int iFtpPort;

	//日志保存天数
	int iLogFileLiveDay;

	//最大单个日志文件的大小， 默认大小 50 ,单位: M
	int	iLogFileSize;	
	int iReserved;
}TLogParam,*PTLogParam;




#ifdef __cplusplus
extern "C"{
#endif 

typedef void (* LOG_UploadCBFun)( int nOpenID, int nStatus, char * szFileName, void *pUser);




//以下函数，调用成功:返回 true ,失败:返回 false 

LOG_SDK_API		bool Log_Initialize();

LOG_SDK_API		bool Log_Uninitialize();

LOG_SDK_API		int	 Log_Open(char* pszFileName);

LOG_SDK_API		bool Log_Close(int iOpenID);

LOG_SDK_API		bool Log_Print(int iOpenID,int iLogLevel,char* szMessage);



LOG_SDK_API		int	 Log_UploadFile(int iOpenID,char* pszFileName);


LOG_SDK_API		int  Log_SetUploadCallBack(int nOpenID, LOG_UploadCBFun pFunction, void *pUser);


LOG_SDK_API		int	 Log_GetFileList(int iOpenID, char * pszStartTime, char * pszEndTime, char * pszFileList);


LOG_SDK_API		int  Log_GetParam(int iOpenID,PTLogParam pstruLogParam);

LOG_SDK_API		int  Log_SetParam(int iOpenID,PTLogParam pstruLogParam);


#ifdef __cplusplus
}
#endif 
#endif
