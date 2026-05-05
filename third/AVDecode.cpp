
#include "stdafx.h"
//#include "SGMonitor.h"
#include "AVDecode.h"
#include <string>
#include <fstream>
#include "log.h"
#include <QApplication>
#ifdef WIN32
#include <direct.h>
#define GetCurrentDir _getcwd
#define CreateDir     _mkdir
#else
#include <unistd.h>
#define GetCurrentDir getcwd
#define CreateDir     mkdir
#endif

extern TmapAVDeCode g_AvIFC;

AVDecode CAvDecodeInstance::m_decoder;

BOOL IsExsitDecodeTag(int decodeTag)
{
	TmapAVDeCode::iterator it = g_AvIFC.find(decodeTag);
	if(it == g_AvIFC.end())
	{
		return false;
	}
	return true;
}

//int AVDecode::ReadCFG(int StoreFileElement[])
//{
//	string s = "",t = "";
//	int i = 0,count = 0;
//	ifstream inf;
//	inf.open("AVCFG.dat");
//	while(getline(inf,s))
//	{
//		/*if(atoi(s.c_str()) == 0) 
//			continue;*/
//		t = admin.Trim(s);
//		unsigned int j = 0;
//		for(j = 0;j<t.size();j++)
//		{
//			if(t[j]>=0x30 && t[j]<=0x39)
//				continue;
//			else
//				break;
//		}
//		if(j<t.size())
//			continue;
//		/*if(t[0] == '0')
//			t.erase(0,1);*/
//		if(atoi(s.c_str())>=100 && atoi(s.c_str())<=999)
//		{
//			StoreFileElement[i] = atoi(s.c_str());
//	        i++;
//	        count++;
//		}
//	}
//	inf.close();
//	return count;
//} 

bool AVDecode::GetAVDecodePath(string &sPath)
{
	WIN32_FIND_DATA data;
	memset(&data, 0, sizeof(data));
	HANDLE hFind = INVALID_HANDLE_VALUE;

	bool	bFind = false;
	// ±éÀúÄ¿Â¼path
	char sTemp[256] = {0};
	string sStr;

	do 
	{
		
		GetSystemWindowsDirectory(sTemp, 256);

		sStr = string(sTemp) + string("\\System32\\AVDecode\\*");

		CLog::GetInstance()->Print("find lib ::%s\r\n",sStr.c_str());
		hFind = FindFirstFile(sStr.c_str(), &data);
		if (hFind == INVALID_HANDLE_VALUE) 
		{
			break;
		} 

		do 
		{
			if (!(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
			{
				continue;
			}

			if (strncmp(data.cFileName, "AVDecode_", strlen("AVDecode_")) != 0)
			{
				continue;
			}

			bFind = true;  
			sPath = string(sTemp) + string("\\System32\\AVDecode\\AVDecode_");
			break;
		} while (FindNextFile(hFind, &data));

		FindClose(hFind);
	} while (0);
	
	if (!bFind)
	{
		do 
		{
			memset(sTemp, 0, 256);
			GetSystemWow64Directory(sTemp, 256);
			sStr = string(sTemp) + string("\\AVDecode\\*");
			CLog::GetInstance()->Print("find lib ::%s\r\n",sStr.c_str());
			hFind = FindFirstFile(sStr.c_str(), &data);
			if (hFind == INVALID_HANDLE_VALUE) 
			{
				break;
			} 

			do 
			{
				if (!(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
				{
					continue;
				}

				if (strncmp(data.cFileName, "AVDecode_", strlen("AVDecode_")) != 0)
				{
					continue;
				}

				bFind = true;  
				sPath = string(sTemp) + string("\\AVDecode\\AVDecode_");
				break;
			} while (FindNextFile(hFind, &data));

			FindClose(hFind);
		} while (0);
	}
	

	return bFind;
}

bool AVDecode::LoadAVDecode(int CodeID)
{
	map<int,HMODULE>::iterator pIter = m_hInstAvd.find(CodeID);
	if(pIter != m_hInstAvd.end())
	{
		CLog::GetInstance()->Print("CodeID=%d  load ok\r\n",CodeID);
		return true;
	}
	
	QString sXmlPath = QCoreApplication::applicationDirPath()+QString("/AVDecode/AVDecode_%1").arg(QString::number(CodeID));

	::SetDllDirectory(sXmlPath.toStdString().c_str());
	HMODULE hInst=NULL;

	sXmlPath += QString("/AVDecode_%1.dll").arg(QString::number(CodeID));

    hInst = ::LoadLibrary(sXmlPath.toStdString().c_str());

	int k = ::GetLastError();
    if( hInst != NULL)
    {
        CLog::GetInstance()->Print("AVDecode_%d.dll Load OK\r\n",CodeID);
    }
    else
    {
        CLog::GetInstance()->Print("AVDecode_%d.dll Load Fail\r\n",CodeID);
		return false;
    }
	IFC_GetAllSymbol(hInst,CodeID);

	
	//hInstAvd.insert(TmapAVHInst::value_type(CodeID,hInst));
	//hInstAvd.insert(TmapAVDeCode::value_type(CodeID,hInst));

    if(FALSE == g_AvIFC[CodeID].Initialize())
    {
       // int pos = g_AvIFC[CodeID].GetLastError(0);
		//strcpy(sError,SG_GetErrorString(pos));
       // CLog::GetInstance()->Print(sError);
		FreeLibrary(hInst);
        return false;
    }
	m_hInstAvd[CodeID] = hInst;
	return true;

	/*if(FALSE == admin.pManagePV->m_AVDecode.Initialize(CodeID))
	{
		int pos = admin.pManagePV->m_AVDecode.GetLastError(CodeID,0);
		strcpy(sError,SG_GetErrorString(pos));
        CLog::GetInstance()->Print(sError);
        return;
	}*/
}

//void AVDecode::InitAVD()
//{
//	int StoreFileElement[255],i;
//	int elementTotal = ReadCFG(StoreFileElement);
//	for(i = 0; i<elementTotal; i++)
//	{
//		LoadAVDecode(StoreFileElement[i]);
//	}
//}

int AVDecode::GetLastError(int decodeTag ,HANDLE hHandle)
{
	int ret = 0;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			 return 0;
		}
		if(g_AvIFC[decodeTag].GetLastError == NULL)
		{
			return 0;
		}
		
		ret = g_AvIFC[decodeTag].GetLastError(hHandle);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("GetLastError exception!");
	}
	return ret;
}

BOOL AVDecode::Initialize(int decodeTag)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			 return false;
		}
		if(g_AvIFC[decodeTag].Initialize == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].Initialize();
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("Initialize exception!");
	}
	return ret;
}

