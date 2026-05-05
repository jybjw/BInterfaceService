#ifndef SIP_DEFINE_H
#define SIP_DEFINE_H

#include "XDefine.h"
#include "Sdp.h"
#include "SipLib.h"
#include "Xml_C.h"

#ifdef SG_IP_LEN
#undef SG_IP_LEN
#endif // SG_IP_LEN

#ifndef SG_IP_LEN
#define SG_IP_LEN                   100
#endif // !SG_IP_LEN


//#define SG_IP_LEN                   32
//#define SG_IPV6_LEN                 100
#define SG_DEVICE_CODE_LEN          19
/// 设备默认字符串长度 
#define SG_DEFAULT_LEN              64
#define SG_SPS_LEN                  1024
#define ERR_MSG_LEN                 1024
#define MAX_TIME_LEN                64 //discuss chris0702
#define EVENT_LEN                   256

#define SUB_TIME                    3600
#define REGISTER_TIME               3600


#define  FILE_NAME_LEN              256
#define  FILE_URL_LEN               1024



#define START_RTP_PORT             10000
#define END_RTP_PORT               50000


#define uri_ipv4  "%s@%s:%d"
#define uri_ipv6  "%s@[%s]:%d"

const unsigned long  PTS_TO_PTSDEVICE_BEGIN =  0x10000000;
const unsigned long  PTS_TO_PTSDEVICE_END   =  0x1FFFFFFF;



#define ID_CMD_REGISTER						0x20000000
#define ID_CMD_NOTIFY						0x20000001
#define ID_CMD_RESOURCE						0x20000002
#define ID_CMD_HISTORY_ALARM				0x20000003
#define ID_CMD_HISTORY_VIDEO				0x20000004
#define ID_CMD_REAL_VIDEO					0x20000005
#define ID_CMD_PTZ							0x20000006
#define ID_CMD_SUB_ALARM					0x20000007
#define ID_CMD_SUB_DEV						0x20000008
#define ID_CMD_ERRCODE						0x20000009
#define ID_CMD_REAL_VIDEO_BYE				0x20000010
#define ID_CMD_SET_DEVTIME				    0x20000011
#define ID_CMD_OPER_DEV					    0x20000012
#define ID_CMD_GET_NET_CFG				    0x20000013
#define ID_CMD_SET_NET_CFG				    0x20000014
#define ID_CMD_NOTIFY_ALARM					0x20000015



#define RET_REGISTER_OK                     0 //注册成功
#define RET_REGISTER_ACCOUNT_FAIL           1 //账户错误
#define RET_REGISTER_DATA_FAIL              2 //数据层处理错误
#define RET_REGISTER_EXPIRES                3 //注册过期
#define RET_UNREGISTER_OK					4 //注销成功

#define RET_NOTIFY_OK						0 //成功
#define RET_NOTIFY_PARSE_FAIL				1 //失败


#define RET_RESOURCE_OK						0 //成功
#define RET_RESOURCE_PARSE_FAIL				1 //失败
#define RET_RESOURCE_AUTHORITY_FAIL			2 //权限
#define RET_RESOURCE_OFFLINE			    3 //设备不在线
#define RET_RESOURCE_UNKNOW_FAIL			4 //未知错误

#define RET_GETHISTORY_OK                   0//成功
#define RET_GETHISTORY_PARSE_FAIL			1//失败
#define RET_GETHISTORY_XML_ERROR            2//xml错误
#define RET_GETHISTORY_AUTHORITY_FAIL	    3//权限
#define RET_GETHISTORY_DEV_NOT_FOUND        4//设备未找到
#define RET_GETHISTORY_UNKNOW_FAIL			5 //未知错误


#define RET_GETPTZ_OK						0//成功
#define RET_GETPTZ_FAIL						1//失败
#define RET_GETPTZ_XML_ERROR				2//xml错误
#define RET_GETPTZ_AUTHORITY_FAIL			3//权限
#define RET_GETPTZ_DEV_NOT_FOUND			4//设备未找到
#define RET_GETPTZ_DEV_USING				5//设备被占用
#define RET_GETPTZ_SESSION_FAIL				6//xml错误
#define RET_GETPTZ_UNKNOW_FAIL			    7//未知错误

#define RET_SUBDEV_OK						0//成功
#define RET_SUBDEV_FAIL						1//失败
#define RET_SUBDEV_XML_ERROR				2//xml错误
#define RET_SUBDEV_AUTHORITY_FAIL			3//权限
#define RET_SUBDEV_DEV_NOT_FOUND			4//设备未找到
#define RET_SUBDEV_TIME_OUT					5//设备未找到

#define RET_SUBALARM_OK						0//成功
#define RET_SUBALARM_FAIL						1//失败
#define RET_SUBALARM_XML_ERROR				2//xml错误
#define RET_SUBALARM_AUTHORITY_FAIL			3//权限
#define RET_SUBALARM_DEV_NOT_FOUND			4//设备未找到
#define RET_SUBALARM_UNKNOW_FAIL			5//未知错误
#define RET_SUBALARM_TIME_OUT			    6//未知错误


