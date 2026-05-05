
#ifndef __SDP_H__
#define __SDP_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef SDP_EXPORTS
#define SDP_API __declspec(dllexport)
#else
#define SDP_API __declspec(dllimport)
#endif

#define  MAX_ADDR_LEN   256

//SDP信息
typedef struct TSDPInfo_{
	int  nIPType;                       //IP协议类型
	unsigned __int64 session_id;        //全局唯一值
	char szOriginAddr[MAX_ADDR_LEN];    //原始IP地址
	char szConnectAddr[MAX_ADDR_LEN];   //连接IP地址
    int  nVideoRTPPort;                 //视频RTP端口号
	int  nVideoPayload;                 //视频负荷编号
	char nVideoEncodeName[20];          //视频名称，如”H263”、”H264”等
	int  nSendRecvType;                 //数据收发类型(1.recieveonly,2.recievesend,3,sendonly)
	char *szSPS;                        //SPS值
	double chrange_start;               //录像的开始时间
	double range_end;                   //录像的结束时间
	int  iVideo;                        //视频类型
	void *pReserved;                    //保留

	TSDPInfo_()
	{
        nIPType = 1;
		session_id = 0;
		nVideoRTPPort = 0;
		nVideoPayload = 150;
		nSendRecvType = 1;
		szSPS = NULL;
		pReserved = NULL;
	}
} TSDPInfo;

typedef enum TSDPerror_ {
	SDP_ERR_NO     = 0,     //无错误
	SDP_ERR_DECODE = 1,     //解码错误
	SDP_ERR_ECODE  = 2,     //编码错误
	SDP_ERR_INI    = 3,     //初始化错误
} TSDPerror;


/**
* @name		SDP_Initialize
* @brief	SDK初始化函数
* @param	无
* @return	成功：true  失败：false
* @note     SDK加载后最先调用;函数返回失败（FALSE）后，可通过函数SDP_GetLastError获取错误原因
*/
SDP_API bool SDP_Initialize();

/**
* @name		SDP_Uninitialize
* @brief	SDK反初始化函数
* @param	无
* @return	成功：true  失败：false
* @note     函数返回失败（FALSE）后，可通过函数SDP_GetLastError获取错误原因
*/
SDP_API bool SDP_Uninitialize();

/**
* @name		SDP_GetLastError
* @brief	获取最后错误的错误码
* @param	无
* @return	错误码
* @note
*/
SDP_API int SDP_GetLastError();

/**
* @name		SDP_Encode
* @brief	将SDP结构体编码成字符串
* @param	输入参数：pSDPInfo
* @param	输出参数：szSDPString
* @return	成功：true  失败：false
* @note     输出参数*szSDPString内存由SDK底层申请，业务层需对其内存进行释放
*/
SDP_API bool SDP_Encode(TSDPInfo* pSDPInfo, char **szSDPString);

/**
* @name		SDP_Decode
* @brief	将SDP字符串解码（解析）成结构体
* @param	输入参数：szSDPString
* @param	输出参数：pSDPInfo
* @return	成功：true  失败：false
* @note     输出参数pSDPInfo结构体中szSPS变量空间由底层申请，由业务层释放所申请的空间
*/
SDP_API bool SDP_Decode(const char *szSDPString, TSDPInfo* pSDPInfo);

#ifdef __cplusplus
}
#endif


#endif
