#include "stdafx.h"
#include "SGPlayer_Declare.h"

///IFC全局函数指针结构体
//st_IFC_Function_Ptr g_IFC;
TmapAVDeCode g_AvIFC;
/*!
  \brief 获取函数地址
  \param handle 动态库句柄
*/
void IFC_GetAllSymbol(HMODULE handle,int code)
{
	  st_IFC_Function_Ptr g_IFC;

      g_IFC.GetLastError                = (::IFC_GetLastError               )::GetProcAddress(handle,"IFC_GetLastError");        
      g_IFC.Initialize                  = (::IFC_Initialize                 )::GetProcAddress(handle,"IFC_Initialize");
      g_IFC.Uninitialize                = (::IFC_Uninitialize               )::GetProcAddress(handle,"IFC_Uninitialize");
      g_IFC.GetPluginInfo               = (::IFC_GetPluginInfo              )::GetProcAddress(handle,"IFC_GetPluginInfo");
      g_IFC.GetFileHeaderLen            = (::IFC_GetFileHeaderLen           )::GetProcAddress(handle,"IFC_GetFileHeaderLen");
      g_IFC.CreateHandle                = (::IFC_CreateHandle               )::GetProcAddress(handle,"IFC_CreateHandle");
      g_IFC.DestroyHandle               = (::IFC_DestroyHandle              )::GetProcAddress(handle,"IFC_DestroyHandle");
      g_IFC.StreamOpen                  = (::IFC_StreamOpen                 )::GetProcAddress(handle,"IFC_StreamOpen");
      g_IFC.Play                        = (::IFC_Play                       )::GetProcAddress(handle,"IFC_Play");
      g_IFC.SetDecCallBack              = (::IFC_SetDecCallBack             )::GetProcAddress(handle,"IFC_SetDecCallBack");
      g_IFC.SetDrawCallBack             = (::IFC_SetDrawCallBack            )::GetProcAddress(handle,"IFC_SetDrawCallBack");
      g_IFC.SetSourceBufCallBack        = (::IFC_SetSourceBufCallBack       )::GetProcAddress(handle,"IFC_SetSourceBufCallBack");
      g_IFC.SetFileIndexCallBack        = (::IFC_SetFileIndexCallBack       )::GetProcAddress(handle,"IFC_SetFileIndexCallBack");
      g_IFC.StopFileIndex               = (::IFC_StopFileIndex              )::GetProcAddress(handle,"IFC_StopFileIndex");
      g_IFC.StreamSetPlayBuffer         = (::IFC_StreamSetPlayBuffer        )::GetProcAddress(handle,"IFC_StreamSetPlayBuffer");
      g_IFC.StreamInputData             = (::IFC_StreamInputData            )::GetProcAddress(handle,"IFC_StreamInputData");
      g_IFC.StreamResetBuffer           = (::IFC_StreamResetBuffer          )::GetProcAddress(handle,"IFC_StreamResetBuffer");
      g_IFC.StreamRefreshPlay           = (::IFC_StreamRefreshPlay          )::GetProcAddress(handle,"IFC_StreamRefreshPlay");
      g_IFC.Pause                       = (::IFC_Pause                      )::GetProcAddress(handle,"IFC_Pause");
      g_IFC.Fast                        = (::IFC_Fast                       )::GetProcAddress(handle,"IFC_Fast");
      g_IFC.Slow                        = (::IFC_Slow                       )::GetProcAddress(handle,"IFC_Slow");
      g_IFC.SoundOpen                   = (::IFC_SoundOpen                  )::GetProcAddress(handle,"IFC_SoundOpen");
      g_IFC.SoundClose                  = (::IFC_SoundClose                 )::GetProcAddress(handle,"IFC_SoundClose");
      g_IFC.SetVolume                   = (::IFC_SetVolume                  )::GetProcAddress(handle,"IFC_SetVolume");
      g_IFC.StreamClose                 = (::IFC_StreamClose                )::GetProcAddress(handle,"IFC_StreamClose");
      g_IFC.FileOpen                    = (::IFC_FileOpen                   )::GetProcAddress(handle,"IFC_FileOpen");
      g_IFC.FileClose                   = (::IFC_FileClose                  )::GetProcAddress(handle,"IFC_FileClose");
      g_IFC.Stop                        = (::IFC_Stop                       )::GetProcAddress(handle,"IFC_Stop");
      g_IFC.PlayCapturePic              = (::IFC_PlayCapturePic             )::GetProcAddress(handle,"IFC_PlayCapturePic");
      g_IFC.PlayRefresh                 = (::IFC_PlayRefresh                )::GetProcAddress(handle,"IFC_PlayRefresh");
      g_IFC.FastBack                    = (::IFC_FastBack                   )::GetProcAddress(handle,"IFC_FastBack");
      g_IFC.SlowBack                    = (::IFC_SlowBack                   )::GetProcAddress(handle,"IFC_SlowBack");
      g_IFC.Step                        = (::IFC_Step                       )::GetProcAddress(handle,"IFC_Step");
      g_IFC.StepBack                    = (::IFC_StepBack                   )::GetProcAddress(handle,"IFC_StepBack");
      g_IFC.SetPos                      = (::IFC_SetPos                     )::GetProcAddress(handle,"IFC_SetPos");
      g_IFC.GetPos                      = (::IFC_GetPos                     )::GetProcAddress(handle,"IFC_GetPos");
      g_IFC.GetTotalTime                = (::IFC_GetTotalTime               )::GetProcAddress(handle,"IFC_GetTotalTime");
      g_IFC.GetPlayedTime               = (::IFC_GetPlayedTime              )::GetProcAddress(handle,"IFC_GetPlayedTime");
      g_IFC.GetTotalFrames              = (::IFC_GetTotalFrames             )::GetProcAddress(handle,"IFC_GetTotalFrames");
      g_IFC.GetFramePosition            = (::IFC_GetFramePosition           )::GetProcAddress(handle,"IFC_GetFramePosition");
      g_IFC.GetPlayedFrames             = (::IFC_GetPlayedFrames            )::GetProcAddress(handle,"IFC_GetPlayedFrames");
      g_IFC.SetVideoParams              = (::IFC_SetVideoParams             )::GetProcAddress(handle,"IFC_SetVideoParams");
      g_IFC.GetVideoParams              = (::IFC_GetVideoParams             )::GetProcAddress(handle,"IFC_GetVideoParams");
      g_IFC.SetVideoWindows             = (::IFC_SetVideoWindows            )::GetProcAddress(handle,"IFC_SetVideoWindows");


	  g_AvIFC.insert(TmapAVDeCode::value_type(code,g_IFC));
}