#define RET_START_REALVIDEO_OK				0//成功
#define RET_START_REALVIDEO_FAIL			1//失败
#define RET_START_REALVIDEO_XML_ERROR		2//xml错误
#define RET_START_REALVIDEO_AUTHORITY_FAIL	3//权限
#define RET_START_REALVIDEO_DEV_NOT_FOUND	4//设备未找到
#define RET_START_REALVIDEO_MEDIA_FAIL		5//协商失败
#define RET_START_REALVIDEO_ACK_FAIL		6//未知错误
#define RET_START_REALVIDEO_UNKNOW_FAIL		7//未知错误


#define RET_START_REALVIDEO_BYE_OK				0//成功
#define RET_START_REALVIDEO_BYE_FAIL			1//失败
#define RET_START_REALVIDEO_BYE_XML_ERROR		2//xml错误
#define RET_START_REALVIDEO_BYE_AUTHORITY_FAIL	3//权限
#define RET_START_REALVIDEO_BYE_DEV_NOT_FOUND	4//设备未找到
#define RET_START_REALVIDEO_BYE_MEDIA_FAIL		5//协商失败
#define RET_START_REALVIDEO_BYE_ACK_FAIL		6//ack失败
#define RET_START_REALVIDEO_BYE_TIMEOUT			7//协商失败
#define RET_START_REALVIDEO_BYE_UNKNOW_FAIL		8//未知错误



#define RET_SET_DEVTIME_OK						0//成功
#define RET_SET_DEVTIME_AUTHORITY_FAIL			1//权限
#define RET_SET_DEVTIME_DEV_NOT_FOUND			2//设备未找到
#define RET_SET_DEVTIME_INNER_ERROR			    3//内部错误
#define RET_SET_DEVTIME_HEAVY_LOAD			    4//负载严重
#define RET_SET_DEVTIME_PARSE_FAIL				5//成功
#define RET_SET_DEVTIME_UNKNOW_FAIL			    6//未知错误



#define RET_SET_OPER_DEV_OK						0//成功
#define RET_SET_OPER_DEV_AUTHORITY_FAIL			1//权限
#define RET_SET_OPER_DEV_DEV_NOT_FOUND			2//设备未找到
#define RET_SET_OPER_DEV_INNER_ERROR			3//内部错误
#define RET_SET_OPER_DEV_HEAVY_LOAD			    4//负载严重
#define RET_SET_OPER_DEV_PARSE_FAIL				5//成功
#define RET_SET_OPER_DEV_UNKNOW_FAIL			6//未知错误


#define RET_GET_NETCFG_OK						0//成功
#define RET_GET_NETCFG_AUTHORITY_FAIL			1//权限
#define RET_GET_NETCFG_DEV_NOT_FOUND			2//设备未找到
#define RET_GET_NETCFG_INNER_ERROR				3//内部错误
#define RET_GET_NETCFG_HEAVY_LOAD			    4//负载严重
#define RET_GET_NETCFG_PARSE_FAIL				5//成功
#define RET_GET_NETCFG_UNKNOW_FAIL				6//未知错误


#define RET_SET_NETCFG_OK						0//成功
#define RET_SET_NETCFG_AUTHORITY_FAIL			1//权限
#define RET_SET_NETCFG_DEV_NOT_FOUND			2//设备未找到
#define RET_SET_NETCFG_INNER_ERROR				3//内部错误
#define RET_SET_NETCFG_HEAVY_LOAD			    4//负载严重
#define RET_SET_NETCFG_PARSE_FAIL				5//成功
#define RET_SET_NETCFG_UNKNOW_FAIL				6//未知错误



#define FLOW_REGISTER                       100
#define FLOW_NOTIFY                         101
#define FLOW_RESOURCE                       102
#define FLOW_HISTROY_ALARM                  103
#define FLOW_HISTROY_VIDEO                  104
#define FLOW_START_REAL_VIDEO               105
#define FLOW_END_REAL_VIDEO                 106
#define FLOW_PTZ                            107
#define FLOW_SUB_DEV                        108
#define FLOW_SUB_ALARM                      109
#define FLOW_GET_NET_CFG                    110
#define FLOW_SET_NET_CFG                    111
#define FLOW_SET_DEV_TIME                   112
#define FLOW_REBOOT_DEV                     113

//char uri_ipv4[] = "%s@%s:%d";
//char uri_ipv6[] = "%s@[%s]:%d";

