
#ifndef ___AVDECODE_H
#define ___AVDECODE_H

#include "SGPlayer_Declare.h"
#include "SGPlayer_Struct.h"
#include "SGPlayer_CallBack.h"
#include <map>
using namespace std;
//#include "SGPlayer_Error.h"


class AVDecode 
{
public:
	AVDecode(void)
	{
		InitializeCriticalSection(&m_ctrlAVDecodeSection);
		m_hInstAvd.clear();

	};

	~AVDecode(void)
	{
		map<int,HMODULE>::iterator pIter = m_hInstAvd.begin();
		for(;pIter!=m_hInstAvd.end(); pIter++)
		{
			FreeLibrary(pIter->second);
		}
		m_hInstAvd.clear();
	};
public:
	map<int,HMODULE> m_hInstAvd;
public:
	//int ReadCFG(int StoreFileElement[]);
	bool LoadAVDecode(int CodeID);

	bool GetAVDecodePath(string &sPath);
	//void InitAVD();
public:
	int  GetLastError(int decodeTag,HANDLE hHandle);
	BOOL  Initialize(int decodeTag);
	void  Uninitialize(int decodeTag);
	BOOL  GetPluginInfo (int decodeTag,TPluginInfo *pInfo);
	int  GetFileHeaderLen (int decodeTag,LPCTSTR lpszLocalFileName);
	HANDLE  CreateHandle(int decodeTag);
	BOOL  DestroyHandle(int decodeTag,HANDLE hHandle);
	BOOL  StreamOpen (int decodeTag,HANDLE hHandle, 
                                          char *pData, 
                                          int nLen, 
                                          int nStreamType, 
                                          long nReserved1);
	BOOL  Play (int decodeTag,HANDLE hHandle, HWND hWnd);
	BOOL  SetDecCallBack(int decodeTag,HANDLE hHandle, DecCBFun pfDecCBFun, DWORD dwUser);
	BOOL  SetDrawCallBack (int decodeTag,HANDLE hHandle, DrawCBFun pfDrawCBFun, DWORD dwUser);
	BOOL  SetSourceBufCallBack (int decodeTag,HANDLE hHandle, 
                                                   DWORD dwThreShold,
                                                   SourceBufCBFun pfSourceBufCBFun, 
                                                   DWORD dwUser, 
                                                   void *pReserved);
	HANDLE SetFileIndexCallBack(int decodeTag,LPCTSTR lpszFileName, 
                                                     FileIndexCBFun pfFileIndexCBFun, 
                                                     DWORD dwUser);
	HANDLE StopFileIndex(int decodeTag,HANDLE hIndexHandle);
	BOOL  StreamSetPlayBuffer(int decodeTag,HANDLE hHandle,  int nBufferLen);
	BOOL  StreamInputData (int decodeTag,HANDLE hHandle, 
                                               TStreamDataParams* pStreamInData);
	BOOL  StreamResetBuffer (int decodeTag,HANDLE hHandle);
	BOOL  StreamRefreshPlay ( int decodeTag,HANDLE hHandle);
	BOOL  Pause (int decodeTag,HANDLE hHandle, BOOL bPause);
	BOOL  Fast(int decodeTag,HANDLE hHandle);
    BOOL  Slow(int decodeTag,HANDLE hHandle);
	BOOL  SoundOpen(int decodeTag,HANDLE hHandle , int nSoundPlayType);
	BOOL  SoundClose (int decodeTag,HANDLE hHandle);
    BOOL  SetVolume (int decodeTag,HANDLE hHandle, DWORD dwVolume);
	BOOL  StreamClose (int decodeTag,HANDLE hHandle);
	BOOL  FileOpen(int decodeTag,HANDLE hHandle, LPCTSTR lpszFileName);
	BOOL  FileClose(int decodeTag,HANDLE hHandle);
	BOOL  Stop(int decodeTag,HANDLE hHandle);
	BOOL  PlayCapturePic (int decodeTag,HANDLE hHandle, int nPicType, int nPicQuality, LPCTSTR lpszPicFileName);
	BOOL  PlayRefresh (int decodeTag,HANDLE hHandle);
    BOOL  FastBack(int decodeTag,HANDLE hHandle);
	BOOL  SlowBack(int decodeTag,HANDLE hHandle);
    BOOL  Step(int decodeTag,HANDLE hHandle);
    BOOL  StepBack(int decodeTag,HANDLE hHandle);
	BOOL  SetPos(int decodeTag,HANDLE hHandle, float fRealPos);
	BOOL  GetPos(int decodeTag,HANDLE hHandle, float *pfRealPos);
	BOOL  GetTotalTime(int decodeTag,HANDLE hHandle, DWORD *pdwFileTime);
    BOOL  GetPlayedTime (int decodeTag,HANDLE hHandle, DWORD *pdwPlayedTime);
	BOOL  GetTotalFrames (int decodeTag,HANDLE hHandle, DWORD *pdwTotalFrames);
	BOOL  GetFramePosition (int decodeTag,HANDLE hHandle, DWORD dwFrameNo, DWORD *pdwPosition);
	
	
	BOOL  GetPlayedFrames (int decodeTag,HANDLE hHandle, DWORD *pdwPlayedFrames);
	BOOL  SetVideoParams(int decodeTag,HANDLE hHandle,
                                             TVideoParams* pVideoParams, 
                                             BOOL bDefault);
	BOOL  GetVideoParams(int decodeTag,HANDLE hHandle, 
                                             TVideoParams* pVideoParams);
	BOOL  SetVideoWindows (int decodeTag,HANDLE hHandle, 
                                               HWND hWnd, 
                                               RECT* pstDisplayRect, 
                                               BOOL bEnable);

private:
	CRITICAL_SECTION m_ctrlAVDecodeSection;
};


class CAvDecodeInstance
{
public:
	CAvDecodeInstance()
	{
	}
	~CAvDecodeInstance()
	{
	}
	static AVDecode* GetDecoderInstance()
	{
		return &m_decoder;
	}
public:
	static AVDecode m_decoder;
};

#endif