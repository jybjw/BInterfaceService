#pragma  once
#ifndef TASKTHREAD_H
#define TASKTHREAD_H


#include "XThread.h"
#include "XEvent.h"
//---------------------------------------------------------------------------
template<class T>
class  CTaskThreadEx : public XThread
{
public:
	CTaskThreadEx(int number, T *processer = NULL) : m_Processer(processer), m_nThreadNum(number),m_evProcess(true)
	{
		
	}


	~CTaskThreadEx()
	{

	}


    virtual void Entry()
	{
		if (!m_Processer)
			return;
		while (m_bRunning)
		{
			m_Processer->Worker(this);
		}
		m_hThread = NULL;
	}

	void Start()
	{
		m_bRunning = TRUE;
		m_evProcess.Reset();
		XThread::Start();
	}

	void Stop()
	{
		m_bRunning = FALSE;
		m_evProcess.Set();
		for (int i = 0; i < 5; i++)
		{
			if ( m_hThread == NULL )
			{
				break;
			}

			Sleep(60);
		}			
		if (m_hThread != NULL)
		{
			Kill();
		}
	}

	XEvent m_evProcess;
	int  m_nThreadNum;
private:
	bool m_bRunning;
	T *  m_Processer;
};

#endif