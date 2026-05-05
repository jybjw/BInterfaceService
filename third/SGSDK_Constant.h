
#ifndef SGSDK_CONSTANT_H
#define SGSDK_CONSTANT_H

//-----------------------------------------------------------------------------
//     常量定义
//-----------------------------------------------------------------------------

///DVR类型：未知
#define SG_DVR_TYPE_UNKNOWN          0xFF

///DVR通道数
#define SG_CHANNEL_NUM               16

///DVR硬盘数
#define SG_DVR_DISK_NUM              16

/// 设备编码长度 编码18个字符，结束符1个
#define SG_DEVICE_CODE_LEN          19
/// 设备IP地址长度 

#ifdef SG_IP_LEN
#undef SG_IP_LEN
#endif // SG_IP_LEN

#ifndef SG_IP_LEN
#define SG_IP_LEN                   32
#endif // !SG_IP_LEN

/// 设备默认字符串长度 
#define SG_DEFAULT_LEN              64
/// 日志信息字符串长度 
#define SG_LOG_LEN                  512
/// 文件名长度 
#define SG_FILENAME_LEN             128
// 码标长度
#define SG_DECODE_TAG_LEN           4

#define SG_IPV6_LEN                 512

///  \defgroup SGSDK接口技术规范宏定义-通信方式 SGSDK接口技术规范-宏定义-通信方式

///通信方式-TCP \ingroup SGSDK接口技术规范宏定义-通信方式
#define SG_SDK_TCP                  0
///通信方式-UDP \ingroup SGSDK接口技术规范宏定义-通信方式
#define SG_SDK_UDP                  1
///通信方式-多播 \ingroup SGSDK接口技术规范宏定义-通信方式
#define SG_SDK_MULTI                2
///通信方式-RTP \ingroup SGSDK接口技术规范宏定义-通信方式
#define SG_SDK_RTP                  3

///  \defgroup SGSDK接口技术规范宏定义-遥控 SGSDK接口技术规范-宏定义-遥控

/// 固定无遥控 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_CONTROL_NO           0
/// 基于原生SDK遥控 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_CONTROL_SDK          1
/// PELCO D协议 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_CONTROL_PELCO_D      2
/// PELCO P协议 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_CONTROL_PELCO_P      3


///最大通道数
#define SG_SDK_MAX_CHANNEL          16

///光圈关停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_IRIS_CLOSE_OFF                 0x0101    
///光圈关 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_IRIS_CLOSE_ON                  0x0102    
///光圈开 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_IRIS_OPEN_OFF                  0x0103    
///光圈开停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_IRIS_OPEN_ON                   0x0104    

///近聚焦停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_FOCUS_NEAR_OFF                 0x0201    
///近聚焦 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_FOCUS_NEAR_ON                  0x0202    
///远聚焦停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_FOCUS_FAR_OFF                  0x0203    
///远聚焦 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_FOCUS_FAR_ON                   0x0204    

///缩小停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_ZOOM_IN_OFF                    0x0301    
///缩小 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_ZOOM_IN_ON                     0x0302    
///放大停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_ZOOM_OUT_OFF                   0x0303    
///放大 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_ZOOM_OUT_ON                    0x0304    

///向上停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_UP_OFF                         0x0401    
///向上 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_UP_ON                          0x0402    
///向下停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_DOWN_OFF                       0x0403    
///向下 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_DOWN_ON                        0x0404    
///右转停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_RIGHT_OFF                      0x0501    
///右转 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_RIGHT_ON                       0x0502    
///左转停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_LEFT_OFF                       0x0503    
///左转 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_LEFT_ON                        0x0504    

///预置位保存 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_PRESET_SAVE                    0x0601    
///预置位调用 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_PRESET_GOTO                    0x0602    
///预置位删除 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_PRESET_CLEAR                   0x0603    

///左上方向运动停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_UP_LEFT_OFF                    0x0701    
///左上方向运动 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_UP_LEFT_ON                     0x0702    
///左下方向运动停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_DOWN_LEFT_OFF                  0x0703    
///左下方向运动 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_DOWN_LEFT_ON                   0x0704    
///右上方向运动停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_UP_RIGHT_OFF                   0x0801    
///右上方向运动 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_UP_RIGHT_ON                    0x0802    
///右下方向运动停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_DOWN_RIGHT_OFF                 0x0803    
///右下方向运动 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_DOWN_RIGHT_ON                  0x0804    
///停止当前动作 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_CURRENT_STOP                   0x0901    

///雨刷开 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_WIPER_ON                       0x0A01    
///雨刷关 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_WIPER_OFF                      0x0A02    
///灯亮 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_LIGHT_ON                       0x0B01    
///灯灭 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_LIGHT_OFF                      0x0B02    
///加热开 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_HEATER_ON                      0x0C01    
///加热关 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_HEATER_OFF                     0x0C02    
///红外开, 辅助设备1上，需要施工进行比对 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_INFRARED_ON                    0x0D01    
///红外关 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_INFRARED_OFF                   0x0D02    

///线性扫描开始 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_LINEAR_SCAN_ON                 0x0E01    
///线性扫描停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_LINEAR_SCAN_OFF                0x0E02    
///轨迹巡航开始 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_TRACK_CRUISE_ON                0x0F01    
///轨迹巡航停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_TRACK_CRUISE_OFF               0x0F02    
///预置位巡航开始 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_PRESET_CRUISE_ON               0x1001    
///预置位巡航停止 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_PRESET_CRUISE_OFF              0x1002    

///云台锁定 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_PTZ_LOCK                       0x1101    
///云台解锁 \ingroup SGSDK接口技术规范宏定义-遥控
#define SG_SDK_PTZ_UNLOCK                     0x1102    

/// SDK 不支持方法和参数宏定义
#define SG_SDK_UNSUPPORT                    0xFF

