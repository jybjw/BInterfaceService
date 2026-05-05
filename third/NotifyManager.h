#ifndef __NOTIFY_MANAGER_H__
#define __NOTIFY_MANAGER_H__
#include <list>
#include <string>
#include "XThread.h"
#include "XCritical.h"
#include "XLog.h"
#include "SipDefine.h"
#include "SipWrapper.h"
#define UPVAPI	__stdcall

class XThreadEX:public XThread
{
public:
	XThreadEX()
	{

	}
	~XThreadEX()
	{

	}
	void Entry()
	{

	}

};


class UVPUUID
{
public:
	unsigned long Get() 
	{
		m_Critical.Lock();
		if (m_iRequestId > 0x100000)
		{
			m_iRequestId = 0x10000;
		}
		++m_iRequestId;
		m_Critical.UnLock();
		return m_iRequestId;
	}

private:
	XCritical m_Critical;
	unsigned long m_iRequestId;

public:
	UVPUUID()
	{
		m_iRequestId = 0x10000;
	}
	~UVPUUID()
	{

	}
};

struct NotifyMsg
{
	std::string sMessage;
	int         nRetryCount;
	TSIPMessage *pMessage;
	NotifyMsg()
	{
		nRetryCount = -1;
		pMessage = NULL;
	}
};

class NotifyManager{
public:
	static NotifyManager* Instance();
	static void Destory();
	void Start();
	void Stop();

	static unsigned UPVAPI Run(void* pParam);
	void addSendMessage(TSIPMessage *pMessage, const std::string& sMessage, int nRetryCount);
	void notifyExecResult(int nRequestId, int nError);
	//注册失败时 需清除notify队列 chris20140612
	void ClearNotifyQueue();

private:
	NotifyManager();
	virtual ~NotifyManager();
	void Work();
	bool getSendMessage(NotifyMsg& notifyMsg);
    bool sendMessage(const NotifyMsg& notifyMsg);
	void waitForExecResult();

private:
	static	 NotifyManager* m_pInstance; 	
	XThreadEX          m_NotifyThread;
	xbase::XCritical        m_MsgLock;
	HANDLE                  m_hEvent;
	std::list<NotifyMsg>  m_UnSendMsg;
	int                     m_nRequestId;
	int                     m_nResult;
	//LogTag m_logger;	
};
extern UVPUUID uuid;
#endif