typedef struct  _SipProcesserParam{
	int     nIPType; // 1:IPv4 2:IPv6
//	int	    nEncrypt;//0: 不使用隔离装置 1:使用隔离装置
	int     nUasExpires;  // 平台过期值
	int     nUasPort;           //UasPort
	char    szUsername[SG_DEFAULT_LEN];  //平台登录名
	char    szPassword[SG_DEFAULT_LEN];  //平台登录密码
	char    szUasID[SG_DEVICE_CODE_LEN];	    //UasID
	char    szUasIP[MAX_FIELD_BYTES]; 	         //UasIP
}SipProcesserParam,*pSipProcesserParam;



typedef struct _stGetResource
{
	char    szID[SG_DEVICE_CODE_LEN]; //设备ID
	char    szUacID[SG_DEVICE_CODE_LEN];//
	int     nStartIndex;
	int     nEndIndex;
}stGetResource,*pstGetResource;

typedef struct _stGetHistoryVideo
{
	char    szID[SG_DEVICE_CODE_LEN]; //设备ID
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szBeginTime[MAX_TIME_LEN];
	char    szEndTime[MAX_TIME_LEN];
	int     nType;//录像类型
	int     nStartIndex;
	int     nEndIndex;
}stGetHistoryVideo,*pstGetHistoryVideo;

typedef struct _stGetRealVideoStart
{
	//HWND    hWnd;
	char    szID[SG_DEVICE_CODE_LEN];
	char    szUacID[SG_DEVICE_CODE_LEN];
	int     nUasPort;
	int     nDecodertag;
}stGetRealVideoStart,*pstGetRealVideoStart;


typedef struct _stGetRealVideoEnd
{
	//HWND    hWnd;
	char    szID[SG_DEVICE_CODE_LEN];
	char    szUacID[SG_DEVICE_CODE_LEN];
}stGetRealVideoEnd,*pstGetRealVideoEnd;

typedef struct _stGetPTZ
{
	char    szID[SG_DEVICE_CODE_LEN];
	char    szUacID[SG_DEVICE_CODE_LEN];
	int     nCmd;
	int     nCmdParam1;
	int     nCmdParam2;
	int     nCmdParam3;	
}stGetPTZ,*pstGetPTZ;

typedef struct _stGetSubAlarmItem
{
	int     nType;//告警类型
	char    szDevID[SG_DEVICE_CODE_LEN];
	
}stGetSubAlarmItem,*pstGetSubAlarmItem;

typedef struct _stGetSubAlarm
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	//int     Event;
	int     Expires;//过期值

	stGetSubAlarmItem* pGetSubAlarmItem;
	int		iCnt;
}stGetSubAlarm,*pstGetSubAlarm;

typedef struct _stGetSubDevItem
{
	char    szDevID[SG_DEVICE_CODE_LEN];
}stGetSubDevItem,*pstGetSubDevItem;


typedef struct _stGetSubDev
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	//int     Event;
	int     Expires;//过期值
	
	stGetSubDevItem *pGetSubDevItem;
	int		iCnt;
}stGetSubDev,*pstGetSubDev;

typedef struct _stNotifyAlarmItem
{
	char    szCode[SG_DEVICE_CODE_LEN];

	char	szName[FILE_NAME_LEN];

	int		iType;

	char	szTime[MAX_TIME_LEN];


}stNotifyAlarmItem, *pstNotifyAlarmItem;
typedef struct _stNotifyAlarm
{
	char    szUacID[SG_DEVICE_CODE_LEN];

	int		iSubNum;

	stNotifyAlarmItem *pItemList;
}stNotifyAlarm, *pstNotifyAlarm;



// 注册
struct stRegister
{
	int     nIPType;//1:IPv4;2:IPv6
	int     nResult;
	int     nUacPort;
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szUacIP[MAX_FIELD_BYTES]; 
	stRegister()
	{
		nIPType = 0;
		nResult = 0;
		nUacPort = 0;
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szUacIP,0,MAX_FIELD_BYTES);
	}

};
typedef stRegister* pstRegister;


struct stNotify
{
	char    szID[SG_DEVICE_CODE_LEN];
	char    szName[MAX_FIELD_BYTES];  
	int		nStatus;                          //设备状态,true:可用,false:不可用 
	int     nDecoderTag;         
	double  fLongitude;                       //经度值
	double  fLatitude;                        //纬度值
	int     nSubNum;
	stNotify()
	{
		memset(szID,0,SG_DEVICE_CODE_LEN);
		memset(szName,0,MAX_FIELD_BYTES);
		nStatus = 0;                          //设备状态,true:可用,false:不可用 
		nDecoderTag = 0;         
		fLongitude = 0;                       //经度值
		fLatitude = 0;                        //纬度值
		nSubNum = 0;
	}
};
typedef stNotify* pstNotify;

//notify
struct stVecNotify
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szDevID[SG_DEVICE_CODE_LEN];//XML中的设备地址
	int     nSubNum;
	int     nRet;
	int     nSub;//0:非订阅 1:订阅
	
	stNotify *pNotify;		
	stVecNotify()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		nSubNum = 0;
		nRet = 0;
		nSub = 0;
		pNotify = NULL;
	}
};
typedef stVecNotify* pstVecNotify;