//-----------------------------------------------------------------------------
//     告警事件类型定义
/// \defgroup SGSDK接口技术规范宏定义-告警事件类型 SGSDK接口技术规范-宏定义-告警事件类型
//-----------------------------------------------------------------------------
///视频丢失 \ingroup SGSDK接口技术规范宏定义-告警事件类型
#define SG_SDK_ALARM_VIDEO_LOSS             0x00000001        
///移动侦测 \ingroup SGSDK接口技术规范宏定义-告警事件类型
#define SG_SDK_ALARM_MOVE_DETECT            0x00000002        
///视频遮挡 \ingroup SGSDK接口技术规范宏定义-告警事件类型
#define SG_SDK_ALARM_VIDEO_COVER            0x00000004        

///高温告警 \ingroup SGSDK接口技术规范宏定义-告警事件类型
#define SG_SDK_ALARM_HIGH_TEMP              0x00000100        
///低温告警 \ingroup SGSDK接口技术规范宏定义-告警事件类型
#define SG_SDK_ALARM_LOW_TEMP               0x00000200        
///风扇故障 \ingroup SGSDK接口技术规范宏定义-告警事件类型
#define SG_SDK_ALARM_FAN_FAIL               0x00000400        
///磁盘故障 \ingroup SGSDK接口技术规范宏定义-告警事件类型
#define SG_SDK_ALARM_DISK_FAIL              0x00000800        

///状态事件告警 \ingroup SGSDK接口技术规范宏定义-告警事件类型
#define SG_SDK_ALARM_STATUE                 0x00010000        

///定时录像 \ingroup SGSDK接口技术规范宏定义-告警事件类型
#define SG_SDK_EVENT_SCHEDULE_REC           0x00100000        
///用户请求录像 \ingroup SGSDK接口技术规范宏定义-告警事件类型
#define SG_SDK_EVENT_REQUEST_REC            0x00200010        

///最大视频文件数量
#define MAX_VIDEOFILE_NUM 1024*4

