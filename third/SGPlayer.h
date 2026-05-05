

#include "SGPlayer_Struct.h"
#include "SGPlayer_CallBack.h"
#ifndef SGPLAYER_H
#define SGPLAYER_H
//namespace SG{

#ifdef SGPLAYER_EXPORTS
/// dll export define
#define SG_SDK_API  extern "C"__declspec(dllexport)
#else
/// dll import define
#define SG_SDK_API  extern "C"__declspec(dllimport)
#endif

//-----------------------------------------------------------------------------
//     接口定义
//-----------------------------------------------------------------------------
/*!
  \brief 获取错误信息
         执行某接口函数失败后调用本函数获取错误信息，若其它接口函数执行无错误，则返回空字符串。
  \param hHandle 解码句柄
  \return 错误代码
  \ingroup 音视频编解码接口技术规范系统类接口
*/
SG_SDK_API int __stdcall IFC_GetLastError(HANDLE hHandle);

/*!
  \brief SDK初始化函数，SDK加载后最先调用
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范系统类接口
*/
SG_SDK_API BOOL __stdcall IFC_Initialize();

/*!
  \brief SDK反初始化函数,在SDK卸载前调用，用于释放SDK加载的所有资源
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范系统类接口
*/
SG_SDK_API void __stdcall IFC_Uninitialize();

/*!
  \brief 获取SDK信息
  \param pInfo SDK信息指针,空间由调用者负责申请
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范系统类接口
*/
SG_SDK_API BOOL __stdcall IFC_GetPluginInfo (TPluginInfo *pInfo);

/*!
  \brief 获取指定文件的首部长度
  \param lpszLocalFileName 文件名称
  \return 文件首部长度
  \ingroup 音视频编解码接口技术规范系统类接口
*/
SG_SDK_API int __stdcall IFC_GetFileHeaderLen (LPCTSTR lpszLocalFileName);

//-----------------------------------------------------------------------------
//     句柄操作定义
//-----------------------------------------------------------------------------
/*!
  \brief 创建播放句柄
  \return -1 则创建失败
  \ingroup 音视频编解码接口技术规范句柄操作接口
*/
SG_SDK_API HANDLE __stdcall IFC_CreateHandle();

/*!
  \brief 销毁播放句柄
  \param hHandle ::IFC_CreateHandle 有效的返回值
  \return TRUE 成功 FALSE 失败
  \ingroup 音视频编解码接口技术规范句柄操作接口
*/
SG_SDK_API BOOL __stdcall IFC_DestroyHandle(HANDLE hHandle);

//-----------------------------------------------------------------------------
//     数据流解码方式定义
//-----------------------------------------------------------------------------