struct stResource
{
	char    szID[SG_DEVICE_CODE_LEN]; //设备ID
	char    szName[MAX_FIELD_BYTES];  //设备名称
	int    nStatus;                          //设备状态,true:可用,false:不可用 
	int     nDecoderTag;         
	double  fLongitude;                       //经度值
	double  fLatitude;                        //纬度值
	int     nSubNum;
// 	string  strDevID;
// 	string  strUacName;
// 	string  strChnName;
// 	string  strdvrName;
// 	string  strdvrid;
// 	string  strUserName;
// 	string  strUacPswd;
	stResource()
	{
		memset(szID,0,SG_DEVICE_CODE_LEN);
		memset(szName,0,MAX_FIELD_BYTES);
		nStatus = 0;
		nDecoderTag = 0;
		fLongitude = 0;
		fLatitude = 0;
		nSubNum = 0;
	}
};
typedef stResource* pstResource;


struct stVecResource
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szDevID[SG_DEVICE_CODE_LEN];
	int     nRealNum;
	int     nSubNum;
	int     nStartIndex;
	int     nEndIndex;
	int     nRet;
	int     nState;
// 	string  strUacID;
// 	string  strUacName;
// 	string  strChnName;
// 	string  strdvrName;
// 	string  strdvrid;
// 	string  strUserName;
// 	string  strUacPswd;
// 	string  strDevID;
	
	stResource *pResource;	
	stVecResource()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		nRealNum = 0;
		nSubNum = 0;
		nStartIndex = 0;
		nEndIndex = 0;
		nRet = 0;

	}
};
typedef stVecResource* pstVecResource;


typedef struct _stHistoryAlarm
{
	char    szID[SG_DEVICE_CODE_LEN];
	char    szBeginTime[MAX_TIME_LEN];
	int     nStatus;
	int     nType;
}stHistoryAlarm,*pstHistoryAlarm;

typedef struct _stVecHistoryAlarm
{
	int     nRealNum;
	int     nSubNum;
	int     nStartIndex;
	int     nEndIndex;
	std::vector<stHistoryAlarm> vecHistoryAlarm;
}stVecHistoryAlarm,*pstVecHistoryAlarm;


struct stHistoryVideo
{
	char    szFileName[FILE_NAME_LEN];
	char    szFileUrl[FILE_URL_LEN];
	char    szBeginTime[MAX_TIME_LEN];
	char    szEndTime[MAX_TIME_LEN];	
	int     nSize;//文件大小
	int     nDecodeTag;
	int     nType;
	stHistoryVideo()
	{
		memset(szFileName,0,FILE_NAME_LEN);
		memset(szFileUrl,0,FILE_URL_LEN);
		memset(szBeginTime,0,MAX_TIME_LEN);
		memset(szEndTime,0,MAX_TIME_LEN);
		nSize = 0;
		nDecodeTag = 0;
		nType = 0;
	}
};
typedef stHistoryVideo* pstHistoryVideo;

//history video
struct stVecHistoryVideo
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	int     nRealNum;
	int     nSubNum;
	int     nStartIndex;
	int     nEndIndex;
	int     nRet;

	int		nCnt;
	stHistoryVideo* pHistoryVideo;

	stVecHistoryVideo()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		nRealNum = 0;
		nSubNum = 0;
		nStartIndex = 0;
		nEndIndex = 0;
		nRet = 0;
		nCnt = 0;
		pHistoryVideo = NULL;
	}
};
typedef stVecHistoryVideo* pstVecHistoryVideo;

//start real video
struct stRealVideo
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szID[SG_DEVICE_CODE_LEN];
	char    szSendIP[MAX_FIELD_BYTES];
	char    szRecvIP[MAX_FIELD_BYTES];
	int     nSendPort;
	int     nRecvPort;
	char    szSps[SG_SPS_LEN];
	int     nDecodeTag;
	int     nRet;
	stRealVideo()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szID,0,SG_DEVICE_CODE_LEN);
		memset(szSendIP,0,MAX_FIELD_BYTES);
		memset(szRecvIP,0,MAX_FIELD_BYTES);
		memset(szSps,0,SG_SPS_LEN);
		nSendPort = 0;
		nRecvPort = 0;
		nDecodeTag = 0;
		nRet = 0;
	}
};
typedef stRealVideo* pstRealVideo;

// stop real video
struct stRealVideoBye
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szID[SG_DEVICE_CODE_LEN];
	int     nRet;
	stRealVideoBye()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szID,0,SG_DEVICE_CODE_LEN);
		nRet = 0;
	}
};
typedef stRealVideoBye* pstRealVideoBye;