//-----------------------------------------------------------------------------
//     错误代码定义开始
//-----------------------------------------------------------------------------
///没有错误。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NOERROR                       0     
///用户名密码错误。注册时输入的用户名或者密码错误。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PASSWORD                      1     
///用户名密码错误。注册时输入的用户名或者密码错误。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_USERNAME                      2     
///打开通道号错误。设备没有对应的通道号. \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_OPEN_CHANNEL                  3     
///关闭通道号错误。设备没有对应的通道号 \ingroup SGSDK接口技术规范异常消息回调
#define   SG_ERROR_CLOSE_CHANNEL                  4     
///权限不足。该注册用户没有权限执行当前对设备的操作，可以与远程用户参数配置做对比。 \ingroup SGSDK接口技术规范异常消息回调      
#define    SG_ERROR_NOENOUGHPRI                   5     
///SDK未初始化。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NOINIT                        6     
///通道号错误。设备没有对应的通道号。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CHANNEL                       7     
///连接到设备的用户个数超过最大。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_OVER_MAXLINK                  8     
///版本不匹配。SDK和设备的版本不匹配。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_VERSIONNOMATCH                9     
///连接设备失败。设备不在线或网络原因引起的连接超时等。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NETWORK_FAIL_CONNECT          10    
///向设备发送失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NETWORK_SEND                  11    
///从设备接收数据失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NETWORK_RECV                  12    
///从设备接收数据超时。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NETWORK_RECV_TIMEOUT          13    
///传送的数据有误。发送给设备或者从设备接收到的数据错误，如远程参数配置时输入设备不支持的值。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NETWORK_ERRORDATA             14    
///调用次序错误。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_ORDER                         15    
///无此权限。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_OPERNOPERMIT                  16    
///设备命令执行超时。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_COMMANDTIMEOUT                17    
///串口号错误。指定的设备串口号不存在。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_ERRORSERIALPORT               18    
///报警端口错误。指定的设备报警输出端口不存在。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_ERRORALARMPORT                19    
///参数错误。SDK接口中给入的输入或输出参数为空。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PARAMETER                     20    
///设备通道处于错误状态 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CHAN_EXCEPTION                21    
///设备无硬盘。当设备无硬盘时，对设备的录像文件、硬盘配置等操作失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NODISK                        22    
///硬盘号错误。当对设备进行硬盘管理操作时，指定的硬盘号不存在时返回该错误。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_ERRORDISKNUM                  23    
///设备硬盘满。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_DISK_FULL                     24    
///设备硬盘出错 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_DISK                          25    
///设备不支持。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NOSUPPORT                     26    
///设备忙。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_BUSY                          27    
///设备修改不成功。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_MODIFY_FAIL                   28    
///密码输入格式不正确 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PASSWORD_FORMAT       29    
///硬盘正在格式化，不能启动操作。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_DISK_FORMATING                30    
///设备资源不足。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_DVRNORESOURCE                 31    
///设备操作失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_DVROPRATEFAILED               32    
///语音对讲、语音广播操作中采集本地音频或打开音频输出失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_OPENHOSTSOUND_FAIL            33    
///设备语音对讲被占用。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_DVRVOICEOPENED                34    
///时间输入不正确。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_TIMEINPUTERROR                35    
///回放时设备没有指定的文件。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NOSPECFILE                    36    
///创建文件出错。本地录像、保存图片、获取配置文件和远程下载录像时创建文件失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CREATEFILE            37    
///打开文件出错。设置配置文件、设备升级、上传审讯文件时打开文件失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_FILEOPENFAIL                  38    
///上次的操作还没有完成。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_OPERNOTFINISH                 39    
///获取当前播放的时间出错。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_GETPLAYTIMEFAIL               40    
///播放出错。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYFAIL                      41    
///文件格式不正确。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_FILEFORMAT            42    
///路径错误 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_DIR                   43    
///SDK资源分配错误。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_ALLOC_RESOURCE        44    
///声卡模式错误。当前打开声音播放模式与实际设置的模式不符出错。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_AUDIO_MODE            45    
///缓冲区太小。接收设备数据的缓冲区或存放图片缓冲区不足。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NOENOUGH_BUF                  46    
///创建SOCKET出错。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CREATESOCKET          47    
///设置SOCKET出错。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_SETSOCKET             48    
///个数达到最大。分配的注册连接数、预览连接数超过SDK支持的最大数。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_MAX_NUM                       49    
///用户不存在。注册的用户ID已注销或不可用。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_USERNOTEXIST                  50    
///写FLASH出错。设备升级时写FLASH失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_WRITEFLASHERROR               51    
///设备升级失败。网络或升级文件语言不匹配等原因升级失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_UPGRADEFAIL                   52    
///解码卡已经初始化过。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CARDHAVEINIT                  53    
///调用播放库中某个函数失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYERFAILED                  54    
///登录设备的用户数达到最大。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_MAX_USERNUM                   55    
///获得本地PC的IP地址或物理地址失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_GETLOCALIPANDMACFAIL          56    
///设备该通道没有启动编码。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NOENCODEING                   57    
///IP地址不匹配。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_IPMISMATCH                    58    
///MAC地址不匹配。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_MACMISMATCH                   59    
///升级文件语言不匹配。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_UPGRADELANGMISMATCH           60    
///播放器路数达到最大。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_MAX_PLAYERPORT                61    
///备份设备中没有足够空间进行备份。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NOSPACEBACKUP                 62    
///没有找到指定的备份设备。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NODEVICEBACKUP                63    
///图像素位数不符，限24色。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PICTURE_BITS          64    
///图片高*宽超限，限128*256。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PICTURE_DIMENSION     65    
///图片大小超限，限100K。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PICTURE_SIZ           66    
///载入当前目录下Player Sdk出错。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_LOADPLAYERSDKFAILED           67    
///找不到Player Sdk中某个函数入口。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_LOADPLAYERSDKPROC     68    
///载入当前目录下DSsdk出错。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_LOADDSSDKFAILED               69    
///找不到DsSdk中某个函数入口。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_LOADDSSDKPROC         70    
///调用硬解码库DsSdk中某个函数失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_DSSDK                 71    
///声卡被独占。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_VOICEMONOPOLIZE               72    
///加入多播组失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_JOINMULTICASTFAILED           73    
///建立日志文件目录失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CREATEDIR             74    
///绑定套接字失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_BINDSOCKET            75    
///socket连接中断，此错误通常是由于连接中断或目的地不可达。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_SOCKETCLOSE           76    
///注销时用户ID正在进行某操作。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_USERID_ISUSING                77    
///监听失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_SOCKETLISTEN          78    
///程序异常。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PROGRAM_EXCEPTION             79    
///写文件失败。本地录像、远程下载录像、下载图片等操作时写文件失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_WRITEFILE_FAILED              80    
///禁止格式化只读硬盘。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_FORMAT_READONLY               81    
///远程用户配置结构中存在相同的用户名。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_WITHSAMEUSERNAME              82    
///导入参数时设备型号不匹配。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_DEVICETYPE            83    
///导入参数时语言不匹配。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_LANGUAGE              84    
///导入参数时软件版本不匹配。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PARAVERSION           85    
///预览时外接IP通道不在线。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_IPCHAN_NOTALIVE               86    
///加载标准协议通讯库StreamTransClient失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_SDK              87    
///加载转封装库失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CONVERT_SDK           88    
///超出最大的IP接入通道数。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_IPC_COUNT_OVERFLOW            89    
///图像增强仪，参数模式错误（用于硬件设置时，客户端进行软件设置时错误值）。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PARAMMODE             90    
///视频综合平台，码分器不在线。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CODESPITTER_OFFLINE           91    
///设备正在备份。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_BACKUP_COPYING                92    
///通道不支持该操作。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CHAN_NOTSUPPORT               93    
///高度线位置太集中或长度线不够倾斜。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CALLINEINVALID                94    
///取消标定冲突，如果设置了规则及全局的实际大小尺寸过滤。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CALCANCELCONFLICT             95    
///标定点超出范围。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CALPOINTOUTRANGE              96    
///尺寸过滤器不符合要求。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_FILTERRECTINVALID             97    
///名称已存在。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NAME_NOT_ONLY                 98    
///阵列达到上限。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_OVER_MAX_ARRAY                99    
///虚拟磁盘达到上限。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_OVER_MAX_VD                   100   
///虚拟磁盘槽位已满。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_VD_SLOT_EXCEED                101   
///重建阵列所需物理磁盘状态错误。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PD_STATUS_INVALID             102   
///重建阵列所需物理磁盘为指定热备。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PD_BE_DEDICATE_SPARE          103   
///重建阵列所需物理磁盘非空闲。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PD_NOT_FREE                   104   
///不能从当前的阵列类型迁移到新的阵列类型。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CANNOT_MIG2NEWMODE            105   
///迁移操作已暂停。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_MIG_PAUSE                     106   
///正在执行的迁移操作已取消。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_MIG_CANCEL                    107   
///阵列上阵列上存在虚拟磁盘，无法删除阵列。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_EXIST_VD                      108   
///对象物理磁盘为虚拟磁盘组成部分且工作正常。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_TARGET_IN_LD_FUNCTIONAL       109   
///指定的物理磁盘被分配为虚拟磁盘。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_HD_IS_ASSIGNED_ALREADY        110   
///物理磁盘数量与指定的RAID等级不匹配。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_INVALID_HD_COUNT              111   
///阵列正常，无法重建。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_LD_IS_FUNCTIONAL              112   
///存在正在执行的后台任务。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_BGA_RUNNING                   113   
///无法用ATAPI盘创建虚拟磁盘。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_LD_NO_ATAPI                   114   
///阵列无需迁移。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_MIGRATION_NOT_NEED            115   
///物理磁盘不属于同意类型。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_HD_TYPE_MISMATCH              116   
///无虚拟磁盘，无法进行此项操作。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NO_LD_IN_DG                   117   
///磁盘空间过小，无法被指定为热备盘。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NO_ROOM_FOR_SPARE             118   
///磁盘已被分配为某阵列热备盘。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_SPARE_IS_IN_MULTI_DG          119   
///阵列缺少盘。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_DG_HAS_MISSING_PD             120   
///配置ID不合理。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_ID                    121   
///多边形不符合要求。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_POLYGON               122   
///规则参数不合理。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RULE_PARAM            123   
///配置信息冲突。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RULE_CFG_CONFLICT             124   
///当前没有标定信息。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CALIBRATE_NOT_READY           125   
///摄像机参数不合理。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CAMERA_DATA           126   
///长度不够倾斜，不利于标定。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CALIBRATE_DATA_UNFIT          127   
///标定出错，以为所有点共线或者位置太集中。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CALIBRATE_DATA_CONFILICT      128   
///摄像机标定参数值计算失败。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CALIBRATE_CALC_FAIL           129   
///输入的样本标定线超出了样本外接矩形框。 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_CALIBRATE_LINE_OUT_RECT       130   
///没有设置进入区域 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_ENTER_RULE_NOT_READY          131   
///交通事件规则中没有包括车道（特值拥堵和逆行） \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_AID_RULE_NO_INCLUDE_LANE      132   
///当前没有设置车道 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_LANE_NOT_READY                133   
///事件规则中包含2种不同方向 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RULE_INCLUDE_TWO_WAY          134   
///车道和数据规则冲突 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_LANE_TPS_RULE_CONFLICT        135   
///不支持的事件类型 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_NOT_SUPPORT_EVENT_TYPE        136   
///车道没有方向 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_LANE_NO_WAY                   137   
///尺寸过滤框不合理 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_SIZE_FILTER           138   
///获取RTSP端口错误 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_GETPORTFAILED            139   
///RTSP DECRIBE发送超时 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_DESCRIBESENDTIMEOUT      140   
///RTSP DECRIBE发送失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_DESCRIBESENDERROR        141   
///RTSP DECRIBE接收超时 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_DESCRIBERECVTIMEOUT      142   
///RTSP DECRIBE接收数据错误 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_DESCRIBERECVDATALOST     143   
///RTSP DECRIBE接收失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_DESCRIBERECVERROR        144   
///RTSP DECRIBE服务器返回401,501等错误 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_DESCRIBESERVERERR        145   
///RTSP SETUP发送超时 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_SETUPSENDTIMEOUT         146   
///RTSP SETUP发送错误 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_SETUPSENDERROR           147   
///RTSP SETUP接收超时 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_SETUPRECVTIMEOUT         148   
///RTSP SETUP接收数据错误 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_SETUPRECVDATALOST        149   
///RTSP SETUP接收失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_SETUPRECVERROR           150   
///设备超过最大连接数 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_OVER_MAX_CHAN            151   
///RTSP PLAY发送超时 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_PLAYSENDTIMEOUT          152   
///RTSP PLAY发送错误 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_PLAYSENDERROR            153   
///RTSP PLAT接收超时 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_PLAYRECVTIMEOUT          154   
///RTSP PLAY接收数据错误 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_PLAYRECVDATALOST         155   
///RTSP PLAY接收失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_PLAYRECVERROR            156   
///RTSP PLAY设备返回错误状态 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_PLAYSERVERERR            157   
///RTSP TEARDOWN发送超时 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_TEARDOWNSENDTIMEOUT      158   
///RTSP TEARDOWN发送错误 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_TEARDOWNSENDERROR        159   
///RTSP TEARDOWN接收超时 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_TEARDOWNRECVTIMEOUT      160   
///RTSP TEARDOWN接收数据错误 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_TEARDOWNRECVDATALOST     161   
///RTSP TEARDOWN接收失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_TEARDOWNRECVERROR        162   
///RTSP TEARDOWN设备返回错误状态 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_RTSP_TEARDOWNSERVERERR        163   
///没有错误 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_NOERROR                164   
///输入参数非法 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_PARA_OVER              165   
///调用顺序不对 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_ORDER          166   
///多媒体时钟设置失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_TIMER          167   
///视频解码失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_DEC_VIDEO      168   
///音频解码失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_DEC_AUDIO      169   
///分配内存失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_ALLOC_MEMORY   170   
///文件操作失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_OPEN_FILE      171   
///创建线程事件等失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_CREATE_OBJ     172   
///创建directDraw失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_CREATE_DDRAW   173   
///创建后端缓存失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_CREATE_OFFSCREEN_ERROR   174   
///缓冲区满，输入流失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_BUF_OVER                 175   
///创建音频设备失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_CREATE_SOUND             176   
///设置音量失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_SET_VOLUME               177   
///只能在播放文件时才能使用此接口 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_SUPPORT_FILE_ONLY        178   
///只能在播放流时才能使用此接口 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_SUPPORT_STREAM_ONLY      179   
///系统不支持，解码器只能工作在Pentium 3以上 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_SYS_NOT_SUPPORT          180   
///没有文件头 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_FILEHEADER_UNKNOWN       181   
///解码器和编码器版本不对应 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_VERSION_INCORRECT        182   
///初始化解码器失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PALYM4_INIT_DECODER             183   
///文件太短或码流无法识别 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_CHECK_FILE               184   
///初始化多媒体时钟失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_INIT_TIMER               185   
///位拷贝失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_BLT                      186   
///显示overlay失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_UPDATE                   187   
///打开混合流文件失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_OPEN_FILE_ERROR_MULTI    188   
///打开视频流文件失败 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_OPEN_FILE_ERROR_VIDEO    189   
///JPEG压缩错误 \ingroup SGSDK接口技术规范异常消息回调
#define    SG_ERROR_PLAYM4_JPEG_COMPRESS            190  
//索引错误
#define    SG_ERROR_INDEX                           191
//智能错误码索引
#define    SG_ERROR_VCA_INDEX                       192  
//标定出错，以为所有点共线或者位置太集中
#define    SG_ERROR_CALIBRATE_DATA_CONFLICT         193
//failed when creating off-screen surface. 
#define    SG_ERROR_PLAYM4_CREATE_OFFSCREEN         194
//Don't support the version of this file.
#define    SG_ERROR_PLAYM4_EXTRACT_NOT_SUPPORT      195  
#define    SG_ERROR_PLAYM4_EXTRACT_NOT_SUPPORT      195
//extract video data failed.                                               
#define    SG_ERROR_PLAYM4_EXTRACT_DATA        196
//no error                                        
#define    SG_ERROR_QOS_OK                     197
//qos error                                        
#define    SG_ERROR_QOS                                 198  
//invalid arguments                               
#define    SG_ERROR_QOS_ERR_INVALID_ARGUMENTS            199  
//session net found                               
#define    SG_ERROR_QOS_ERR_SESSION_NOT_FOUND            200  
//lib not initialized                             
#define    SG_ERROR_QOS_ERR_LIB_NOT_INITIALIZED         201  
//outtofmem                                       
#define    SG_ERROR_QOS_ERR_OUTOFMEM           202  
//packet unknow                                   
#define    SG_ERROR_QOS_ERR_PACKET_UNKNOW      203  
//packet version error                            
#define    SG_ERROR_QOS_ERR_PACKET_VERSION     204  
//packet length error                             
#define    SG_ERROR_QOS_ERR_PACKET_LENGTH      205  
//packet too big                                  
#define    SG_ERROR_QOS_ERR_PACKET_TOO_BIG     206  
//schedparams invalid bandwidth                   
#define    SG_ERROR_QOS_ERR_SCHEDPARAMS_INVALID_BANDWIDTH 207  
//schedparams bad fraction                        
#define    SG_ERROR_QOS_ERR_SCHEDPARAMS_BAD_FRACTION 208  
//schedparams bad minimum interval                
#define    SG_ERROR_QOS_ERR_SCHEDPARAMS_BAD_MINIMUM_INTERVAL 209  
//句柄无效                                        
#define    SG_ERROR_INVALID_HANDLE             210  
//用户参数不合法                                  
#define    SG_ERROR_ILLEGAL_PARAM              211  
//SDK清理出错                                     
#define    SG_ERROR_SDK_UNINIT                 212  
//申请render资源出错                              
#define    SG_ERROR_RENDER_OPEN                213  
//多画面预览中检测到通道数为0                     
#define    SG_ERROR_MULTIPLAY_NOCHANNEL        214  
//录音库初始化失败                                
#define    SG_ERROR_TALK_INIT                  215  
//录音库未经初始化                                
#define    SG_ERROR_TALK_NOT_INIT              216  
//实时数据已经处于保存状态                        
#define    SG_ERROR_REAL_ALREADY_SAVING        217  
//未保存实时数据                                  
#define    SG_ERROR_NOT_SAVING                 218  
//启动云台控制定时器失败                          
#define    SG_ERROR_PTZ_SET_TIMER              219  
//对返回数据的校验出错                            
#define    SG_ERROR_RETURN_DATA                220  
//查询不到录象                                    
#define    SG_ERROR_NO_RECORD_FOUND            221  
//下载已结束                                      
#define    SG_ERROR_DOWNLOAD_END               222  
//获取系统属性配置失败                            
#define    SG_ERROR_GETCFG_SYSATTR             223  
// 获取常规属性失败                               
#define    SG_ERROR_GETCFG_GENERAL             224  
//获取DSP能力描述失败                             
#define    SG_ERROR_GETCFG_DSPCAP              225  
//获取录象配置失败                                
#define    SG_ERROR_GETCFG_RECORD              226  
//获取解码器协议名称失败                          
#define    SG_ERROR_GETCFG_PRONAME             227  
//获取解码器属性失败                              
#define    SG_ERROR_GETCFG_485DECODER          228  
//获取232串口配置失败                             
#define    SG_ERROR_GETCFG_232COM              229  
//获取设备时间失败                                
#define    SG_ERROR_GETCFG_SYSTIME             230  
//获取预览参数失败                                
#define    SG_ERROR_GETCFG_PREVIEW             231  
//获取自动维护配置失败                            
#define    SG_ERROR_GETCFG_AUTOMT              232  
//获取视频矩阵配置失败                            
#define    SG_ERROR_GETCFG_VIDEOMTRX           233  
//获取区域遮挡配置失败                            
#define    SG_ERROR_ERROR_GETCFG_COVER           234  
//获取图象水印配置失败                            
#define    SG_ERROR_ERROR_GETCFG_WATERMAKE       235  
//修改常规属性失败                                
#define    SG_ERROR_ERROR_SETCFG_GENERAL       236  
//修改网络配置失败                                
#define    SG_ERROR_ERROR_SETCFG_NETCFG           237  
//修改通道名称失败                                
#define    SG_ERROR_ERROR_SETCFG_CHANNAME      238  
//修改视频属性失败                                
#define    SG_ERROR_ERROR_SETCFG_VIDEO           239  
//修改录象配置失败                                
#define    SG_ERROR_ERROR_SETCFG_RECORD           240  
//修改解码器属性失败                              
#define    SG_ERROR_ERROR_SETCFG_485DECODER       241  
//修改232串口配置失败                             
#define    SG_ERROR_ERROR_SETCFG_232COM           242  
//修改外部输入报警配置失败                        
#define    SG_ERROR_ERROR_SETCFG_ALARMIN       243  
//修改动态检测报警配置失败                        
#define    SG_ERROR_ERROR_SETCFG_ALARMDET       244  
//修改设备时间失败                                
#define    SG_ERROR_ERROR_SETCFG_SYSTIME       245  
//修改预览参数失败                                
#define    SG_ERROR_ERROR_SETCFG_PREVIEW       246  
//修改自动维护配置失败                            
#define    SG_ERROR_ERROR_SETCFG_AUTOMT           247  
//修改视频矩阵配置失败                            
#define    SG_ERROR_ERROR_SETCFG_VIDEOMTRX     248  
//修改区域遮挡配置失败                            
#define    SG_ERROR_ERROR_SETCFG_COVER           249  
//修改图象水印配置失败                            
#define    SG_ERROR_ERROR_SETCFG_WATERMAKE       250  
//修改无线网络信息失败                            
#define    SG_ERROR_ERROR_SETCFG_WLAN           251  
//选择无线网络设备失败                            
#define    SG_ERROR_ERROR_SETCFG_WLANDEV       252  
//修改主动注册参数配置失败                        
#define    SG_ERROR_ERROR_SETCFG_REGISTER       253  
//修改摄像头属性配置失败                          
#define    SG_ERROR_ERROR_SETCFG_CAMERA           254  
//修改红外报警配置失败                            
#define    SG_ERROR_ERROR_SETCFG_INFRARED       255  
//修改音频报警配置失败                            
#define    SG_ERROR_ERROR_SETCFG_SOUNDALARM       256  
//修改存储位置配置失败                            
#define    SG_ERROR_ERROR_SETCFG_STORAGE       257  
//音频编码接口没有成功初始化                      
#define    SG_ERROR_AUDIOENCODE_NOTINIT           258  
//数据过长                                        
#define    SG_ERROR_DATA_TOOLONGH               259  
//设备不支持该操作                                
#define    SG_ERROR_UNSUPPORTED                   260  
//设备资源不足                                    
#define    SG_ERROR_DEVICE_BUSY                   261  
//服务器已经启动                                  
#define    SG_ERROR_SERVER_STARTED               262  
//服务器尚未成功启动                              
#define    SG_ERROR_SERVER_STOPPED               263  
//输入序列号有误                                  
#define    SG_ERROR_LISTER_INCORRECT_SERIAL       264  
//获取硬盘信息失败                                
#define    SG_ERROR_QUERY_DISKINFO_FAILED       265  
//获取连接Session信息                             
#define    SG_ERROR_ERROR_GETCFG_SESSION       266  
//输入密码错误超过限制次数                        
#define    SG_ERROR_USER_FLASEPWD_TRYTIME       267  
//密码不正确                                      
#define    SG_ERROR_LOGIN_ERROR_PASSWORD       268  
//帐户不存在                                      
#define    SG_ERROR_LOGIN_ERROR_USER           269  
//等待登录返回超时                                
#define    SG_ERROR_LOGIN_ERROR_TIMEOUT           270  
//帐号已登录                                                         
#define    SG_ERROR_LOGIN_ERROR_RELOGGIN       271  
//帐号已被锁定                                                         
#define    SG_ERROR_LOGIN_ERROR_LOCKED           272  
//帐号已被列为黑名单                                                         
#define    SG_ERROR_LOGIN_ERROR_BLACKLIST       273  
//资源不足，系统忙                                                         
#define    SG_ERROR_LOGIN_ERROR_BUSY           274  
//登录设备超时，请检查网络并重试                                                         
#define    SG_ERROR_LOGIN_ERROR_CONNECT           275  
//网络连接失败                                                         
#define    SG_ERROR_LOGIN_ERROR_NETWORK           276  
//登录设备成功，但无法创建视频通道，请检查网络状况                                                            
#define    SG_ERROR_LOGIN_ERROR_SUBCONNECT       277  
//超过最大连接数                                                         
#define    SG_ERROR_LOGIN_ERROR_MAXCONNECT     278  
//Render库打开音频出错                                                         
#define    SG_ERROR_RENDER_SOUND_ON            279  
//Render库关闭音频出错                                                         
#define    SG_ERROR_RENDER_SOUND_OFF           280  
//Render库控制音量出错                                                         
#define    SG_ERROR_RENDER_SET_VOLUME             281  
//Render库设置画面参数出错                                                         
#define    SG_ERROR_RENDER_ADJUST                 282  
//Render库暂停播放出错                                                         
#define    SG_ERROR_RENDER_PAUSE                  283  
//Render库抓图出错                                                         
#define    SG_ERROR_RENDER_SNAP                   284  
//Render库步进出错                                                         
#define    SG_ERROR_RENDER_STEP                   285  
//Render库设置帧率出错                                                         
#define    SG_ERROR_RENDER_FRAMERATE              286  
//组名已存在                                                         
#define    SG_ERROR_GROUP_EXIST                   287  
//组名不存在                                                         
#define    SG_ERROR_GROUP_NOEXIST               288  
//组的权限超出权限列表范围                                                         
#define    SG_ERROR_GROUP_RIGHTOVER               289  
//组下有用户，不能删除                                                         
#define    SG_ERROR_GROUP_HAVEUSER               290  
//组的某个权限被用户使用，不能出除                                                         
#define    SG_ERROR_GROUP_RIGHTUSE               291  
//新组名同已有组名重复
#define SG_ERROR_GROUP_SAMENAME                               292 
//用户已存在
#define SG_ERROR_USER_EXIST                                   293 
//用户不存在
#define SG_ERROR_USER_NOEXIST                               294 
//用户权限超出组权限
#define SG_ERROR_USER_RIGHTOVER                               295 
//保留帐号，不容许修改密码
#define SG_ERROR_USER_PWD                                   296 
//密码不正确
#define SG_ERROR_USER_FLASEPWD                               297 
//密码不匹配
#define SG_ERROR_USER_NOMATCHING                           298 
//获取网卡配置失败
#define SG_ERROR_ERROR_GETCFG_ETHERNET                       299 
//获取无线网络信息失败
#define SG_ERROR_ERROR_GETCFG_WLAN                           300 
//获取无线网络设备失败
#define SG_ERROR_ERROR_GETCFG_WLANDEV                       301 
//获取主动注册参数失败
#define SG_ERROR_ERROR_GETCFG_REGISTER                       302 
//获取摄像头属性失败
#define SG_ERROR_ERROR_GETCFG_CAMERA                       303 
//获取红外报警配置失败
#define SG_ERROR_ERROR_GETCFG_INFRARED                       304 
//获取音频报警配置失败
#define SG_ERROR_ERROR_GETCFG_SOUNDALARM                   305 
//获取存储位置配置失败
#define SG_ERROR_ERROR_GETCFG_STORAGE                      306 
//获取邮件配置失败
#define SG_ERROR_ERROR_GETCFG_MAIL                           307 
//暂时无法设置
#define SG_ERROR_CONFIG_DEVBUSY                               308 
//配置数据不合法
#define SG_ERROR_CONFIG_DATAILLEGAL                           309 
//获取夏令时配置失败
#define SG_ERROR_ERROR_GETCFG_DST                          310 
//设置夏令时配置失败
#define SG_ERROR_ERROR_SETCFG_DST                          311 
//获取视频OSD叠加配置失败
#define SG_ERROR_ERROR_GETCFG_VIDEO_OSD                    312 
//设置视频OSD叠加配置失败
#define SG_ERROR_ERROR_SETCFG_VIDEO_OSD                    313 
//获取CDMA\GPRS网络配置失败
#define SG_ERROR_ERROR_GETCFG_GPRSCDMA                     314 
//设置CDMA\GPRS网络配置失败
#define SG_ERROR_ERROR_SETCFG_GPRSCDMA                     315 
//获取IP过滤配置失败
#define SG_ERROR_ERROR_GETCFG_IPFILTER                     316 
//设置IP过滤配置失败
#define SG_ERROR_ERROR_SETCFG_IPFILTER                          317 
//获取语音对讲编码配置失败
#define SG_ERROR_ERROR_GETCFG_TALKENCODE                        318 
//设置语音对讲编码配置失败
#define SG_ERROR_ERROR_SETCFG_TALKENCODE                        319 
//获取录像打包长度配置失败
#define SG_ERROR_ERROR_GETCFG_RECORDLEN                         320 
//设置录像打包长度配置失败
#define SG_ERROR_ERROR_SETCFG_RECORDLEN                         321 
//不支持网络硬盘分区
#define SG_ERROR_DONT_SUPPORT_SUBAREA                           322 
//获取设备上主动注册服务器信息失败
#define SG_ERROR_ERROR_GET_AUTOREGSERVER                        323 
//主动注册重定向注册错误
#define SG_ERROR_ERROR_CONTROL_AUTOREGISTER                     324 
//断开主动注册服务器错误
#define SG_ERROR_ERROR_DISCONNECT_AUTOREGISTER                  325 
//获取mms配置失败
#define SG_ERROR_ERROR_GETCFG_MMS                               326 
//设置mms配置失败
#define SG_ERROR_ERROR_SETCFG_MMS                               327 
//获取短信激活无线连接配置失败
#define SG_ERROR_ERROR_GETCFG_SMSACTIVATION                     328 
//设置短信激活无线连接配置失败
#define SG_ERROR_ERROR_SETCFG_SMSACTIVATION                     329 
//获取拨号激活无线连接配置失败
#define SG_ERROR_ERROR_GETCFG_DIALINACTIVATION                  330 
//设置拨号激活无线连接配置失败
#define SG_ERROR_ERROR_SETCFG_DIALINACTIVATION                  331 
//查询视频输出参数配置失败
#define SG_ERROR_ERROR_GETCFG_VIDEOOUT                          332 
//设置视频输出参数配置失败
#define SG_ERROR_ERROR_SETCFG_VIDEOOUT                          333 
//获取osd叠加使能配置失败
#define SG_ERROR_ERROR_GETCFG_OSDENABLE                         334 
//设置osd叠加使能配置失败
#define SG_ERROR_ERROR_SETCFG_OSDENABLE                         335 
//设置数字通道前端编码接入配置失败
#define SG_ERROR_ERROR_SETCFG_ENCODERINFO                       336 
//获取TV调节配置失败
#define SG_ERROR_ERROR_GETCFG_TVADJUST                          337 
//设置TV调节配置失败             
#define SG_ERROR_ERROR_SETCFG_TVADJUST                          338 
//请求建立连接失败
#define SG_ERROR_ERROR_CONNECT_FAILED                           339 
//请求刻录文件上传失败
#define SG_ERROR_ERROR_SETCFG_BURNFILE                          340 
//获取抓包配置信息失败
#define SG_ERROR_ERROR_SNIFFER_GETCFG                           341 
//设置抓包配置信息失败
#define SG_ERROR_ERROR_SNIFFER_SETCFG                           342 
//查询下载限制信息失败
#define SG_ERROR_ERROR_DOWNLOADRATE_GETCFG                      343 
//设置下载限制信息失败
#define SG_ERROR_ERROR_DOWNLOADRATE_SETCFG                      344 
//查询串口参数失败
#define SG_ERROR_ERROR_SEARCH_TRANSCOM                          345 
//获取预制点信息错误
#define SG_ERROR_ERROR_GETCFG_POINT                             346 
//设置预制点信息错误
#define SG_ERROR_ERROR_SETCFG_POINT                             347 
//SDK没有正常登出设备
#define SG_ERROR_SDK_LOGOUT_ERROR                               348 
//获取车载配置失败
#define SG_ERROR_ERROR_GET_VEHICLE_CFG                          349 
//设置车载配置失败
#define SG_ERROR_ERROR_SET_VEHICLE_CFG                          350 
//获取atm叠加配置失败
#define SG_ERROR_ERROR_GET_ATM_OVERLAY_CFG                      351 
//设置atm叠加配置失败
#define SG_ERROR_ERROR_SET_ATM_OVERLAY_CFG                      352 
//获取atm叠加能力失败
#define SG_ERROR_ERROR_GET_ATM_OVERLAY_ABILITY                  353 
//获取解码器解码轮巡配置失败
#define SG_ERROR_ERROR_GET_DECODER_TOUR_CFG                     354 
//设置解码器解码轮巡配置失败
#define SG_ERROR_ERROR_SET_DECODER_TOUR_CFG                     355 
//控制解码器解码轮巡失败
#define SG_ERROR_ERROR_CTRL_DECODER_TOUR                        356 
//超出设备支持最大用户组数目
#define SG_ERROR_GROUP_OVERSUPPORTNUM                           357 
//超出设备支持最大用户数目
#define SG_ERROR_USER_OVERSUPPORTNUM                            358 
//获取SIP配置失败
#define SG_ERROR_ERROR_GET_SIP_CFG                              359 
//设置SIP配置失败
#define SG_ERROR_ERROR_SET_SIP_CFG                              360 
//获取SIP能力失败
#define SG_ERROR_ERROR_GET_SIP_ABILITY                          361 
//获取WIFI ap配置失败
#define SG_ERROR_ERROR_GET_WIFI_AP_CFG                          362 
//设置WIFI ap配置失败
#define SG_ERROR_ERROR_SET_WIFI_AP_CFG                          363 
//获取解码策略配置失败
#define SG_ERROR_ERROR_GET_DECODE_POLICY                        364 
//设置解码策略配置失败
#define SG_ERROR_ERROR_SET_DECODE_POLICY                        365 
//拒绝对讲
#define SG_ERROR_ERROR_TALK_REJECT                              366 
//对讲被其他客户端打开
#define SG_ERROR_ERROR_TALK_OPENED                              367 
//资源冲突
#define SG_ERROR_ERROR_TALK_RESOURCE_CONFLICIT                  368 
//不支持的语音编码格式
#define SG_ERROR_ERROR_TALK_UNSUPPORTED_ENCODE                  369 
//无权限
#define SG_ERROR_ERROR_TALK_RIGHTLESS                           370 
//请求对讲失败
#define SG_ERROR_ERROR_TALK_FAILED                              371 
//获取机器相关配置失败
#define SG_ERROR_ERROR_GET_MACHINE_CFG                          372 
//设置机器相关配置失败
#define SG_ERROR_ERROR_SET_MACHINE_CFG                          373  
//未知DVR类型
#define SG_ERROR_UNKNOWN_DVR                                    374
// 未知的错误类型
#define SG_ERROR_UNKNOWN                                        375
//-----------------------------------------------------------------------------
//     错误代码定义结束
//-----------------------------------------------------------------------------

