
#include <string>


/** @brief 客户端ID*/
typedef int Rtsp_Handler_t;


/** @brief 枚举常量,方法类型*/
enum RTSPTYPE
{
	DESCRIBE		= 1, /**< DESCRIBE*/
	OPTIONS			= 2, /**< OPTIONS*/
	PAUSE			= 3, /**< PAUSE*/
	PLAY			= 4, /**< PLAY*/
	SETUP			= 5, /**< SETUP*/
	TEARDOWN		= 6, /**< TEARDOWN*/
	ANNOUNCE		= 7, /**< ANNOUNCE*/
	GETPARAMETER	= 8, /**< GETPARAMETER*/
	SETPARAMETER	= 9, /**< SETPARAMETER*/
	PING			= 10,/**< PING*/
	REDIRECT		= 11 /**< REDIRECT*/
};

/** @brief 枚举常量,时间类型*/
enum RTSP_TIMETYPE
{
	NPT   = 1,/**< NPT时间*/
	SMPTE = 2,/**< SMPTE时间*/
	UTC   = 3, /**< UTC时间*/
};

/** @brief 枚举常量,传输协议类型*/
// enum RTSP_PROTOCOLTYPE
// {
// 	TCP = 1,
// 	UDP = 2,
// };

/** @brief 枚举常量,转分发方式*/
enum RTSP_CASTTYPE
{
	UNICAST		= 1,/**< 单播*/
	MULTICAST	= 2 /**< 多播*/
};

/** @brief 枚举常量,转分发方式*/
enum RTSP_IPSTYPE
{
	RTSP_IPV4		= 1, /**< IP4*/
	RTSP_IPV6		= 2, /**< IP6*/
	RTSP_IPV4_IPV6	= 3  /**< IP6&IPV4*/
};