/*!
  \brief 打开流模式播放缓冲
  \param hHandle ::IFC_CreateHandle 有效的返回值
  \param nStreamType ：播放类型（ ::IFC_PLAY_REAL , ::IFC_PLAY_HISTORY ）
  \param pData 打开流时，表示SDP中的sprop-parameter-sets数据；
  \param nLen pData长度
  \param nReserved1 保留值
  \return TRUE：执行成功则返回播放句柄，否则返回-1，通过 IFC_GetLastError 函数可以获得具体错误
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_StreamOpen (HANDLE hHandle, 
                                          char *pData, 
                                          int nLen, 
                                          int nStreamType, 
                                          long nReserved1);


/*!
  \brief 关闭和销毁流播放缓冲区
  \param hHandle 播放句柄,请在调用后继续调用 ::IFC_DestoryHandle 释放
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_StreamClose ( HANDLE hHandle);

/*!
  \brief 设置视频播放缓冲区大小
  \param hHandle 播放句柄
  \param nBufferLen 缓冲区大小
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_StreamSetPlayBuffer( HANDLE hHandle,  int nBufferLen);

/*!
  \brief 向流模式播放缓冲区中加入接收的实时数据
  \param hHandle 播放句柄
  \param pStreamInData 实时视频数据参数
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_StreamInputData (HANDLE hHandle, 
                                               TStreamDataParams* pStreamInData);

/*!
  \brief 复位流模式播放数据缓冲区
  \param hHandle 播放句柄
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_StreamResetBuffer (HANDLE hHandle);

/*!
  \brief 向流模式刷新播放窗口
  \param hHandle 播放句柄
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_StreamRefreshPlay ( HANDLE hHandle);

//-----------------------------------------------------------------------------
//     文件解码方式定义
//-----------------------------------------------------------------------------

/*!
  \brief 打开本地录像文件
  \param hHandle ::IFC_CreateHandle 有效的返回值
  \param lpszFileName 录像文件名(全路径名)
  \return 执行成功返回TRUE，否则为FALSE
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_FileOpen(HANDLE hHandle, LPCTSTR lpszFileName);

/*!
  \brief 关闭已打开的本地录像文件
  \param hHandle 录像播放句柄
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_FileClose(HANDLE hHandle);

/*!
  \brief 设置文件播放位置
  \param hHandle 播放句柄
  \param fRealPos 相对播放位置（0.0～1.0）
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_SetPos(HANDLE hHandle, float fRealPos);

/*!
  \brief 获得文件播放位置
  \param hHandle 播放句柄
  \param pfRealPos 相对播放位置指针 0-1.0
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_GetPos(HANDLE hHandle, float *pfRealPos);

/*!
  \brief 获取文件总的播放时间
  \param hHandle 播放句柄
  \param pdwFileTime 文件总的播放时间（单位：秒）指针
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_GetTotalTime(HANDLE hHandle, DWORD *pdwFileTime);

/*!
  \brief 获取录像文件总的帧数
  \param hHandle 播放句柄
  \param pdwTotalFrames 获取文件总的播放帧数指针
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_GetTotalFrames (HANDLE hHandle, DWORD *pdwTotalFrames);

/*!
  \brief 获取指定帧在录像文件中的位置信息
  \param hHandle 播放句柄
  \param dwFrameNo 帧编号
  \param pdwPosition 指定帧的文件位置 此处应该是 TFileIndexParams 结构体指针
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_GetFramePosition (HANDLE hHandle, DWORD dwFrameNo, DWORD *pdwPosition);

/*!
  \brief 在流模式播放时暂停或恢复
  \param hHandle 播放句柄
  \param bPause 是否暂停，TRUE表示暂停，FALSE表示继续
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_Pause (HANDLE hHandle, BOOL bPause);

/*!
  \brief 在文件模式播放时暂停或恢复
  \param hHandle 播放句柄
  \param bPause 是否暂停，TRUE表示暂停，FALSE表示继续
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_Pause(HANDLE hHandle,BOOL bPause);

/*!
  \brief 快速后退播放，每调用一次速度加快一倍
  \param hHandle 播放句柄
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_FastBack(HANDLE hHandle);

/*!
  \brief 慢速后退播放，每调用一次速度慢一倍
  \param hHandle 播放句柄
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_SlowBack(HANDLE hHandle);

/*!
  \brief 单帧倒播放
  \param hHandle 播放句柄
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_StepBack(HANDLE hHandle);

//-----------------------------------------------------------------------------
//     播放控制
//-----------------------------------------------------------------------------

/*!
  \brief 以流模式播放
  \param hHandle 播放句柄
  \param hWnd 视频播放窗口句柄,为NULL时，仅进行解码
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_Play (HANDLE hHandle, HWND hWnd);

/*!
  \brief 停止播放录像文件
  \param hHandle 录像播放句柄
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_Stop(HANDLE hHandle);

/*!
  \brief 快进播放,每次调用将使当前播放速度加快一倍，最多调用4次
            要恢复正常播放调用 IFC_Play() ,从当前位置开始正常播放
  \param hHandle 播放句柄
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_Fast(HANDLE hHandle);

/*!
  \brief 慢速播放,每次调用将使当前播放速度慢一倍；最多调用4次
            要恢复正常播放调用 IFC_Play() ，从当前位置开始正常播放
  \param hHandle 播放句柄
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_Slow(HANDLE hHandle);

/*!
  \brief 单帧播放
  \param hHandle 播放句柄
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_Step(HANDLE hHandle);

//-----------------------------------------------------------------------------
//     获取已播放信息
//-----------------------------------------------------------------------------
/*!
  \brief 获取录像文件当前播放时间
  \param hHandle 播放句柄
  \param pdwPlayedTime 录像文件当前播放时间（单位：秒）指针
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_GetPlayedTime (HANDLE hHandle, DWORD *pdwPlayedTime);

/*!
  \brief 获取录像文件当前播放帧数
  \param hHandle 播放句柄
  \param pdwPlayedFrames 当前播放的帧数指针
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_GetPlayedFrames (HANDLE hHandle, DWORD *pdwPlayedFrames);

//-----------------------------------------------------------------------------
//     音频控制
//-----------------------------------------------------------------------------
/*!
  \brief 视频播放时打开声音
  \param hHandle 播放句柄
  \param nSoundPlayType 声音打开类型（ ::IFC_OPEN_SOUND_EXCLUSIVE , ::IFC_OPEN_SOUND_SHARE ）
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_SoundOpen(HANDLE hHandle , int nSoundPlayType);

/*!
  \brief 停止播放声音
  \param hHandle 播放句柄
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_SoundClose (HANDLE hHandle);

/*!
  \brief 设置声音音量
  \param hHandle 播放句柄
  \param dwVolume 音量 0-100
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_SetVolume (HANDLE hHandle, DWORD dwVolume);

//-----------------------------------------------------------------------------
//     视频参数控制
//-----------------------------------------------------------------------------
/*!
  \brief 设置回放时的图像参数
  \param hHandle 播放句柄
  \param pVideoParams TVideoParams 结构指针
  \param bDefault 若为TRUE，则设置为默认参数（此时亮度等值无效）
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范系统类接口
*/
SG_SDK_API BOOL __stdcall IFC_SetVideoParams(HANDLE hHandle,
                                             TVideoParams* pVideoParams, 
                                             BOOL bDefault);