//--------------------------------------------------------------------
//文件类型定义
//--------------------------------------------------------------------
//视频丢失告警录像
#define VIDEO_LOST_ALARM                                                1
//移动侦测告警录像
#define MOBILE_DETECT_ALARM                                             2
//视频遮挡告警录像
#define VIDEO_COVER_ALARM                                               4
//设备高温告警
#define EQUIPMENT_HIGHT_ALARM                                           256
//设备低温告警
#define EQUIPMENT_LOW_ALARM                                             512
//风扇故障告警
#define FAN_FAULT_ALARM                                                 1024
//磁盘故障告警
#define DISK_FAULT_ALARM                                                2048
//状态事件告警
#define STATE_EVENT_ALARM                                               65536
//定时录像
#define TIME_VIDEO                                                      1048576
//用户请求录像
#define USER_REQUEST_VIDEO                                              2097152
//所有录像
#define ALL_VIDEO                                                       -1

//--------------------------------------------------------------------
//文件类型定义结束
//--------------------------------------------------------------------
// 分辨率定义 0-DCIF，1-CIF，2-QCIF，3-4CIF，4-2CIF，16-VGA，17-UXGA，18-SVGA，19-HD720p 
#define SG_RESOLUTION_DCIF    0
#define SG_RESOLUTION_CIF     1
#define SG_RESOLUTION_QCIF    2
#define SG_RESOLUTION_4CIF    3
#define SG_RESOLUTION_2CIF    4
#define SG_RESOLUTION_VGA     16
#define SG_RESOLUTION_UXGA    17
#define SG_RESOLUTION_SVGA    18
#define SG_RESOLUTION_HD720p  19

