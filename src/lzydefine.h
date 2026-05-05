#ifndef	__PRE_DEFINE_H__
#define __PRE_DEFINE_H__


/*=====================================================================================================

力之源 项目:
	跨平台的宏、以及基本头文件预定义
	所有预定义常量\结构声明

作者:
	包军卫 jy_bjw@163.com

开发环境:
	Visual C++ .Net 2008,Windows 2008
	Eclipse 3.4.2 + CDT, gcc 4.2.3(cygwin)

=====================================================================================================*/
#ifndef __unix__
#define	__unix__
#endif

#ifdef _WIN32


#pragma warning( disable : 4018)
#pragma warning( disable : 4200)

#endif

#ifdef __unix__

#ifndef BASETYPES
#define BASETYPES
typedef signed short  		SHORT;
typedef SHORT				*PSHORT;
typedef unsigned long		ULONG;
typedef ULONG				*PULONG;
typedef unsigned short		USHORT;
typedef USHORT				*PUSHORT;
typedef unsigned char		UCHAR;
typedef UCHAR				*PUCHAR;
typedef char				*PSZ;
#endif  /* !BASETYPES */

#ifndef NULL
#ifdef __cplusplus
#define NULL				0
#else
#define NULL				((void *)0)
#endif
#endif

#ifndef FALSE
#define FALSE               0
#endif

#ifndef TRUE
#define TRUE                1
#endif

#ifndef CONST
#define CONST				const
#endif

typedef unsigned long       DWORD;
typedef int                 BOOL;
typedef unsigned char       BYTE;
typedef unsigned short      WORD;
typedef float               FLOAT;
typedef FLOAT               *PFLOAT;
typedef BOOL				*PBOOL;
typedef BOOL				*LPBOOL;
typedef BYTE				*PBYTE;
typedef BYTE				*LPBYTE;
typedef int					*PINT;
typedef int					*LPINT;
typedef WORD				*PWORD;
typedef WORD				*LPWORD;
typedef long				*LPLONG;
typedef DWORD				*PDWORD;
typedef DWORD				*LPDWORD;
typedef void				*LPVOID;
typedef CONST void			*LPCVOID;
typedef void				*PVOID;

typedef int                 INT;
typedef unsigned int        UINT;
typedef unsigned int        *PUINT;
#endif

/*=====================================================================================================

	所有预定义常量\结构声明，不允许修改

=====================================================================================================*/

#pragma pack(push, 1)

