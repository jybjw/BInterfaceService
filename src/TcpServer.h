#pragma once
//
//服务器端-多线程处理客户端连接

#include <QTcpSocket>
#include <QTcpServer>
#include <QThread>
#include <QEvent>
#include <QString>


#include "lzydefine.h"
#include "lzyai.h"

#define MAX_CLIENT 1000
#define MAX_RECEIVE_BUF 1450            //the max data packet length that would be received
#define MAX_DATA_BUF MAX_RECEIVE_BUF-15 //the max data packet length that would be sent

typedef UINT u32t;
typedef UCHAR u8t;
typedef USHORT u16t;
typedef ULONG	u64t;
typedef  unsigned char   uint8;
typedef  unsigned short  uint16;
typedef  unsigned int    uint32;

#define TIMER_TIMEOUT   (5*1000)  

#pragma pack(push, 1)
typedef struct	SOCKET_CLIENT_LIST {
	QTcpSocket		*oTcpSocket;
	QString 		ClientIP;
	BYTE			deviceName[32];;
	u64t			m_conn_time; 			//模块最后一次建立TCP连接的时间
	u64t			m_refresh_time;			//模块最后一次收发数据的时间
	BOOL			m_status;
	BOOL			m_first;
	UINT			m_byte;
	UCHAR			buf[MAX_DATA_BUF];
}SocketClientList;

Q_DECLARE_METATYPE(SocketClientList)
#pragma pack(pop)


class MyEvent : public QEvent
{
	int m_data;
public:
	const static Type TYPE = static_cast<Type>(QEvent::User + 213);
	MyEvent(int data = -1);
	int data();
};


class CTcpServer : public QTcpServer
{
public:
	CTcpServer();
	//This virtual function is called by QTcpServer when a new connection is available. 
	//The socketDescriptor argument is the native socket descriptor for the accepted connection.
	virtual void incomingConnection(qintptr handle);

	virtual void timerEvent(QTimerEvent *event);
	void  handleTimeout();  //超时处理函数  
	void on_pushButton_clicked(BYTE cmdType, BYTE optType);

	LZY_COMMAND_Struct MessageCmd;
	SocketClientList ClientList[MAX_CLIENT];
	SocketClientList *getClientList();

	QWidget* m_parent;
	int		SelectedDeviceNo;
	int		ClientLogNum;

	UCHAR	m_messageType;
	UCHAR	m_sendToClientRequest;
	QString m_connString;

private:
	QString m_oData;
	int m_nTimerID;

};

//处理线程
class ServerHandleThread : public QThread
{
	Q_OBJECT

public:
	ServerHandleThread(qintptr handle, const QString& sWriteData, CTcpServer* pCTcpServer);
	virtual void run();
	void SocketSendToClient(QTcpSocket *oTcpSocket, char msgType);

private:
	qintptr m_nHandle;
	QString m_sWriteData;
	CTcpServer*	m_pCTcpServer;
	QTcpSocket* m_pQTcpSocket;
	int m_DeviceNo;
	bool canReadData;

public slots:

	void slot_readMessage();
};
