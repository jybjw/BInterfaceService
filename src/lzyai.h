/****************************************************************************************
*	Copyright (C), 	江苏省江阴市力之源智能电器有限公司
*	File name:		lzyai.h
*	Author:			包军卫
*	Version:			1.0
*	Date: 			2018-8-15
*	Description: 	配电站智能监控系统
* 
*	Others:      	
* 					
*	Function List:
*
*	History:
*	1.	Date:		2018-8-15
*	  	Author: 		包军卫
*	  	Modification: 	新建文件

****************************************************************************************/
#ifndef __LZYAI_H__
#define __LZYAI_H__


#define DEBUG						//所有调试信息的总开关

//调试函数宏定义
#ifdef DEBUG
//#define DPRINTF(fmt, args...) printf("%s: " fmt , __FUNCTION__, ## args)
#else
//#define DPRINTF(fmt, args...)
#endif

/* 
********************************************************************************************************* 
*                                         data types 
********************************************************************************************************* 
*/ 
typedef unsigned char  BOOLEAN; 
typedef unsigned char  INT8U;                    /* Unsigned  8 bit quantity                           */ 
typedef signed   char  INT8S;                    /* Signed    8 bit quantity                           */ 
typedef unsigned short int   INT16U;                   /* Unsigned 16 bit quantity                           */ 
typedef signed   short int   INT16S;                   /* Signed   16 bit quantity                           */ 
typedef unsigned int  INT32U;                   /* Unsigned 32 bit quantity                           */ 
typedef signed   int  INT32S;                   /* Signed   32 bit quantity                           */ 
typedef float          FP32;                     /* Single precision floating point                    */ 
typedef double         FP64;                     /* Double precision floating point                    */ 

typedef unsigned char uint8;
typedef unsigned short int uint16;
typedef unsigned char uchar;
typedef signed short int int16;


#pragma pack(push, 1)

//传感器通信设备，使用485端口
typedef enum tag_LZY_ENUM_DEVICE_PORT
{				
	LZY_DEVICE_PORT_AIRCTL	=1,	//空调
	LZY_DEVICE_PORT_HUMCTL	=2,	//除湿机
	LZY_DEVICE_PORT_DOOR	=3, //门禁
	LZY_DEVICE_PORT_TP_HM	=4, //温湿度
	LZY_DEVICE_PORT_SF6O2	=5,	//SF6
	LZY_DEVICE_PORT_OZONE	=6,	//臭氧
	LZY_DEVICE_PORT_WATER   =7, //水位
	LZY_DEVICE_PORT_IO_OUT	=8, //灯光和声光报警 
	
}LZY_ENUM_DEVICE_PORT;


//IEC61850遥测
typedef	enum tagLZY_ENUM_IEC_YC
{
	LZY_IEC_YC_TEMP1	=0,
	LZY_IEC_YC_HUMI1	=1,
	LZY_IEC_YC_TEMP2	=2,
	LZY_IEC_YC_HUMI2	=3,
	LZY_IEC_YC_OZONE1	=4,
	LZY_IEC_YC_OZONE2	=5,
	LZY_IEC_YC_WATER1	=6,
	LZY_IEC_YC_WATER2	=7,
	LZY_IEC_YC_SF6GAS	=8,
	LZY_IEC_YC_OXYGEN	=9,	
}LZY_ENUM_IEC_YC;


//IEC61850遥信
typedef	enum tagLZY_ENUM_IEC_YX
{
	LZY_IEC_YX_ALMOZONE1	=0,	
	LZY_IEC_YX_ALMOZONE2	=1, 
	LZY_IEC_YX_ALMWATER1 	=2,
	LZY_IEC_YX_ALMWATER2 	=3,
	LZY_IEC_YX_ALMSSF6		=4,
	LZY_IEC_YX_ALMOXYGEN	=5,
	LZY_IEC_YX_DEHUMI		=6,
	LZY_IEC_YX_AIRCTL		=7,
	LZY_IEC_YX_VENFAN		=8,
	LZY_IEC_YX_DOORSTU		=9,
	LZY_IEC_YX_ALMDOOR		=10,
	LZY_IEC_YX_LIGHT		=11,
	LZY_IEC_YX_WTPUMP		=12,
	LZY_IEC_YX_ALMIRIN		=13,
	LZY_IEC_YX_ALMSMOG		=14,
}LZY_ENUM_IEC_YX;

typedef	enum tagLZY_NM_ENUM_IEC_YX
{
	LZY_NM_IEC_YX_DOOR			=0,
	LZY_NM_IEC_YX_LIGHT			=1,
	LZY_NM_IEC_YX_DEHUMI		=2,
	LZY_NM_IEC_YX_VENFAN		=3,
	LZY_NM_IEC_YX_WTPUMP		=4,
	LZY_NM_IEC_YX_AIRCTL		=5,
	LZY_NM_IEC_YX_ALMIRIN		=6,
	LZY_NM_IEC_YX_ALMSMOG		=7,
	LZY_NM_IEC_YX_ALMDOOR		=8,
	LZY_NM_IEC_YX_ALMWATER		=9,
	LZY_NM_IEC_YX_ALMSSF6		=10,
	LZY_NM_IEC_YX_ALMOXYGEN 	=11,
	LZY_NM_IEC_YX_ALMOZONE		=12,	
}LZY_NM_ENUM_IEC_YX;


//IEC61850遥控
typedef	enum tagLZY_ENUM_IEC_YK
{
	LZY_IEC_YK_AIRCTL		=0,
	LZY_IEC_YK_DEHUMI		=1,
	LZY_IEC_YK_VENFAN		=2,
	LZY_IEC_YK_DOOR			=3,
	LZY_IEC_YK_LIGHT		=4,	
	LZY_IEC_YK_WTPUMP		=5,
}LZY_ENUM_IEC_YK;

