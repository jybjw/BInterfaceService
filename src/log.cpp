#include "log.h"
#include <QDateTime>


void CLog::PopMsg(QString &smsg)
{
	m_mutex.lock();
	if (!m_queueList.isEmpty())
	{
		smsg = m_queueList.dequeue();
	}
	m_mutex.unlock();
}


void CLog::Print(char* szMessage,...)
{
	m_mutex.lock();
	memset(m_szMessage, 0, 2048);
	va_list vp;
	va_start(vp,szMessage);
	vsnprintf(m_szMessage, 2047, szMessage, vp);
	QString smsg = QString("\n")+QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss |") + QString(m_szMessage)+QString("\n");
	m_queueList.enqueue(smsg);
	va_end(vp);
	m_mutex.unlock();
}