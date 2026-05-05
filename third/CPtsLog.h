#ifndef __CPTS_LOG_H__
#define __CPTS_LOG_H__
#include <stdio.h>  
#include <stdarg.h>
#include <string>

using namespace std;

#define CONSOLE			 1
#define LOG_FILE	     2
#define CONSOLE_FILE	 3
#define UDP				 4
#define CONSOLE_UDP		 5
#define FILE_UDP		 6
#define CONSOLE_FILE_UDP 7

#define LOG         PtsLog::Instance() 
//#define LOG_PRINT   PtsLog::Instance()->PrintLog

//#define m_logger.Error PtsLog::Instance()->Error	     	
#define LOG_WARN  PtsLog::Instance()->Warn

#define LOG_INFO  PtsLog::Instance()->Info		
 
class PtsLog
{
private:
	PtsLog(){
		m_Handle = -1;
	}
	~PtsLog();
private:
	static PtsLog* m_pPtsLog;
private:
	class Garba{
		~Garba()
		{
			if(m_pPtsLog)
			{
				delete m_pPtsLog;
				m_pPtsLog = NULL;
			}
		}
	};
public:
	static PtsLog* Instance();
	static void Destory();
	bool InitLog(char* szFileName);
	bool UnInitLog();
//  void PrintLog(char* szMessage,...);

	void SetLogHoldDays(int nHoldDays);		
	void Error(char* szMessage,...);	     	
	void Warn(char* szMessage,...);	
	void Info(char* szMessage,...);		
private:
	void PrintLog(int nLevel ,char* szMessage);
	int   m_Handle;     //ÈÕÖ¾¾ä±ú
};


class LogTag
{
public:
	LogTag(const std::string& szTag);
   ~LogTag();
   void SetTag(char* szMessage,...);
   void Error(char* szMessage,...);	     	
   void Warn(char* szMessage,...);	
   void Info(char* szMessage,...);		
private:
	std::string  m_sTraceInfo;
};

#endif //__CPTS_LOG_H__