void AVDecode::Uninitialize(int decodeTag)
{
	__try{
		if(IsExsitDecodeTag(decodeTag) && g_AvIFC[decodeTag].Uninitialize != NULL)
		{
			g_AvIFC[decodeTag].Uninitialize();
		}
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("Uninitialize exception!");
	}
	return;
}

BOOL AVDecode::GetPluginInfo (int decodeTag,TPluginInfo *pInfo)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			 return false;
		}
		if(g_AvIFC[decodeTag].GetPluginInfo == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].GetPluginInfo(pInfo);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("GetPluginInfo exception!");
	}
	return ret;
}

int AVDecode::GetFileHeaderLen (int decodeTag,LPCTSTR lpszLocalFileName)
{
	int ret = 0;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			 return 0;
		}
		if(g_AvIFC[decodeTag].GetFileHeaderLen == NULL)
		{
			return 0;
		}
		ret = g_AvIFC[decodeTag].GetFileHeaderLen(lpszLocalFileName);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{	
		CLog::GetInstance()->Print("GetFileHeaderLen exception!");
	}
	return ret;
}

HANDLE AVDecode::CreateHandle(int decodeTag)
{
	HANDLE hdl = NULL;
	__try{
		if(IsExsitDecodeTag(decodeTag) && g_AvIFC[decodeTag].CreateHandle != NULL)
		{
			hdl = g_AvIFC[decodeTag].CreateHandle(); 
		}
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{	
		CLog::GetInstance()->Print("CreateHandle exception!");
	}
	return hdl;
}

BOOL AVDecode::DestroyHandle(int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			 return false;
		}
		if(g_AvIFC[decodeTag].DestroyHandle == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].DestroyHandle(hHandle);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("DestoryHandle exception!");
	}
	return ret;
}