#ifdef __cplusplus
extern "C" {
#endif

//#define		LZY_MAGIC							0x4c5a595f		//协议标识"LZY_"
//#define		LZY_PROTOCOL						0x01			//协议版本

		typedef enum tagLZY_ENUM_CTRL_CMD_TYPE	//控制命令类型
		{
			LZY_CTRL_CMD_NONE 		= 0x00,
			LZY_CTRL_CMD_AIR_MODE 	= 0x01,
			LZY_CTRL_CMD_AIR_STATU 	= 0x02,
			LZY_CTRL_CMD_AIR_AUTO 	= 0x03,
			LZY_CTRL_CMD_DEHUMI 	= 0x04,
			LZY_CTRL_CMD_DOOR 		= 0x05,
			LZY_CTRL_CMD_VENFAN 	= 0x06,
			LZY_CTRL_CMD_LIGHT 		= 0x07,	
			LZY_CTRL_CMD_WTPUMP		= 0x08,
			LZY_CTRL_CMD_CTRLMODE 	= 0x09,
		}LZY_ENUM_CTRL_CMD_TYPE;
			
		typedef enum tagLZY_ENUM_HEADER_CONST
		{
			LZY_PROTOCOL = 0x01,	   //协议版本
			LZY_MAGIC = 0x4c5a595f, 	//协议标识"LZY_"
		}LZY_ENUM_HEADER_CONST;
	
		// 请求类型:区分数据部分的枚举类型
		typedef enum tagLZY_ENUM_REQUEST_TYPE
		{
			LZY_REQUEST_NONE = 0x00,			// 未定义
			LZY_REQUEST_LOGIN = 0x01,			// 注册/登陆类命令
			LZY_REQUEST_HEART = 0x02,			// 心跳
			LZY_REQUEST_CONFIG = 0x03,			// 配置
			LZY_REQUEST_READ = 0x04,			// 读数据命令
			LZY_REQUEST_CRTL = 0x05,			// 控制命令
			LZY_REQUEST_UPDATE = 0x06,			// 更新升级
			
		}LZY_ENUM_REQUEST_TYPE;
	
		// 答复类型
		typedef enum tagLZY_ENUM_REPLY_TYPE
		{
			LZY_REPLY_NONE = 0xE0,				// 拒绝应答
			LZY_REPLY_LOGIN = 0xE1, 			// 登录应答
			LZY_REPLY_HEART = 0xE2, 			// 心跳应答
			LZY_REPLY_CONFIG = 0xE3,			// 配置应答
			LZY_REPLY_READ = 0xE4,				// 读数据应答
			LZY_REPLY_CRTL = 0xE5,				// 控制应答
			LZY_REPLY_UPDATE = 0xE6,			// 升级应答
			
		}LZY_ENUM_REPLY_TYPE;
			


		//客户端状态枚举
		typedef enum tagLZY_ENUM_CLIENT_STATUS 
		{
			LZY_CLIENT_STATUS_NONETWORK	= 0,			//no network
			LZY_CLIENT_STATUS_OFFLINES 	= 1,			//OffLine Status;
			LZY_CLIENT_STATUS_ONLINES	= 2,			//OnLine Status;
			LZY_CLIENT_STATUS_LOGINS	= 3,			//Login Status;
			LZY_CLIENT_STATUS_TRANS		= 4,			//Trans Status;
			LZY_CLIENT_STATUS_IDLES		= 5 			//IDLES Status;
			
		}LZY_ENUM_CLIENT_STATUS;
				

/*************************************************************************************************************************************************/
		
		// 标准消息头
		typedef struct tagLZY_HEADER_Struct	{
			int						magic;						// 一个4字节的标识，LZY_MAGIC
			BYTE					deviceName[32];
			BYTE					protocol;					// 协议的版本号
			BYTE					messageType;				// 消息类型(LZY_ENUM_MESSAGE_TYPE ):0请求,1批请求,2答复,3验证连接,4关闭连接...
		} LZY_HEADER_Struct, *PLZY_HEADER_Struct;


		/*=====================================================================================================
		
			下面的是具体的应用数据报文格式（推荐的标准格式）
			
		=====================================================================================================*/
		

		//系统所有状态数据结构
		
		typedef struct tagLZY_AIR_CTRL_Struct
		{

			USHORT airCurrent;			//空调检测电流
			BYTE airCtrlmode;			//空调控制模式
			BYTE airRunstatu;			//空调运行状态
			BYTE airAutorun;			//空调来电自启
		} LZY_AIR_CTRL_Struct,*PLZY_AIR_CTRL_Struct;
		
		typedef struct tagLZY_DATA_Struct
		{
			SHORT  	airtempes[2];           //空调温度 x2
			SHORT 	airhumids[2];			//空调湿度 x2
			SHORT  	envtempes[2];           //温度 x2
			SHORT 	envhumids[2];			//湿度 x2
			SHORT 	envOzones[2];			//臭氧 x2
			SHORT 	envWaters[2];			//水位 x2
			SHORT 	envSf6gas;				//六氟化硫 x1
			SHORT 	envOxygen;				//氧气 x1				
			char 	staDoorgd;				//门磁状态 x4
			char 	staLights;				//灯光控制模块 x1
			char 	staDehumi;				//除湿机控制模块 x1
			char 	staVenfan;				//排风扇控制模块 x1
			char 	staWtpump;				//水泵控制模块 x1
			char 	staAirctl;				//空调控制模块 x1
			BYTE 	alarmIrin;				//红外入侵报警状态 x4
			BYTE 	alarmSmog;				//烟感报警状态 x4
			BYTE 	alarmDoor;				//门禁异常报警
			BYTE 	alarmWater;				//水位报警
			BYTE 	alarmSf6gas;			//六氟化硫气体报警
			BYTE 	alarmOxygen;			//氧气报警
			BYTE 	alarmOzone;				//臭氧报警
			BYTE 	sysCtrlMode;			//系统控制模式，0 手动控制，1 自动控制
		}LZY_DATA_Struct,*PLZY_DATA_Struct;

		//系统所有控制数据结构
		typedef struct tagLZY_CTRL_Struct
		{
			BYTE cmdType;					//命令类型，控制还是读数据
			BYTE aircdtCtrl;				//空调控制
			BYTE dehumiCtrl;				//除湿机控制
			BYTE fanoutCtrl;				//排风扇控制
			BYTE doorgdCtrl;				//门禁控制
			BYTE lightsCtrl;				//灯光控制
			BYTE wtpumpCtrl;				//水泵控制
			BYTE sysmodeCtrl;				//系统模式控制
		}LZY_CTRL_Struct,*PLZY_CTRL_Struct;

		
		typedef struct tagLZY_UPLOAD_Struct
		{
			LZY_HEADER_Struct header;
			LZY_DATA_Struct info;
		}LZY_UPLOAD_Struct,*PLZY_UPLOAD_Struct;
	
		typedef struct tagLZY_COMMAND_Struct
		{
			LZY_HEADER_Struct header;
			LZY_CTRL_Struct cmd;
		}LZY_COMMAND_Struct,*PLZY_COMMAND_Struct;
	

		//下载文件时的结构信息
		typedef struct tagRD_DOWNLOAD_FILE
		{
			USHORT		Version;			//版本号
			UCHAR		FileName[50];		//文件名
			USHORT		FileSize;			//文件长度
			USHORT		PacketTotal;		//总包数
			USHORT		PacketNo;			//当前包号
			USHORT		DataSize;			//当前包大小
			BYTE		Data[1024];
		} RD_DOWNLOAD_FILE,* PRD_DOWNLOAD_FILE;


#ifdef __cplusplus
	}
#endif

#pragma pack(pop)

#endif