/** @brief TSetupRequest结构体*/
struct TSetupRequest
{
	char szURI[1024]; /**< 文件URI*/
	int  nTransType;  /**< 传输类型*/
	int  nCastType;	  /**< 转分发方式*/
	int  nRTPPort;    /**< RTP端口（默认RTP+1为RTCP端口）*/
	char szRTPIP[128];/**< RTP目标IP地址*/
	void*pReserved;   /**< 保留*/
	TSetupRequest()
	{
		nTransType = -1 ;
		nCastType = -1;
		nRTPPort =  -1;

		memset(szRTPIP,0,sizeof(szRTPIP));
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TSetupResponse结构体*/
struct TSetupResponse	
{
	char szURI[1024];  /**< 文件URI*/
	int  nTransType;   /**< 传输类型*/
	int  nCastType;    /**< 转分发方式*/
	char szDestIP[128];/**< 客户端接收RTP视频流的地址*/
	int  nDestPort;    /**< 客户端接收RTP视频流的端口*/
	char szSource[128];/**< IP地址*/
	int  nServerPort;  /**< Server端RTP端口，RTCP端口为该端口+1*/
	void*pReserved;    /**< 保留*/
	TSetupResponse()
	{
		nTransType = -1;
		nCastType = -1 ;
		nDestPort = -1 ;
		nServerPort = -1 ;
		memset(szURI,0,sizeof(szURI));
		memset(szDestIP,0,sizeof(szDestIP));
		memset(szSource,0,sizeof(szSource));
		pReserved = NULL ;
	}
};
/** @brief TOptionsRequest结构体*/
struct TOptionsRequest
{
	char szURI[1024];/**< 文件URI*/
	void*pReserved;  /**< 保留*/
	TOptionsRequest()
	{
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};	
/** @brief TOptionSResponse结构体*/
struct TOptionsResponse
{
	char szMethod[256];/**< Server端支持的方法*/
	TOptionsResponse()
	{
		memset(szMethod,0,sizeof(szMethod));
	}
};
/** @brief TDescribeRequest结构体*/
struct TDescribeRequest
{
	char szURI[1024];/**< 文件URI*/
	void*pReserved;  /**< 保留*/
	TDescribeRequest()
	{
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TDescribeResponse结构体*/
struct TDescribeResponse
{
	char szURI[1024];	/**< 文件URI*/
	void*pReserved;		/**< 保留*/
	char szSDPInfo[1024];/**< SDPinfo*/
	TDescribeResponse()
	{
		memset(szURI,0,sizeof(szURI));
		memset(szSDPInfo,0,sizeof(szSDPInfo));
		pReserved = NULL ;
	}
};
/** @brief TDate结构体*/
struct TDate
{
	int nYear;		/**< 年*/
	int nMonth;		/**< 月*/
	int nDay;		/**< 日*/
	void *pReserved;/**< 保留*/
	TDate()
	{
		nYear  = 0;
		nMonth = 0;
		nDay   = 0;
		pReserved = NULL;
	}
};	
/** @brief TTime结构体*/
struct TTime
{
	int nHour;		/**< 时*/
	int nMinute;	/**< 分*/		
	int nSecond;	/**< 秒*/		
	void *pReserved;/**< 保留*/
	TTime()
	{
		nHour   = 0;
		nMinute = 0;
		nSecond = 0;
		pReserved = NULL;
	}
};	
/** @brief TDateTimeList结构体*/
struct TDateTimeList
{
	TDate tDate;
	TTime tTime;
	float fSeconds;  /**< 绝对时间*/
	TDateTimeList * pNext;
	TDateTimeList()
	{
		fSeconds = 0.000000;
		pNext = NULL;
	}
};
/** @brief TPlayRequest结构体*/
struct TPlayRequest
{
	char szURI[1024];				/**< 文件URI*/
	float  fScale;					/**< 播放速度*/
	TDateTimeList * pDateTimeList;	/**< 时间链表*/
	int  nTimeType;					/**< 时间类型*/
	void*pReserved;					/**< 保留*/
	TPlayRequest()
	{
		nTimeType = -1 ;
		pDateTimeList = NULL;
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
		fScale = 0.000000;
	}
};
/** @brief TPlayResponse结构体*/
struct TPlayResponse
{
	char szURI[1024];			  /**< 文件URI*/
	float  fScale;				  /**< 播放速度*/
	TDateTimeList * pDateTimeList;/**< 时间链表*/
	int  nTimeType;				  /**< 时间类型*/
	void*pReserved;				  /**< 保留*/
	TPlayResponse()
	{
		nTimeType = -1 ;
		pDateTimeList = NULL;
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
		fScale = 0.000000;
	}
};
/** @brief TPauseRequest结构体*/
struct TPauseRequest
{
	char szURI[1024];				/**< 文件URI*/
	TDateTimeList * pDateTimeList;	/**< 时间链表*/
	int  nTimeType;					/**< 时间类型*/
	void*pReserved;					/**< 保留*/
	TPauseRequest()
	{
		nTimeType = -1 ;
		pDateTimeList = NULL;
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TPauseResponse结构体*/
struct TPauseResponse
{
	char szURI[1024];				/**< 文件URI*/
	TDateTimeList * pDateTimeList;	/**< 时间链表*/
	int  nTimeType;					/**< 时间类型*/
	void*pReserved;					/**< 保留*/
	TPauseResponse()
	{
		nTimeType = -1 ;
		pDateTimeList = NULL;
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TTearDownRequest结构体*/
struct TTearDownRequest
{
	char szURI[1024];/**< 文件URI*/
	void*pReserved;  /**< 保留*/
	TTearDownRequest()
	{
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TTearDownResponse结构体*/
struct TTearDownResponse
{
	char szURI[1024];/**< 文件URI*/
	void*pReserved;  /**< 保留*/
	TTearDownResponse()
	{
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TAnnounceRequest结构体*/
struct TAnnounceRequest
{
	char szURI[1024];/**< 文件URI*/
	void*pReserved;  /**< 保留*/
	TAnnounceRequest()
	{
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TAnnounceResponse结构体*/
struct TAnnounceResponse
{
	char szURI[1024];				/**< 文件URI*/
	TDateTimeList * pDateTimeList;	/**< 时间链表*/
	int  nTimeType;					/**< 时间类型*/
	void*pReserved;					/**< 保留*/
	TAnnounceResponse()
	{
		nTimeType = -1;
		pDateTimeList = NULL;
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TGetParameterRequest结构体*/
struct TGetParameterRequest
{
	char szURI[1024];/**< 文件URI*/
	void*pReserved;  /**< 保留*/
	TGetParameterRequest()
	{
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TGetParameterResponse结构体*/
struct TGetParameterResponse
{
	char szURI[1024];/**< 文件URI*/
	void*pReserved;  /**< 保留*/
	TGetParameterResponse()
	{
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TSetParameterRequest结构体*/
struct TSetParameterRequest
{
	char szURI[1024];/**< 文件URI*/
	void*pReserved;  /**< 保留*/
	TSetParameterRequest()
	{
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TSetParameterResponse结构体*/
struct TSetParameterResponse
{
	char szURI[1024];/**< 文件URI*/
	void*pReserved;  /**< 保留*/
	TSetParameterResponse()
	{
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TPingRequest结构体*/
struct TPingRequest
{
	char szURI[1024];/**< 文件URI*/
	void*pReserved;  /**< 保留*/
	TPingRequest()
	{
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TPingResponse结构体*/
struct TPingResponse
{
	char szURI[1024];/**< 文件URI*/
	void*pReserved;  /**< 保留*/
	TPingResponse()
	{
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TRedirectRequest结构体*/
struct TRedirectRequest
{
	char szURI[1024];/**< 文件URI*/
	void*pReserved;  /**< 保留*/
	TRedirectRequest()
	{
		memset(szURI,0,sizeof(szURI));
		pReserved = NULL ;
	}
};
/** @brief TRedirectResponse结构体*/
struct TRedirectResponse
{
	char szURI[1024];
	void*pReserved;
	TRedirectResponse()
	{
		pReserved = NULL;
		memset(szURI,0,sizeof(szURI));
	}
};