//ptz
struct stPTZ
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szID[SG_DEVICE_CODE_LEN];
	int     nRet;
	stPTZ()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szID,0,SG_DEVICE_CODE_LEN);
		nRet = 0;

	}
};
typedef stPTZ* pstPTZ;

//devTime
struct stDevTime
{
	char    szDevID[SG_DEVICE_CODE_LEN];
	char    szDevTime[SG_DEFAULT_LEN];
	stDevTime()
	{
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		memset(szDevTime,0,SG_DEFAULT_LEN);
	}
};

struct stSetDevTime
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	std::vector<stDevTime> vecDevTime;
	stSetDevTime()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);	
		vecDevTime.clear();
	}
};
typedef stSetDevTime* pstSetDevTime;


//devTimeAck
struct stDevTimeAck
{
	char    szDevID[SG_DEVICE_CODE_LEN];
	int     nRet;
	stDevTimeAck()
	{
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		nRet = 0;
	}
};

struct stSetDevTimeAck
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	int     nRet;
	std::vector<stDevTimeAck> vecDevTimeAck;
	stSetDevTimeAck()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		nRet = 0;
		vecDevTimeAck.clear();
	}
};
typedef stSetDevTimeAck* pstSetDevTimeAck;


//Operate dev
struct stOperateDev
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szDevID[SG_DEVICE_CODE_LEN];
	int     nType;//0 重启 1关闭
	stOperateDev()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);	
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		nType = 0;
	}
};
typedef stOperateDev* pstOperateDev;

//Operate dev
struct stOperateDevAck
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szDevID[SG_DEVICE_CODE_LEN];
	int     nStatus;
	int     nRet;
	stOperateDevAck()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);	
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		nStatus = 0;
		nRet = 0;
	}
};
typedef stOperateDevAck* pstOperateDevAck;

//GetNetCfg
struct stGetNetCfg
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szDevID[SG_DEVICE_CODE_LEN];
	stGetNetCfg()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);	
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
	}
};
typedef stGetNetCfg* pstGetNetCfg;

//GetNetCfg
struct stGetNetCfgAck
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szDevID[SG_DEVICE_CODE_LEN];
	char    szDevIP[SG_IP_LEN];
	char    szNetMask[SG_DEFAULT_LEN];
	char    szGate[SG_DEFAULT_LEN];
	int     nStatus;
	int     nRet;
	stGetNetCfgAck()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);	
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		memset(szDevIP,0,SG_IP_LEN);	
		memset(szNetMask,0,SG_DEFAULT_LEN);
		memset(szGate,0,SG_DEFAULT_LEN);
		nStatus = 0;
		nRet = 0;
	}
};
typedef stGetNetCfgAck* pstGetNetCfgAck;


//SetNetCfg
struct stSetNetCfg
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szDevID[SG_DEVICE_CODE_LEN];
	char    szDevIP[SG_IP_LEN];
	char    szNetMask[SG_DEFAULT_LEN];
	char    szGate[SG_DEFAULT_LEN];
	stSetNetCfg()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);	
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		memset(szDevIP,0,SG_IP_LEN);	
		memset(szNetMask,0,SG_DEFAULT_LEN);
		memset(szGate,0,SG_DEFAULT_LEN);
	}
};
typedef stSetNetCfg* pstSetNetCfg;

//SetNetCfg
struct stSetNetCfgAck
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szDevID[SG_DEVICE_CODE_LEN];
	int     nStatus;
	int     nRet;
	stSetNetCfgAck()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);	
		memset(szDevID,0,SG_DEVICE_CODE_LEN);
		nStatus = 0;
		nRet = 0;
	}
};
typedef stSetNetCfgAck* pstSetNetCfgAck;



#if 0
typedef struct _stSubAlarmItem
{
	char    szID[SG_DEVICE_CODE_LEN];
	char    szName[SG_DEVICE_CODE_LEN];
	int     nType;
	int     nStartTime;
}stSubAlarmItem,*pstSubAlarmItem;


typedef struct _stRecvSubAlarm
{
	//	int     Event;
	int     State;
	std::vector<_stSubAlarmItem> SubAlarm;
}stRecvSubAlarm,*pstRecvSubAlarm;


typedef struct _stSubDevItem
{
	char    szID[SG_DEVICE_CODE_LEN];
	char    szName[SG_DEVICE_CODE_LEN];
	int     nStatus;
}stSubDevItem,*pstSubDevItem;


typedef struct _stRecvSubDev
{
	//	int     Event;
	int     State;
	std::vector<stSubDevItem> SubDev;
}stRecvSubDev,*pstRecvSubDev;
#endif


struct stRecvSubAlarm
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szEvent[EVENT_LEN];
	int     nExpires;//过期值
	int     nRet;
	stRecvSubAlarm()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szEvent,0,EVENT_LEN);
		nRet = 0;
		nExpires = 0;
	}
};
typedef stRecvSubAlarm* pstRecvSubAlarm;


