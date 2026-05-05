

#include "SGPlayer_Constant.h"

#ifndef SGPLAYER_STRUCT_H
#define SGPLAYER_STRUCT_H
////-----------------------------------------------------------------------------
////     结构定义
////-----------------------------------------------------------------------------

/// SDK信息
typedef struct _TPluginInfo
{
    ///数据结构长度
    long nSize;          
    ///模块描述
    char szDesc[DES_LEN];            
    ///插件版本
    char szSoftVersion[DEFAULT_LEN]; 
    ///厂商信息
    char szProvider[DEFAULT_LEN];    
}TPluginInfo;

/// 帧信息
typedef  struct _TFrameInfo
{
    ///画面宽，单位像素。如果是音频数据则为0
    long nWidth;                     
    ///画面高。如果是音频数据则为0
    long nHeight;                    
    ///时标信息，单位毫秒
    long nStamp;                     
    ///数据类型，1（T_AUDIO16），2（T_RGB32）， 3（T_YV12）
    DEOCDE_DATA_TYPE nDecodeType;                      
    ///每帧持续时间
    long nFrameDuration;                 
}TFrameInfo;

///视频参数信息
typedef struct _TVideoParams
{
    ///亮度（取值：0-255）
    int nBrightness;
    ///对比度（取值：0-255）
    int nContrast;
    ///饱和度（取值：0-255）
    int nSaturation;
    ///色调（取值：0-255）
    int nHue;
}TVideoParams;

///流数据参数
typedef struct _TStreamDataParams
{
    ///数据内容
    BYTE*   pBuffer;
    ///数据长度
    long    nSize;
    ///保留值
    long    nReserved1;
    ///保留值
    long    nReserved2;
}TStreamDataParams;

///解码回调参数信息
typedef struct _TDecCallbackParams
{
    ///数据内容
    BYTE*       pBuf;
    ///数据长度
    long        nSize;
    ///帧信息
    TFrameInfo* pFrameInfo;
    ///保留值
    long    nReserved1;
    ///保留值
    long    nReserved2;
}TDecCallbackParams;

///绘图回调参数信息
typedef struct _TDrawCallbackParams
{
    ///画图DC
    HDC     hDc;
    ///保留值
    long    nReserved1;
    ///保留值
    long    nReserved2;
}TDrawCallbackParams;

///文件索引信息
typedef struct _TFileIndexParams
{
    ///帧编号
    long    nFrameNo;
    ///文件位置
    long    nFilePos;
    ///帧时标（毫秒）
    long    nFrameTime;    
}TFileIndexParams;

#endif //SGPLAYER_STRUCT_H