BOOL AVDecode::StreamOpen (int decodeTag,HANDLE hHandle, char *pData,int nLen, int nStreamType, long nReserved1)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			 return false;
		}
		if(g_AvIFC[decodeTag].StreamOpen == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].StreamOpen(hHandle,pData,nLen,nStreamType,nReserved1);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("StreamOpen exception!");
	}
	return ret;
}

BOOL AVDecode::Play (int decodeTag,HANDLE hHandle, HWND hWnd)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			 return false;
		}
		if(g_AvIFC[decodeTag].Play == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].Play(hHandle,hWnd);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("Play exception!");
	}
	return ret;
}

BOOL AVDecode::SetDecCallBack(int decodeTag,HANDLE hHandle, DecCBFun pfDecCBFun, DWORD dwUser)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			 return false;
		}
		if(g_AvIFC[decodeTag].SetDecCallBack == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].SetDecCallBack(hHandle,pfDecCBFun,dwUser);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("SetDecCallback exception!");
	}
	return ret;
}

BOOL AVDecode::SetDrawCallBack (int decodeTag,HANDLE hHandle, DrawCBFun pfDrawCBFun, DWORD dwUser)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			 return false;
		}
		if(g_AvIFC[decodeTag].SetDrawCallBack == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].SetDrawCallBack(hHandle,pfDrawCBFun,dwUser);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("SetDrawCallback exception!");
	}
	return ret;
}

BOOL AVDecode::SetSourceBufCallBack (int decodeTag,HANDLE hHandle, DWORD dwThreShold,SourceBufCBFun pfSourceBufCBFun, DWORD dwUser, void *pReserved)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			 return false;
		}
		if(g_AvIFC[decodeTag].SetSourceBufCallBack == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].SetSourceBufCallBack(hHandle,dwThreShold,pfSourceBufCBFun,dwUser,pReserved);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("SetSourceBufCallBack exception!");
	}
	return ret;
}

HANDLE AVDecode::SetFileIndexCallBack(int decodeTag,LPCTSTR lpszFileName, FileIndexCBFun pfFileIndexCBFun, DWORD dwUser)
{
    HANDLE hdl = NULL;
	__try{
		if(IsExsitDecodeTag(decodeTag) && g_AvIFC[decodeTag].SetFileIndexCallBack != NULL)
		{
			hdl =  g_AvIFC[decodeTag].SetFileIndexCallBack(lpszFileName,pfFileIndexCBFun,dwUser);
		}
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("SetFileIndexCallBack exception!");
	}
	return hdl;
}

HANDLE AVDecode::StopFileIndex(int decodeTag,HANDLE hIndexHandle)
{
	HANDLE hdl = NULL;
	__try{
		if(IsExsitDecodeTag(decodeTag) && g_AvIFC[decodeTag].StopFileIndex != NULL)
		{
			hdl = g_AvIFC[decodeTag].StopFileIndex(hIndexHandle); 
		}
		else
		{
			CLog::GetInstance()->Print("AVDecode::StreamSetPlayBuffer decodetag %d is not existed", decodeTag);
		}
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("StopFileIndex exception!");
	}
	return hdl;
}

BOOL AVDecode::StreamSetPlayBuffer(int decodeTag,HANDLE hHandle,  int nBufferLen)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			 CLog::GetInstance()->Print("AVDecode::StreamSetPlayBuffer decodetag %d is not existed", decodeTag);
			 return false;
		}
		if(g_AvIFC[decodeTag].StreamSetPlayBuffer == NULL)
		{
			CLog::GetInstance()->Print("AVDecode::StreamSetPlayBuffer StreamSetPlayBuffer is NULL");
			return false;
		}
		ret = g_AvIFC[decodeTag].StreamSetPlayBuffer(hHandle,nBufferLen);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("StreamSetPlayBuffer exception!");
	}
	return ret;
}

BOOL AVDecode::StreamInputData (int decodeTag,HANDLE hHandle, TStreamDataParams* pStreamInData)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::StreamInputData decodetag %d is not existed", decodeTag);
			return false;
		}
		
		if(g_AvIFC[decodeTag].StreamInputData == NULL)
		{
			CLog::GetInstance()->Print("AVDecode::StreamInputData StreamInputData is NULL");
			return false;
		}
		EnterCriticalSection(&m_ctrlAVDecodeSection);
		ret = g_AvIFC[decodeTag].StreamInputData(hHandle,pStreamInData);
		if (!ret)
		{
			CLog::GetInstance()->Print("AVDecode::StreamInputData StreamInputData Fail");
		}
		else
		{
			CLog::GetInstance()->Print("AVDecode::StreamInputData StreamInputData Success");
		}
		LeaveCriticalSection(&m_ctrlAVDecodeSection);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		LeaveCriticalSection(&m_ctrlAVDecodeSection);
		CLog::GetInstance()->Print("StreamInputData exception!");
	}
	return ret;
}

