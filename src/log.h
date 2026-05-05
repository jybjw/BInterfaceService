#pragma  once
#include <QObject>
#include <QString>
#include <QMutex>
#include <QQueue>

//#define NEW_ONE 

class CLog 
{
public:
	static CLog* GetInstance()
	{
		static CLog __instance;
		return &__instance;
	}

	void PopMsg(QString &smsg);

	void Print(char* szMessage,...);
private:
	CLog(){}
	~CLog(){}
	
	QMutex		m_mutex;
	char		m_szMessage[2048];
	QQueue<QString>	m_queueList;
};