/*!
  \brief 获取回放时的图像参数
  \param hHandle 播放句柄
  \param pnBrightness亮度指针
  \param pnContrast 对比度指针
  \param pnSaturation 饱和度指针
  \param pnHue 色度指针
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范系统类接口
*/
SG_SDK_API BOOL __stdcall IFC_GetVideoParams(HANDLE hHandle, 
                                             TVideoParams* pVideoParams);

//-----------------------------------------------------------------------------
//     视频显示窗口设置
//-----------------------------------------------------------------------------
/*!
  \brief 设置窗口显示视频的区域
  \param hHandle 播放句柄
  \param hWnd 窗口句柄
  \param pstDisplayRect 视频画面需要被显示的区域，NULL 代表全部显示
  \param bEnable TRUE（显示视频），FALSE（销毁视频）
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范系统类接口
*/
SG_SDK_API BOOL __stdcall IFC_SetVideoWindows (HANDLE hHandle, 
                                               HWND hWnd, 
                                               RECT* pstDisplayRect, 
                                               BOOL bEnable);

//-----------------------------------------------------------------------------
//     手动抓图
//-----------------------------------------------------------------------------
/*!
  \brief 回放时抓取图片，文件类型为bmp 或jpg
  \param hHandle 录像播放句柄
  \param nPicType 图片类型 （0：BMP图片，1：JPG图片）
  \param nPicQuality 图片质量
  \param lpszPicFileName 图片保存文件名（全路径名）
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_PlayCapturePic (HANDLE hHandle, 
                                              int nPicType, 
                                              int nPicQuality,  
                                              LPCTSTR lpszPicFileName);

//-----------------------------------------------------------------------------
//     注册回调函数
//-----------------------------------------------------------------------------
/*!
  \brief 设置解码回调函数，处理解码后的音频视频数据
  \param hHandle 播放句柄
  \param pfDecCBFun 回调函数指针
  \param dwUser 用户数据
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_SetDecCallBack (HANDLE hHandle, DecCBFun pfDecCBFun, DWORD dwUser);

/*!
  \brief 设置画图回调函数,用户可自定义画图
  \param hHandle 播放句柄
  \param pfDrawCBFun 回调函数指针
  \param dwUser 用户数据
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范数据流解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_SetDrawCallback (HANDLE hHandle, 
                                                     DrawCBFun pfDrawCBFun, 
                                                     DWORD dwUser);

/*!
  \brief 设置源缓冲区阀值和剩余数据小于等于阀值时的回调函数。
  \param hHandle ::IFC_CreateHandle 有效返回值
  \param dwThreShold 阀值（单位：KB）
  \param pfSourceBufCBFun 回调函数
  \param dwUser 用户数据
  \param pReserved 保留参数
  \return 文件索引句柄 NULL则表示失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_SetSourceBufCallBack(HANDLE hHandle, 
                                                   DWORD dwThreShold,
                                                   SourceBufCBFun pfSourceBufCBFun, 
                                                   DWORD dwUser, 
                                                   void *pReserved);

/*!
  \brief 设置建立文件索引回调函数。
  \param hHandle 录像播放句柄
  \param pfFileIndexCBFun 文件索引回调函数
  \param dwUser 用户数据
  \return 文件索引句柄 NULL则表示失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API HANDLE __stdcall IFC_SetFileIndexCallBack(LPCTSTR lpszFileName, 
                                                     FileIndexCBFun pfFileIndexCBFun, 
                                                     DWORD dwUser);

/*!
  \brief 停止文件索引回调函数。
  \param hIndexHandle IFC_SetFileIndexCallBack 返回的句柄
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_StopFileIndex(HANDLE hIndexHandle);

//------------------------------------------------------------------------------------
/*!
  \brief 刷新显示播放窗口,回放时需要刷新显示窗口时调用。
  \param hHandle 录像播放句柄
  \return TRUE：执行成功/ FALSE：执行失败
  \ingroup 音视频编解码接口技术规范文件方式解码方式接口
*/
SG_SDK_API BOOL __stdcall IFC_PlayRefresh (HANDLE hHandle);

//} //end namespace SG
#endif //SGPLAYER_H