// 图像质量 0-最好，1-次好，2-较好，3-一般，4-较差，5-差
#define SG_PICQUALITY_BEST    0
#define SG_PICQUALITY_BETTER  1
#define SG_PICQUALITY_GOOD    2
#define SG_PICQUALITY_BAD     3
#define SG_PICQUALITY_WORSE   4
#define SG_PICQUALITY_WORST   5

// 编码类型 0-私有264，1-标准h264，2-标准mpeg4，7-M-JPEG 在此不分标准和私有
#define SG_VENCTYPE_H264       0
#define SG_VENCTYPE_MPEG4      2
#define SG_VENCTYPE_MJPEG      7

// 码率 
#define SG_VBITRATE_192K       9
#define SG_VBITRATE_224K       10
#define SG_VBITRATE_256K       11
#define SG_VBITRATE_320K       12
#define SG_VBITRATE_384K       13
#define SG_VBITRATE_448K       14
#define SG_VBITRATE_512K      15
#define SG_VBITRATE_640K       16
#define SG_VBITRATE_768K       17
#define SG_VBITRATE_896K       18
#define SG_VBITRATE_1024K       19
#define SG_VBITRATE_1280K       20
#define SG_VBITRATE_1536K       21
#define SG_VBITRATE_1792K       22
#define SG_VBITRATE_2048K      23
#define SG_VBITRATE_3072K       24
#define SG_VBITRATE_4096K       25
#define SG_VBITRATE_8192K       26

// 码率控制类型
#define SG_VBITRATETYPE_VBR     0 // 变码率
#define SG_VBITRATETYPE_CBR     1 // 定码率

// 码流类型
#define SG_VSTREAMTYPE_MAIN     0 // 主码流
#define SG_VSTREAMTYPE_SUB      1 // 子码流

// 录像计划
#define  SG_RECORDPLAN_USE      1  // 启用录像计划
#define  SG_RECORDPLAN_UNUSE    2  // 禁用录像计划

// OSD最大长度
#define  SG_MAX_OSDLEN          44 // osd最长长度
#endif //SGSDK_CONSTANT_H                                                              
                                                              
                                                              
                                                              
                                                              
                                                              
