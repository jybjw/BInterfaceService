

#ifndef SGPLAYER_DECLARE_H
#define SGPLAYER_DECLARE_H

#include "SGPlayer_Struct.h"
#include "SGPlayer_CallBack.h"
#include <map>
using namespace std;
//-----------------------------------------------------------------------------
//     接口定义
//-----------------------------------------------------------------------------
/// ::IFC_GetLastError 原型定义
typedef int (__stdcall* IFC_GetLastError) (HANDLE hHandle);

/// ::IFC_Initialize 原型定义
typedef BOOL (__stdcall* IFC_Initialize) ();

/// ::IFC_Uninitialize 原型定义
typedef void (__stdcall* IFC_Uninitialize) ();

/// ::IFC_GetPluginInfo 原型定义
typedef BOOL( __stdcall* IFC_GetPluginInfo) (TPluginInfo *pInfo);

/// ::IFC_GetFileHeaderLen 原型定义
typedef int ( __stdcall* IFC_GetFileHeaderLen) (LPCTSTR lpszLocalFileName);

//-----------------------------------------------------------------------------
//     句柄操作定义
//-----------------------------------------------------------------------------
/// ::IFC_CreateHandle 原型定义
typedef HANDLE ( __stdcall* IFC_CreateHandle)();

/// ::IFC_DestoryHandle 原型定义
typedef BOOL ( __stdcall* IFC_DestroyHandle)(HANDLE hHandle);

//-----------------------------------------------------------------------------
//     数据流解码方式定义
//-----------------------------------------------------------------------------

/// ::IFC_StreamOpen 原型定义
typedef BOOL (__stdcall* IFC_StreamOpen) (HANDLE hHandle, char *pData, int nLen, int nStreamType, long nReserved1);

/// ::IFC_Play 原型定义
typedef BOOL (__stdcall* IFC_Play) (HANDLE hHandle, HWND hWnd);

/// ::IFC_SetDecCallback 原型定义
typedef BOOL (__stdcall* IFC_SetDecCallBack) (HANDLE hHandle, DecCBFun pfDecCBFun, DWORD dwUser);

/// ::IFC_SetDrawCallback 原型定义
typedef BOOL (__stdcall* IFC_SetDrawCallBack) (HANDLE hHandle, DrawCBFun pfDrawCBFun, DWORD dwUser);

/// ::IFC_SetSourceBufCallBack 原型定义
typedef BOOL (__stdcall* IFC_SetSourceBufCallBack) (HANDLE hHandle, 
                                                   DWORD dwThreShold,
                                                   SourceBufCBFun pfSourceBufCBFun, 
                                                   DWORD dwUser, 
                                                   void *pReserved);

/// ::IFC_SetFileIndexCallBack 原型定义
typedef HANDLE (__stdcall* IFC_SetFileIndexCallBack)(LPCTSTR lpszFileName, 
                                                     FileIndexCBFun pfFileIndexCBFun, 
                                                     DWORD dwUser);

/// ::IFC_StopFileIndex 原型定义
typedef HANDLE (__stdcall* IFC_StopFileIndex)(HANDLE hIndexHandle);

/// ::IFC_StreamSetPlayBuffer 原型定义
typedef BOOL (__stdcall* IFC_StreamSetPlayBuffer) ( HANDLE hHandle,  int nBufferLen);

/// ::IFC_StreamInputData 原型定义
typedef BOOL (__stdcall* IFC_StreamInputData) (HANDLE hHandle, TStreamDataParams* pStreamInData);

/// ::IFC_StreamResetBuffer 原型定义
typedef BOOL (__stdcall* IFC_StreamResetBuffer) (HANDLE hHandle);

/// ::IFC_StreamRefreshPlay 原型定义
typedef BOOL (__stdcall* IFC_StreamRefreshPlay) ( HANDLE hHandle);

/// ::IFC_Pause 原型定义
typedef BOOL (__stdcall* IFC_Pause) (HANDLE hHandle, BOOL bPause);

/// ::IFC_Fast 原型定义
typedef BOOL (__stdcall* IFC_Fast) (HANDLE hHandle);

/// ::IFC_Slow 原型定义
typedef BOOL (__stdcall* IFC_Slow) (HANDLE hHandle);

/// ::IFC_SoundOpen 原型定义
typedef BOOL (__stdcall* IFC_SoundOpen) (HANDLE hHandle , int nSoundPlayType);

/// ::IFC_SoundClose 原型定义
typedef BOOL (__stdcall* IFC_SoundClose) (HANDLE hHandle);

/// ::IFC_SetVolume 原型定义
typedef BOOL (__stdcall* IFC_SetVolume) (HANDLE hHandle, DWORD dwVolume);

/// ::IFC_StreamClose 原型定义
typedef BOOL (__stdcall* IFC_StreamClose) ( HANDLE hHandle);

//-----------------------------------------------------------------------------
//     文件解码方式定义
//-----------------------------------------------------------------------------

/// ::IFC_FileOpen 原型定义
typedef BOOL (__stdcall* IFC_FileOpen) (HANDLE hHandle, LPCTSTR lpszFileName);

/// ::IFC_FileClose 原型定义
typedef BOOL (__stdcall* IFC_FileClose) (HANDLE hHandle);

/// ::IFC_Stop 原型定义
typedef BOOL (__stdcall* IFC_Stop) (HANDLE hHandle);

/// ::IFC_PlayCapturePic 原型定义
typedef BOOL (__stdcall* IFC_PlayCapturePic) (HANDLE hHandle, int nPicType, int nPicQuality, LPCTSTR lpszPicFileName);