BOOL AVDecode::StreamResetBuffer (int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
	    	 CLog::GetInstance()->Print("AVDecode::StreamResetBuffer decodetag %d is not existed", decodeTag);
			 return false;
		}
		if(g_AvIFC[decodeTag].StreamResetBuffer == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].StreamResetBuffer(hHandle);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("StreamResetBuffer exception!");
	}
	return ret;

}

BOOL AVDecode::StreamRefreshPlay ( int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::StreamRefreshPlay decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].StreamRefreshPlay == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].StreamRefreshPlay(hHandle);\
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("StreamRefreshPlay exception!");
	}
	return ret;
}

BOOL AVDecode::Pause (int decodeTag,HANDLE hHandle, BOOL bPause)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::Pause decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].Pause == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].Pause(hHandle,bPause);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("Pause exception!");
	}
	return ret;
}

BOOL AVDecode::Fast(int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
             CLog::GetInstance()->Print("AVDecode::Fast decodetag %d is not existed", decodeTag);
			 return false;
		}
		if(g_AvIFC[decodeTag].Fast == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].Fast(hHandle);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("Fast exception!");
	}
	return ret;
}

BOOL AVDecode::Slow(int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
 			 CLog::GetInstance()->Print("AVDecode::Slow decodetag %d is not existed", decodeTag);
			 return false;
		}
		if(g_AvIFC[decodeTag].Slow == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].Slow(hHandle);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("Slow exception!");
	}
	return ret;
}

BOOL AVDecode::SoundOpen(int decodeTag,HANDLE hHandle , int nSoundPlayType)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::SoundOpen decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].SoundOpen == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].SoundOpen(hHandle,nSoundPlayType);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("SoundOpen exception!");
	}
	return ret;
}

BOOL AVDecode::SoundClose (int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::SoundClose decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].SoundClose == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].SoundClose(hHandle);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("SoundClose exception!");
	}
	return ret;
}

 BOOL AVDecode::SetVolume (int decodeTag,HANDLE hHandle, DWORD dwVolume)
 {
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::SetVolume decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].SetVolume == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].SetVolume(hHandle,dwVolume);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("SetVolume exception!");
	}
	return ret;
 }


BOOL AVDecode::StreamClose (int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::StreamClose decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].StreamClose == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].StreamClose(hHandle);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("StreamClose exception!");
	}
	return ret;
}


BOOL AVDecode::FileOpen(int decodeTag,HANDLE hHandle, LPCTSTR lpszFileName)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::FileOpen decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].FileOpen == NULL)
		{
			return false;
		}

		ret = g_AvIFC[decodeTag].FileOpen(hHandle,lpszFileName);

	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("FileOpen exception!");
	}
	return ret;
}

BOOL AVDecode::FileClose(int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::FileClose decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].FileClose == NULL)
		{
			return false;
		}

		ret = g_AvIFC[decodeTag].FileClose(hHandle);

	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("fileclose exception!");
	}
	return ret;
}

BOOL AVDecode::Stop(int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::Stop decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].Stop == NULL)
		{
			return false;
		}

		ret = g_AvIFC[decodeTag].Stop(hHandle);

	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("stop exception!");
	}
	return ret;
}

BOOL AVDecode::PlayCapturePic (int decodeTag,HANDLE hHandle, int nPicType, int nPicQuality, LPCTSTR lpszPicFileName)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::PlayCapturePic decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].PlayCapturePic == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].PlayCapturePic(hHandle,nPicType,nPicQuality,lpszPicFileName);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("PlayCapturePic exception!");
	}
	return ret;
}

BOOL AVDecode::PlayRefresh (int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::PlayRefresh decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].PlayRefresh == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].PlayRefresh(hHandle);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("PlayRefresh exception!");
	}
	return ret;
}