struct stRecvSubDev
{
	char    szUacID[SG_DEVICE_CODE_LEN];
	char    szEvent[EVENT_LEN];
	int     nExpires;
	int     nRet;
	stRecvSubDev()
	{
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szEvent,0,EVENT_LEN);
		nRet = 0;
		nExpires = 0;
	}
};
typedef stRecvSubDev* pstRecvSubDev;



struct stErrCode 
{
	char    szID[SG_DEVICE_CODE_LEN];
	char    szUacID[SG_DEVICE_CODE_LEN];
	int     nErrCode;
	int     nType; //流程类型
	char    szErrMsg[ERR_MSG_LEN];
	stErrCode()
	{
		memset(szID,0,SG_DEVICE_CODE_LEN);
		memset(szUacID,0,SG_DEVICE_CODE_LEN);
		memset(szErrMsg,0,ERR_MSG_LEN);
		nType = 0;
		nErrCode = 0;
	}
};
typedef stErrCode* pstErrCode;




//
//// 注册
//typedef struct _stRegister
//{
//	int     nIPType;//1:IPv4;2:IPv6
//	int     nResult;
//	int     nUacPort;
//	char    szUacID[SG_DEVICE_CODE_LEN];
//	char    szUacIP[SG_IP_LEN]; 
//	stRegister()
//	{
//		nIPType = 0;
//		nResult = 0;
//		nUacPort = 0;
//		memset(szUacID,0,SG_DEVICE_CODE_LEN);
//		memset(szUacIP,0,SG_IP_LEN);
//	}
//
//}stRegister,*pstRegister;
//
//
//
//typedef struct _stNotify
//{
//	char    szID[SG_DEVICE_CODE_LEN];
//	char    szName[SG_DEFAULT_LEN];  
//	int		nStatus;                          //设备状态,true:可用,false:不可用 
//	int     nDecoderTag;         
//	double  fLongitude;                       //经度值
//	double  fLatitude;                        //纬度值
//	int     nSubNum;
//	stNotify()
//	{
//		memset(szID,0,SG_DEVICE_CODE_LEN);
//		memset(szName,0,SG_DEFAULT_LEN);
//		nStatus = 0;                          //设备状态,true:可用,false:不可用 
//		nDecoderTag = 0;         
//		fLongitude = 0;                       //经度值
//		fLatitude = 0;                        //纬度值
//		nSubNum = 0;
//	}
//}stNotify,*pstNotify;
//
////notify
//typedef struct _stVecNotify
//{
//	char    szUacID[SG_DEVICE_CODE_LEN];
//	char    szDevID[SG_DEVICE_CODE_LEN];//XML中的设备地址
//	int     nSubNum;
//	int     nRet;
//	int     nSub;//0:非订阅 1:订阅
//	std::vector<_stNotify>  vecNotify;		
//	stVecNotify()
//	{
//		memset(szUacID,0,SG_DEVICE_CODE_LEN);
//		memset(szDevID,0,SG_DEVICE_CODE_LEN);
//		nSubNum = 0;
//		nRet = 0;
//		nSub = 0;
//	}
//}stVecNotify,*pstVecNotify;
//
//
//typedef struct _stResource
//{
//	char    szID[SG_DEVICE_CODE_LEN]; //设备ID
//	char    szName[SG_DEFAULT_LEN];  //设备名称
//	int    nStatus;                          //设备状态,true:可用,false:不可用 
//	int     nDecoderTag;         
//	double  fLongitude;                       //经度值
//	double  fLatitude;                        //纬度值
//	int     nSubNum;
//	stResource()
//	{
//		memset(szID,0,SG_DEVICE_CODE_LEN);
//		memset(szName,0,SG_DEFAULT_LEN);
//		nStatus = 0;
//		nDecoderTag = 0;
//		fLongitude = 0;
//		fLatitude = 0;
//		nSubNum = 0;
//	}
//}stResource,*pstResource;
//
////resource
//typedef struct _stVecResource
//{
//	char    szUacID[SG_DEVICE_CODE_LEN];
//	char    szDevID[SG_DEVICE_CODE_LEN];
//	int     nRealNum;
//	int     nSubNum;
//	int     nStartIndex;
//	int     nEndIndex;
//	int     nRet;
//	std::vector<stResource> vecResource;	
//	stVecResource()
//	{
//		memset(szUacID,0,SG_DEVICE_CODE_LEN);
//		memset(szDevID,0,SG_DEVICE_CODE_LEN);
//		nRealNum = 0;
//		nSubNum = 0;
//		nStartIndex = 0;
//		nEndIndex = 0;
//		nRet = 0;
//
//	}
//}stVecResource,*pstVecResource;
//
//
//typedef struct _stHistoryAlarm
//{
//	char    szID[SG_DEVICE_CODE_LEN];
//	char    szBeginTime[MAX_TIME_LEN];
//	int     nStatus;
//	int     nType;
//}stHistoryAlarm,*pstHistoryAlarm;
//
//typedef struct _stVecHistoryAlarm
//{
//	int     nRealNum;
//	int     nSubNum;
//	int     nStartIndex;
//	int     nEndIndex;
//	std::vector<stHistoryAlarm> vecHistoryAlarm;
//}stVecHistoryAlarm,*pstVecHistoryAlarm;
//
//
//typedef struct _stHistoryVideo
//{
//	char    szFileName[FILE_NAME_LEN];
//	char    szFileUrl[FILE_URL_LEN];
//	char    szBeginTime[MAX_TIME_LEN];
//	char    szEndTime[MAX_TIME_LEN];	
//	int     nSize;
//	int     nDecodeTag;
//	int     nType;
//	stHistoryVideo()
//	{
//		memset(szFileName,0,FILE_NAME_LEN);
//		memset(szFileUrl,0,FILE_URL_LEN);
//		memset(szBeginTime,0,MAX_TIME_LEN);
//		memset(szEndTime,0,MAX_TIME_LEN);
//		nSize = 0;
//		nDecodeTag = 0;
//		nType = 0;
//	}
//}stHistoryVideo,*pstHistoryVideo;
//
////history video
//typedef struct _stVecHistoryVideo
//{
//	char    szUacID[SG_DEVICE_CODE_LEN];
//	int     nRealNum;
//	int     nSubNum;
//	int     nStartIndex;
//	int     nEndIndex;
//	int     nRet;
//	std::vector<stHistoryVideo> vecHistoryVideo;
//	stVecHistoryVideo()
//	{
//		memset(szUacID,0,SG_DEVICE_CODE_LEN);
//		nRealNum = 0;
//		nSubNum = 0;
//		nStartIndex = 0;
//		nEndIndex = 0;
//		nRet = 0;
//	}
//}stVecHistoryVideo,*pstVecHistoryVideo;
//
////start real video
//typedef struct _stRealVideo
//{
//	char    szUacID[SG_DEVICE_CODE_LEN];
//	char    szID[SG_DEVICE_CODE_LEN];
//	char    szSendIP[SG_IP_LEN];
//	char    szRecvIP[SG_IP_LEN];
//	int     nSendPort;
//	int     nRecvPort;
//	char    szSps[SG_SPS_LEN];
//	int     nDecodeTag;
//	int     nRet;
//	stRealVideo()
//	{
//		memset(szUacID,0,SG_DEVICE_CODE_LEN);
//		memset(szID,0,SG_DEVICE_CODE_LEN);
//		memset(szSendIP,0,SG_IP_LEN);
//		memset(szRecvIP,0,SG_IP_LEN);
//		memset(szSps,0,SG_SPS_LEN);
//		nSendPort = 0;
//		nRecvPort = 0;
//		nDecodeTag = 0;
//		nRet = 0;
//	}
//}stRealVideo,*pstRealVideo;
//
//// stop real video
//typedef struct _stRealVideoBye
//{
//	char    szUacID[SG_DEVICE_CODE_LEN];
//	char    szID[SG_DEVICE_CODE_LEN];
//	int     nRet;
//	stRealVideoBye()
//	{
//		memset(szUacID,0,SG_DEVICE_CODE_LEN);
//		memset(szID,0,SG_DEVICE_CODE_LEN);
//		nRet = 0;
//	}
//}stRealVideoBye,*pstRealVideoBye;
//
//
////ptz
//typedef struct _stPTZ
//{
//	char    szUacID[SG_DEVICE_CODE_LEN];
//	char    szID[SG_DEVICE_CODE_LEN];
//	int     nRet;
//	stPTZ()
//	{
//		memset(szUacID,0,SG_DEVICE_CODE_LEN);
//		memset(szID,0,SG_DEVICE_CODE_LEN);
//		nRet = 0;
//
//	}
//}stPTZ,*pstPTZ;
//
//#if 0
//typedef struct _stSubAlarmItem
//{
//	char    szID[SG_DEVICE_CODE_LEN];
//	char    szName[SG_DEVICE_CODE_LEN];
//	int     nType;
//	int     nStartTime;
//}stSubAlarmItem,*pstSubAlarmItem;
//
//
//typedef struct _stRecvSubAlarm
//{
//	//	int     Event;
//	int     State;
//	std::vector<_stSubAlarmItem> SubAlarm;
//}stRecvSubAlarm,*pstRecvSubAlarm;
//
//
//typedef struct _stSubDevItem
//{
//	char    szID[SG_DEVICE_CODE_LEN];
//	char    szName[SG_DEVICE_CODE_LEN];
//	int     nStatus;
//}stSubDevItem,*pstSubDevItem;
//
//
//typedef struct _stRecvSubDev
//{
//	//	int     Event;
//	int     State;
//	std::vector<stSubDevItem> SubDev;
//}stRecvSubDev,*pstRecvSubDev;
//#endif
//
//
//typedef struct _stRecvSubAlarm
//{
//	char    szUacID[SG_DEVICE_CODE_LEN];
//	char    szEvent[EVENT_LEN];
//	int     nExpires;
//	int     nRet;
//	stRecvSubAlarm()
//	{
//		memset(szUacID,0,SG_DEVICE_CODE_LEN);
//		memset(szEvent,0,EVENT_LEN);
//		nRet = 0;
//		nExpires = 0;
//	}
//}stRecvSubAlarm,*pstRecvSubAlarm;
//
//
//typedef struct _stRecvSubDev
//{
//	char    szUacID[SG_DEVICE_CODE_LEN];
//	char    szEvent[EVENT_LEN];
//	int     nExpires;
//	int     nRet;
//	stRecvSubDev()
//	{
//		memset(szUacID,0,SG_DEVICE_CODE_LEN);
//		memset(szEvent,0,EVENT_LEN);
//		nRet = 0;
//		nExpires = 0;
//	}
//}stRecvSubDev,*pstRecvSubDev;
//
//
//
//
//typedef struct _stErrCode
//{
//	char    szID[SG_DEVICE_CODE_LEN];
//	char    szUacID[SG_DEVICE_CODE_LEN];
//	int     nErrCode;
//	int     nType; //流程类型
//	char    szErrMsg[ERR_MSG_LEN];
//	stErrCode()
//	{
//		memset(szID,0,SG_DEVICE_CODE_LEN);
//		memset(szUacID,0,SG_DEVICE_CODE_LEN);
//		memset(szErrMsg,0,ERR_MSG_LEN);
//		nType = 0;
//		nErrCode = 0;
//	}
//}stErrCode,*pstErrCode;