/// ::IFC_PlayRefresh 原型定义
typedef BOOL (__stdcall* IFC_PlayRefresh) (HANDLE hHandle);

/// ::IFC_Pause 原型定义
typedef BOOL (__stdcall* IFC_Pause) (HANDLE hHandle,BOOL bPause);

/// ::IFC_FastBack 原型定义
typedef BOOL (__stdcall* IFC_FastBack) (HANDLE hHandle);

/// ::IFC_SlowBack 原型定义
typedef BOOL (__stdcall* IFC_SlowBack) (HANDLE hHandle);

/// ::IFC_Step 原型定义
typedef BOOL (__stdcall* IFC_Step) (HANDLE hHandle);

/// ::IFC_StepBack 原型定义
typedef BOOL (__stdcall* IFC_StepBack) (HANDLE hHandle);

/// ::IFC_SetPos 原型定义
typedef BOOL (__stdcall* IFC_SetPos) (HANDLE hHandle, float fRealPos);

/// ::IFC_GetPos 原型定义
typedef BOOL (__stdcall* IFC_GetPos) (HANDLE hHandle, float *pfRealPos);

/// ::IFC_GetTotalTime 原型定义
typedef BOOL (__stdcall* IFC_GetTotalTime) (HANDLE hHandle, DWORD *pdwFileTime);

/// ::IFC_GetPlayedTime 原型定义
typedef BOOL (__stdcall* IFC_GetPlayedTime) (HANDLE hHandle, DWORD *pdwPlayedTime);

/// ::IFC_GetTotalFrames 原型定义
typedef BOOL (__stdcall* IFC_GetTotalFrames) (HANDLE hHandle, DWORD *pdwTotalFrames);

/// ::IFC_GetFramePosition 原型定义
typedef BOOL (__stdcall* IFC_GetFramePosition) (HANDLE hHandle, DWORD dwFrameNo, DWORD *pdwPosition);

/// ::IFC_GetPlayedFrames 原型定义
typedef BOOL (__stdcall* IFC_GetPlayedFrames) (HANDLE hHandle, DWORD *pdwPlayedFrames);

/// ::IFC_SetVideoParams 原型定义
typedef BOOL (__stdcall* IFC_SetVideoParams)(HANDLE hHandle, TVideoParams* pVideoParams, BOOL bDefault);

/// ::IFC_GetVideoParams 原型定义
typedef BOOL (__stdcall* IFC_GetVideoParams)(HANDLE hHandle, TVideoParams* pVideoParams);

/// ::IFC_SetVideoWindows 原型定义
typedef BOOL (__stdcall* IFC_SetVideoWindows)(HANDLE hHandle, HWND hWnd, RECT* pstDisplayRect, BOOL bEnable);

/// IFC 函数指针结构体
typedef struct _st_IFC_Function_Ptr
{
          IFC_GetLastError               GetLastError             ;
          IFC_Initialize                 Initialize               ;
          IFC_Uninitialize               Uninitialize             ;
          IFC_GetPluginInfo              GetPluginInfo            ;
          IFC_GetFileHeaderLen           GetFileHeaderLen         ;
          IFC_CreateHandle               CreateHandle             ;
          IFC_DestroyHandle              DestroyHandle            ;
          IFC_StreamOpen                 StreamOpen               ;
          IFC_Play                       Play                     ;
          IFC_SetDecCallBack             SetDecCallBack           ;
          IFC_SetDrawCallBack            SetDrawCallBack          ;
          IFC_SetSourceBufCallBack       SetSourceBufCallBack     ;
          IFC_SetFileIndexCallBack       SetFileIndexCallBack     ;
          IFC_StopFileIndex              StopFileIndex            ;
          IFC_StreamSetPlayBuffer        StreamSetPlayBuffer      ;
          IFC_StreamInputData            StreamInputData          ;
          IFC_StreamResetBuffer          StreamResetBuffer        ;
          IFC_StreamRefreshPlay          StreamRefreshPlay        ;
          IFC_Pause                      Pause                    ;
          IFC_Fast                       Fast                     ;
          IFC_Slow                       Slow                     ;
          IFC_SoundOpen                  SoundOpen                ;
          IFC_SoundClose                 SoundClose               ;
          IFC_SetVolume                  SetVolume                ;
          IFC_StreamClose                StreamClose              ;
          IFC_FileOpen                   FileOpen                 ;
          IFC_FileClose                  FileClose                ;
          IFC_Stop                       Stop                     ;
          IFC_PlayCapturePic             PlayCapturePic           ;
          IFC_PlayRefresh                PlayRefresh              ;
          IFC_FastBack                   FastBack                 ;
          IFC_SlowBack                   SlowBack                 ;
          IFC_Step                       Step                     ;
          IFC_StepBack                   StepBack                 ;
          IFC_SetPos                     SetPos                   ;
          IFC_GetPos                     GetPos                   ;
          IFC_GetTotalTime               GetTotalTime             ;
          IFC_GetPlayedTime              GetPlayedTime            ;
          IFC_GetTotalFrames             GetTotalFrames           ;
          IFC_GetFramePosition           GetFramePosition         ;
          IFC_GetPlayedFrames            GetPlayedFrames          ;
          IFC_SetVideoParams             SetVideoParams           ;
          IFC_GetVideoParams             GetVideoParams           ;
          IFC_SetVideoWindows            SetVideoWindows          ;
}st_IFC_Function_Ptr;

typedef map<int, st_IFC_Function_Ptr> TmapAVDeCode;//解码库容器类型定义

extern TmapAVDeCode g_AvIFC;

extern void IFC_GetAllSymbol(HMODULE handle,int code);


#endif //SGPLAYER_DECLARE_H