BOOL AVDecode::FastBack(int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::FastBack decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].FastBack == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].FastBack(hHandle);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("FastBack exception!");
	}
	return ret;
}

BOOL AVDecode::SlowBack(int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::SlowBack decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].SlowBack == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].SlowBack(hHandle);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("SlowBack exception!");
	}
	return ret;
}

BOOL AVDecode::Step(int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::Step decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].Step == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].Step(hHandle);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("Step exception!");
	}
	return ret;
}

BOOL AVDecode::StepBack(int decodeTag,HANDLE hHandle)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::StepBack decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].StepBack == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].StepBack(hHandle);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("StepBack exception!");
	}
	return ret;
}


BOOL AVDecode::SetPos(int decodeTag,HANDLE hHandle, float fRealPos)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::SetPos decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].SetPos == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].SetPos(hHandle,fRealPos);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("SetPos exception!");
	}
	return ret;
}

BOOL AVDecode::GetPos(int decodeTag,HANDLE hHandle, float *pfRealPos)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::GetPos decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].GetPos == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].GetPos(hHandle,pfRealPos);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("GetPos exception!");
	}
	return ret;
}

BOOL AVDecode::GetTotalTime(int decodeTag,HANDLE hHandle, DWORD *pdwFileTime)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::GetTotalTime decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].GetTotalTime == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].GetTotalTime(hHandle,pdwFileTime);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("GetTotalTime exception!");
	}
	return ret;
}

BOOL AVDecode::GetPlayedTime (int decodeTag,HANDLE hHandle, DWORD *pdwPlayedTime)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::GetPlayedTime decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].GetPlayedTime == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].GetPlayedTime(hHandle,pdwPlayedTime);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("GetPlayedTime exception!");	
	}
	return ret;
}

BOOL AVDecode::GetTotalFrames (int decodeTag,HANDLE hHandle, DWORD *pdwTotalFrames)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::GetTotalFrames decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].GetTotalFrames == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].GetTotalFrames(hHandle,pdwTotalFrames);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("GetTotalFrames exception!");
	}
	return ret;
}

BOOL AVDecode::GetFramePosition (int decodeTag,HANDLE hHandle, DWORD dwFrameNo, DWORD *pdwPosition)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::GetFramePosition decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].GetFramePosition == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].GetFramePosition(hHandle,dwFrameNo,pdwPosition);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("GetFramePosition exception!");
	}
	return ret;
}

BOOL AVDecode::GetPlayedFrames (int decodeTag,HANDLE hHandle, DWORD *pdwPlayedFrames)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::GetPlayedFrames decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].GetPlayedFrames == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].GetPlayedFrames(hHandle,pdwPlayedFrames);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("GetPlayedFrames exception!");
	}
	return ret;
}

BOOL AVDecode::SetVideoParams(int decodeTag,HANDLE hHandle,TVideoParams* pVideoParams, BOOL bDefault)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::SetVideoParams decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].SetVideoParams == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].SetVideoParams(hHandle,pVideoParams,bDefault);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("SetVideoParams exception!");
	}
	return ret;
}

BOOL AVDecode::GetVideoParams(int decodeTag,HANDLE hHandle, TVideoParams* pVideoParams)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::GetVideoParams decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].GetVideoParams == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].GetVideoParams(hHandle,pVideoParams);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("GetVideoParams exception!");
	}
	return ret;
}

BOOL AVDecode::SetVideoWindows (int decodeTag,HANDLE hHandle, HWND hWnd, RECT* pstDisplayRect,BOOL bEnable)
{
	BOOL ret = FALSE;
	__try{
		if(!IsExsitDecodeTag(decodeTag))
		{
			CLog::GetInstance()->Print("AVDecode::SetVideoWindows decodetag %d is not existed", decodeTag);
			return false;
		}
		if(g_AvIFC[decodeTag].SetVideoWindows == NULL)
		{
			return false;
		}
		ret = g_AvIFC[decodeTag].SetVideoWindows(hHandle,hWnd,pstDisplayRect,bEnable);
	}__except(EXCEPTION_EXECUTE_HANDLER)
	{
		CLog::GetInstance()->Print("SetVideoWindows exception!");
	}
	return ret;
}


