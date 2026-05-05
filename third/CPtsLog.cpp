#include <stdio.h>
#include "stdafx.h"
#include "CPtsLog.h"
#include "LogExport.h"

#define MAX_CPLOG_LINE 65536

//-------------------------------------------------
PtsLog* PtsLog::m_pPtsLog = NULL; //单实例

PtsLog::~PtsLog()
{
	UnInitLog();
}

//单列
PtsLog* PtsLog::Instance()
{
	if(m_pPtsLog == NULL)
	{
		m_pPtsLog = new PtsLog();
	}
	return m_pPtsLog;
}
void PtsLog::Destory()
{
	if(m_pPtsLog)
		delete m_pPtsLog;
	m_pPtsLog = NULL;
}

//----------------------------------------
//初始化日志
bool PtsLog::InitLog(char* szFileName)
{
	bool bRet = true;
	FILE *pFile = fopen(szFileName, "r+");
	if(pFile)
	{
		fclose(pFile);
	}
	else
	{
		printf("No such log config file %s\r\n", szFileName);
		return false;
	}

	bRet = Log_Initialize();
	std::string sFileName = szFileName;
	size_t nPos = sFileName.rfind("/");
	if(nPos == std::string::npos)
	{
		//文件名
	}
	else
	{
		sFileName = sFileName.substr(nPos+1);
	}
	if(bRet)
	{
		m_Handle = Log_Open(szFileName);
	}
	else
	{
		bRet = false;
	}
	return bRet;
}

//-----------------------------------------------------
//设置日志保持时间
void PtsLog::SetLogHoldDays(int nHoldDays)
{
	if (NULL == m_Handle)
	{
		printf("文件没有初始化成功！");
		return;
	}

	TLogParam tempParam;
	Log_GetParam(m_Handle, &tempParam);

	tempParam.iLogFileLiveDay = nHoldDays;
	Log_SetParam(m_Handle, &tempParam);
}


//-----------------------------------------------------
//反初始化日志
bool PtsLog::UnInitLog()
{
	if(m_Handle >= 0)
	{
		Log_Close(m_Handle);
		m_Handle = -1;
	}
	return Log_Uninitialize();
}
//-----------------------------------------------------
//打印日志
void PtsLog::PrintLog(int nLevel, char* szMessage)
{
	char szMsg[MAX_CPLOG_LINE] = {0};
#ifdef WIN32
	DWORD tid = GetCurrentThreadId();
#else
	pthread_t stid = pthread_self();
	DWORD tid = stid;
#endif
	char szBuf[10] = {0};
	_snprintf(szBuf, 10,"[T-%d]", tid);
	std::string strMsg = szBuf;
	strMsg+=szMessage;

	if(m_Handle < 0)
	{
		printf("%s\r\n", strMsg.c_str());
		return;
	}
	Log_Print(m_Handle, nLevel, (char*)strMsg.c_str());
}


void PtsLog::Error(char* szMessage,...)
{
	char szMsg[MAX_CPLOG_LINE] = {0};
	if(strlen(szMessage) > MAX_CPLOG_LINE - 256)
	{
		strncpy(szMsg, szMessage, MAX_CPLOG_LINE - 256);
		szMsg[MAX_CPLOG_LINE - 256] = '\0';
		PrintLog(1, szMsg);
		return;
	}
	va_list vp;
	va_start(vp,szMessage);
	vsnprintf(szMsg, MAX_CPLOG_LINE, szMessage, vp);
	PrintLog(1, szMsg);
	va_end(vp);

}
void PtsLog::Warn(char* szMessage,...)
{
	char szMsg[MAX_CPLOG_LINE] = {0};
	if(strlen(szMessage) > MAX_CPLOG_LINE - 256)
	{
		strncpy(szMsg, szMessage, MAX_CPLOG_LINE - 256);
		szMsg[MAX_CPLOG_LINE - 256] = '\0';
		PrintLog(2, szMsg);
		return;
	}
	va_list vp;
	va_start(vp,szMessage);
	vsnprintf(szMsg, MAX_CPLOG_LINE, szMessage, vp);
	PrintLog(2, szMsg);
	va_end(vp);

}

void PtsLog::Info(char* szMessage,...)
{
	char szMsg[MAX_CPLOG_LINE] = {0};
	if(strlen(szMessage) > MAX_CPLOG_LINE - 256)
	{
		strncpy(szMsg, szMessage, MAX_CPLOG_LINE - 256);
		szMsg[MAX_CPLOG_LINE - 256] = '\0';
		PrintLog(2, szMsg);
		return;
	}

	va_list vp;
	va_start(vp,szMessage);
	vsnprintf(szMsg, MAX_CPLOG_LINE, szMessage, vp);
	PrintLog(3, szMsg);
	va_end(vp);

}


//-----------------------------------------------------------------/

LogTag::LogTag(const std::string& szTag)
{
	m_sTraceInfo = szTag;
}
LogTag::~LogTag()
{
}
void LogTag::SetTag(char* szMessage,...)
{
	va_list vp;
	va_start(vp,szMessage);
	char szMsg[MAX_CPLOG_LINE] = {0};
	vsnprintf(szMsg, MAX_CPLOG_LINE, szMessage, vp);
	m_sTraceInfo = szMsg;
	va_end(vp);
}
void LogTag::Error(char* szMessage,...)
{
	va_list vp;
	va_start(vp,szMessage);
	char szMsg[MAX_CPLOG_LINE] = {0};
	vsnprintf(szMsg, MAX_CPLOG_LINE, szMessage, vp);
	PtsLog::Instance()->Error("[%s]: %s", m_sTraceInfo.c_str() ,szMsg);
	va_end(vp);
}
void LogTag::Warn(char* szMessage,...)
{
	va_list vp;
	va_start(vp,szMessage);
	char szMsg[MAX_CPLOG_LINE] = {0};
	vsnprintf(szMsg, MAX_CPLOG_LINE, szMessage, vp);
	PtsLog::Instance()->Warn("[%s]: %s", m_sTraceInfo.c_str() ,szMsg);
	va_end(vp);
}
void LogTag::Info(char* szMessage,...)
{
	va_list vp;
	va_start(vp,szMessage);
	char szMsg[MAX_CPLOG_LINE] = {0};
    
	vsnprintf(szMsg, MAX_CPLOG_LINE, szMessage, vp);
	PtsLog::Instance()->Info("[%s]: %s", m_sTraceInfo.c_str() ,szMsg);
	va_end(vp);
}