//----------------------------------------------------------------------
class  SipRequestInfo
{
private:
	TSIPMessage*   pTSIPMsg;      //消息中不准带有Body   
	std::string    szBody;
public:
	int            nClientID;         //消息ID,每条消息的nClientId 不同
	SIP_METHOD     eMethodType;       //SIP消息方法	
	int            nStatusCode;       //状态码

	SipRequestInfo()
	{
		pTSIPMsg    = NULL;
		szBody.clear();
		eMethodType = SIP_METHOD_UNUSED;
		nClientID   = -1;
		nStatusCode = -1;
	}

	SipRequestInfo(SIP_METHOD method)
	{	
		eMethodType = method;
		nClientID = -1;
		nStatusCode = -1;
		pTSIPMsg = SIP_SIPMessage_Malloc(eMethodType);
		szBody.clear();
	}

	void CopyMessage(SIP_METHOD m,TSIPMessagePtr message)
	{
		if(pTSIPMsg)
		{	
			SIP_SIPMessage_Free(&pTSIPMsg, eMethodType);
			pTSIPMsg = NULL;
		}
		pTSIPMsg = SIP_Message_Copy(message, m);
	}


	SipRequestInfo(const SipRequestInfo &a)
	{
		nClientID   = a.nClientID;
		eMethodType = a.eMethodType;
		nStatusCode = a.nStatusCode;
		szBody      = a.szBody;
		pTSIPMsg = NULL;
		CopyMessage(eMethodType, a.pTSIPMsg);
	}