//状态指示灯定义
typedef	enum tagLZY_ENUM_LED_STATUS
{
	LZY_LED_STATUS_ON	=0,
	LZY_LED_STATUS_OFF	=1,
	
}LZY_ENUM_LED_STATUS;


//状态指示灯定义
typedef	enum tagLZY_ENUM_LED_TYPE
{
	LZY_LED_TYPE_DAT	=0,
	LZY_LED_TYPE_RUN	=1,
	LZY_LED_TYPE_NET 	=2,
	
}LZY_ENUM_LED_TYPE;


//状态指示灯定义
typedef	enum tagLZY_ENUM_AIR_STATUS
{
	LZY_AIR_STATUS_OFF		=0,
	LZY_AIR_STATUS_COOL		=1,
	LZY_AIR_STATUS_HOT 		=2,
	LZY_AIR_STATUS_UNKNOWN	=3,	
}LZY_ENUM_AIR_STATUS;


typedef enum tag_LZY_ENUM_IO_IN
{				
	LZY_IO_IN_SMOG1		=14,	//烟感1
	LZY_IO_IN_SMOG2		=15,	//烟感2
	LZY_IO_IN_SMOG3 	=16,	//烟感3
	LZY_IO_IN_SMOG4 	=17,	//烟感4
	LZY_IO_IN_IRS1		=18,	//红外入侵1
	LZY_IO_IN_IRS2		=19,	//红外入侵2
	LZY_IO_IN_IRS3		=20,	//红外入侵3
	LZY_IO_IN_IRS4		=21,	//红外入侵4
	LZY_IO_IN_MNLIGHT	=22,	//手动灯光
	LZY_IO_IN_DRSTATE	=23,	//门禁状态
	LZY_IO_IN_DRALARM	=24,	//门禁报警
	LZY_IO_IN_DRINOUT	=25,	//门禁出入
}LZY_ENUM_IO_IN;

typedef enum tag_LZY_ENUM_IO_OUT
{				
	LZY_IO_OUT_LIGHT		=6,	//灯光
	LZY_IO_OUT_ALARM		=7,	//报警
	LZY_IO_OUT_FAN			=8,	//风机
	LZY_IO_OUT_PUMP			=9,	//水泵
}LZY_ENUM_IO_OUT;


//风扇控制参数
typedef enum tag_LZY_ENUM_FAN_CTRL
{				
	LZY_FAN_CTRL_SF6		=1,	//六氟化硫
	LZY_FAN_CTRL_OXY		=2,	//氧气
	LZY_FAN_CTRL_OZN1		=4,	//臭氧1
	LZY_FAN_CTRL_OZN2		=8, //臭氧2	
	LZY_FAN_CTRL_DHM1		=16,//除湿1
	LZY_FAN_CTRL_DHM2		=32,//除湿2
}LZY_ENUM_FAN_CTRL;


//报警控制参数
typedef enum tag_LZY_ENUM_ALARM_CTRL
{				
	LZY_ALARM_CTRL_IRSIN	=1,	//红外入侵
	LZY_ALARM_CTRL_DOORGD	=2,	//门禁
	LZY_ALARM_CTRL_WATERS	=4,	//水位
	LZY_ALARM_CTRL_SF6GAS	=8, //SF6气体
	LZY_ALARM_CTRL_OXYGEN	=16, //氧气
	LZY_ALARM_CTRL_OZONES	=32, //臭氧
	LZY_ALARM_CTRL_SMOG		=64, //烟感	
}LZY_ENUM_ALARM_CTRL;




typedef struct tagLZY_CTRLPARA_Struct
{
	uint16 dehumidityS;	//湿度设定值
	uint16 dehumidityH;	//湿度最高值
	uint16 dehumidityI;	//湿度回差值
	uint16 aircdtTempS;	//温度设定值
	uint16 aircdtTempH;	//温度最高值
	uint16 aircdtTempI;	//温度回差值
	uint16 waterLevelS;	//水位设定值
	uint16 waterLevelH;	//最高水位值
	uint16 waterLevelI;	//水位回差值
	uint16 oznContentS;	//臭氧设定值
	uint16 oznContentH;	//臭氧最高值
	uint16 oznContentI;	//臭氧回差值
	uint16 sf6ContentS;	//sf6设定值
	uint16 sf6ContentH;	//sf6最高值
	uint16 sf6ContentI;	//sf6回差值
	uint16 oxyContentS;	//氧气设定值
	uint16 oxyContentL;	//氧气最低值
	uint16 oxyContentI;	//氧气回差值	
}LZY_CTRLPARA_Struct,*PLZY_CTRLPARA_Struct;

//传感器通信设备，使用485端口
typedef struct tag_LZY_DEVICE_PORT_Struct
{				
	uint8 airctl;	//空调
	uint8 dehumi;	//除湿机
	uint8 doorgd;	//门禁
	uint8 tphumi;	//温湿度
	uint8 sf6o2;	//SF6
	uint8 ozone;	//臭氧
	uint8 water;	//水位
	uint8 inout;	//输入输出 	
}LZY_DEVICE_PORT_Struct,*PLZY_DEVICE_PORT_Struct;

typedef struct tagLZY_DOOR_Struct
{
	uchar databuf[1024];	//数据缓冲区
	int datalen;		//数据长度
	int flag;			//更新标记
}LZY_DOOR_Struct,*PLZY_DOOR_Struct;

#pragma pack(pop)


#endif
