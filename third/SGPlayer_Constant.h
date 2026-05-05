
#ifndef SGPLAYER_CONSTANT_H
#define SGPLAYER_CONSTANT_H

//-----------------------------------------------------------------------------
//     常量定义
//-----------------------------------------------------------------------------
///无错误
#define        IFC_ERR_NO                       0     
///参数非法
#define        IFC_ERR_INVALID_PARA             1     
///调用顺序不对
#define        IFC_ERR_ORDER                    2     
///多媒体时钟设置失败
#define        IFC_ERR_TIMER_MEDIA              3     
///视频解码失败
#define        IFC_ERR_VIDEO_DEC                4     
///音频解码失败
#define        IFC_ERR_AUDIO_DEC                5     
///分配内存失败
#define        IFC_ERR_MEMORY_ALLOC             6     
///文件操作失败
#define        IFC_ERR_OPEN_FILE                7     
///创建线程事件等失败
#define        IFC_ERR_OBJ_CREATE               8     
///创建directDraw失败
#define        IFC_ERR_DDRAW_CREATE             9     
///创建后端缓存失败
#define        IFC_ERR_OFFSCREEN_CREATE         10    
///缓冲区满，输入流失败
#define        IFC_ERR_OVER_BUF                 11    
///创建音频设备失败
#define        IFC_ERR_SOUND_CREATE             12    
 ///设置音量失败
#define        IFC_ERR_VOLUME_SET               13   
 ///只能在播放文件时才能使用此接口
#define        IFC_ERR_ONLY_FILE_SUPPORT        14   
///只能在播放流时才能使用此接口
#define        IFC_ERR_ONLY_STREAM_SUPPORT      15    
///系统不支持， 解码器只能工作在Pentium 3以上
#define        IFC_ERR_SYS_NOT_SUPPORT          16    
///没有文件头
#define        IFC_ERR_FILEHEADER_UNKNOWN       17    
///解码器和编码器版本不对应
#define        IFC_ERR_VERSION_INCORRECT        18    
///初始化解码器失败
#define        IFC_ERR_DECODER_INIT             19    
///文件太短或码流无法识别
#define        IFC_ERR_FILE_CHECK               20    
///初始化多媒体时钟失败
#define        IFC_ERR_TIMER_INIT               21    
///位拷贝失败
#define        IFC_ERR_BLT                      22    
///显示overlay失败
#define        IFC_ERR_UPDATE                   23    
///打开文件失败，流类型是复合流
#define        IFC_ERR_FILE_OPEN_MULTI          24    
///打开文件失败，流类型是视频流
#define        IFC_ERR_FILE_OPEN_VIDEO          25    
///JPEG压缩失败
#define        IFC_ERR_JPG_COMPRESS             26    
///文件不支持
#define        IFC_ERR_EXTRACT_SUPPORT          27    
///数据错误
#define        IFC_ERR_DATA_EXTRACT             28    
///解码密钥错误
#define        IFC_ERR_KEY_SECRET               29    
///解码关键帧失败
#define        IFC_ERR_KEYFRAME_DECODE          30    
///数据不足
#define        IFC_ERR_MORE_DATA_NEED           31    
///无效端口号
#define        IFC_ERR_PORT_INVALID             32    
///查找失败
#define        IFC_ERR_NOT_FIND                 33   


//KUANGWEI ADDED BEGIN***********
///无效的Handle
#define        IFC_ERR_INVALID_HANDLE           34   
///没有初始化
#define        IFC_ERR_NO_INITIAL               35   
///已经初始化
#define        IFC_ERR_ALREADY_INITIAL          36   
///解码时没有头数据
#define        IFC_ERR_NO_HEADER_DATA           37   
///未发现解码参数
#define        IFC_ERR_NO_FIND_DEC_PARM         38   
///无效的参数
#define        IFC_ERR_INVALID_PARAMETER        39   
///打开解码器失败
#define        IFC_ERR_OPEN_CODECS_FAILURE      40   
///设置显示模式失败
#define        IFC_ERR_SET_VIDEO_MODE_FAILURE   41   
///没有发现codec
#define        IFC_ERR_CODEC_NOT_FOUND          42   
///打开codec错误
#define        IFC_ERR_OPEN_CODEC_ERROR         43   
///DirectDraw初始化失败
#define        IFC_ERR_DDRAW_INITIAL_FAILURE    44   
///创建Overlay表面失败
#define        IFC_ERR_DDRAW_CREATE_OVERLAY_SURFACE_FAILURE                 45   
///创建yuv与rgb转换器失败
#define        IFC_ERR_DDRAW_CREATE_CONVERTER_FAILURE                       46   
///创建后台表面失败
#define        IFC_ERR_DDRAW_CREATE_BACK_SURFACE_FAILURE                    47   
///获取物理色彩深度失败
#define        IFC_ERR_DDRAW_GET_COLOR_DEPTH                                48   
///创建视频裁减器失败
#define        IFC_ERR_DDRAW_CREATE_CLIPPER_FAILURE                         49   
///将窗口指定到裁减器失败
#define        IFC_ERR_DDRAW_ATTACH_WND_TO_CLIPPER                          50   
///将裁减器关联到主表面失败
#define        IFC_ERR_DDRAW_SET_CLIPPER_TO_PRIMARY_SURFACE                 51   
///流未打开
#define        IFC_ERR_NO_OPEN_STREAM                                       52   
///无效的显示窗口句柄
#define        IFC_ERR_INVALID_WINDOW_HANDLE                                53   
///音频播放初始化失败
#define        IFC_AUDIO_ERROR_INITIAL                                      54   
///未初始化音频库
#define        IFC_AUDIO_ERROR_NO_INITIAL                                   55   
///音量范围不正确
#define        IFC_AUDIO_ERROR_VOLUME                                       56   
///停止播放音频失败
#define        IFC_AUDIO_ERROR_STOP                                         57   
///设置音频播放位置失败
#define        IFC_AUDIO_ERROR_SETPOSITION                                  58   
///播放音频失败
#define        IFC_AUDIO_ERROR_PLAY                                         59   
///没有打开音频流
#define        IFC_AUDIO_ERROR_NOT_OPEN_STREAM                              60   
///没有打开录音音频流
#define        IFC_AUDIO_ERROR_NOT_OPEN_RECORD_STREAM                       61   
//KUANGWEI ADDED END*************

///未定义错误
#define		   IFC_ERR_UN_DEFINE				255


///名字命名长度
#define        NAME_LEN                         64   
///描述符长度
#define        DES_LEN                          128   
///默认字符串长度
#define        DEFAULT_LEN                      128   


///播放类型：实时流
#define        IFC_PLAY_REAL                    0
///播放类型：历史流
#define        IFC_PLAY_HISTORY                 1

///数据流类型:视频流
//#define        IFC_STREAM_VIDEO                 0
///数据流类型:音频流
//#define        IFC_STREAM_AUDIO                 1
///数据流类型:音视频混合流
//#define        IFC_STREAM_MULTI                 2

///声音打开类型：独占方式
#define        IFC_OPEN_SOUND_EXCLUSIVE         0
///声音打开类型：共享方式
#define        IFC_OPEN_SOUND_SHARE             1

/// 显示最多视频路数
#define IFC_MAX_VIDEO_MATRIX                    81

/// 无效句柄
//#define SG_INVALID_HANDLE                       0xFFFFFFFF

typedef enum _DEOCDE_DATA_TYPE{
    T_AUDIO16       = 1,
    T_RGB32         = 2,
    T_YV12          = 3,
}DEOCDE_DATA_TYPE;

#endif  //SGPLAYER_CONSTANT_H
 