	SipRequestInfo(int nSeq, SIP_METHOD m, int error, TSIPMessagePtr message)
	{
		nClientID   = nSeq;
		nStatusCode = error;
		eMethodType = m;
		pTSIPMsg    = NULL;
		szBody.clear();
		CopyMessage(eMethodType, message);

	}
	~SipRequestInfo()
	{
		Clear();
	}

	void SetBody(char* szNewBody)
	{
		if(szNewBody)
		{
			szBody = szNewBody;
		}
		else
			szBody.clear();
	}
	SipRequestInfo & operator =(const SipRequestInfo &a)
	{
		Clear();
		Copy(a);
		return *this;
	}
	bool CheckHeader()
	{
		return pTSIPMsg && pTSIPMsg->pSIPHeader && pTSIPMsg->pSIPHeader->pGeneralHeader;
	}

	std::string Body() 
	{
		return szBody;
	}
	TSIPMessage* Header()
	{
		return pTSIPMsg;
	}
//public:
private:
	void Copy(const SipRequestInfo &a)
	{
		nClientID   = a.nClientID;
		eMethodType = a.eMethodType;
		nStatusCode = a.nStatusCode;
		szBody      = a.szBody;
		CopyMessage(eMethodType, a.pTSIPMsg);
	}
	

	void Clear()
	{
		if(pTSIPMsg)
		{	
			SIP_SIPMessage_Free(&pTSIPMsg, eMethodType);
			pTSIPMsg = NULL;
		}
		szBody.clear();
	}
};

#endif