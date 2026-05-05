
#ifndef SGPLAYER_CALLBACK_FUN_H
#define SGPLAYER_CALLBACK_FUN_H

///自定义的音视频解码回调函数

typedef void (CALLBACK* DecCBFun)( HANDLE hHandle, 
                                  TDecCallbackParams* pDecCBInfo, 
                                  DWORD dwUser);

///自定义的画图函数
typedef void (CALLBACK* DrawCBFun)(HANDLE hHandle, 
                                   TDrawCallbackParams* pDrawCBInfo, 
                                   DWORD* dwUser);

///自定义的缓冲处理函数
typedef void (CALLBACK * SourceBufCBFun)(HANDLE hHandle, 
                                         DWORD dwBufSize, 
                                         DWORD dwUser,
                                         void*pResvered);

typedef void (CALLBACK * FileIndexCBFun)(TFileIndexParams* pFileIndexCBInfo, 
                                         DWORD dwUser);
#endif //SGPLAYER_CALLBACK_FUN_H