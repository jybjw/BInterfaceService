#include "TcpServer.h"
#include <QDebug>
#include <QTcpSocket>
#include "binterfacetesttool.h"
#include <atlstr.h>
#include <time.h>
#include <QTimerEvent>  
#include "DataBase.h"

MyEvent::MyEvent(int data) : QEvent(TYPE)
{
	m_data = data;
}

int MyEvent::data()
{
	return m_data;
}


SocketClientList *CTcpServer::getClientList()
{
	return &ClientList[0];
}


CTcpServer::CTcpServer()
{
	m_nTimerID = startTimer(TIMER_TIMEOUT);

	m_sendToClientRequest = 0;
	m_messageType = 0;
	SelectedDeviceNo = 0;
	ClientLogNum = 0;

	//初始换原始数据
	m_oData = "Tcp Server is Created!";
	for (int i = 0;i < MAX_CLIENT;i++)
		memset(ClientList[i].deviceName, 0, 32);

	//
}

void CTcpServer::incomingConnection(qintptr handle)
{
	qDebug() << "CTcpServer::incomingConnection" << handle;
	ServerHandleThread* pThread = new ServerHandleThread(handle, m_oData,this);
	connect(pThread, &ServerHandleThread::finished, pThread, &ServerHandleThread::deleteLater);
	pThread->start();
}

ServerHandleThread::ServerHandleThread(qintptr handle, const QString& sWriteData, CTcpServer* pCTcpServer)
	:m_sWriteData(sWriteData), m_nHandle(handle), m_pCTcpServer(pCTcpServer)
{

}

void ServerHandleThread::slot_readMessage()
{
	canReadData = true;

}

void ServerHandleThread::run()
{
	//1. 建立与客户端通信的TCP套接字
	QTcpSocket oTcpSocket;
	if (!oTcpSocket.setSocketDescriptor(m_nHandle))
	{
		qDebug() << "oTcpSocket.setSocketDescriptor error";
		return;
	}
	m_pQTcpSocket = &oTcpSocket;
	qDebug() << QString("my object thread id:") << QThread::currentThreadId();
	QString connectionName = QString::number(DWORD(QThread::currentThreadId()));
	CDataBase *pdataBase = new CDataBase(connectionName);
	pdataBase->connDB(m_pCTcpServer->m_connString);
	QSqlQuery query(QSqlDatabase::database(connectionName));

	m_pCTcpServer->MessageCmd.header.magic = ntohl(LZY_MAGIC);
	m_pCTcpServer->MessageCmd.header.protocol = (LZY_PROTOCOL);
	
	bool isAlarmDoor = false, isAlarmIR = false, isAlarmSF6 = false, isAlarmO2 = false, isAlarmO3 = false;
	bool isAlarmWater = false, isAlarmSmog = false;

	//超时检测，超过100没有收到数据，结束线程	
	int timeOut = 100;
	connect(m_pQTcpSocket, SIGNAL(readyRead()), this, SLOT(slot_readMessage()));

	LZY_UPLOAD_Struct ClientData;
	LZY_DATA_Struct *pCmdData;
	time_t t_now;
	int DeviceNo = 0;
	QByteArray buffer;
	QString sql, stationID, even, desc, obj;
	time_t startTime = time(NULL);
	while (timeOut)
	{
		//连接信号槽，发送
		msleep(300);
//		connect(m_pQTcpSocket, SIGNAL(readyRead()), this, SLOT(slot_readMessage()));
		m_pQTcpSocket->waitForReadyRead();
		if (canReadData)
		{
			canReadData = false;

			buffer.clear();
			buffer.squeeze();
			buffer = m_pQTcpSocket->readAll();

			if (!buffer.isEmpty())
			{
				timeOut = 100;

				memcpy((char*)&ClientData, buffer, sizeof(ClientData));
				t_now = time(NULL);

				switch (ClientData.header.messageType)
				{
				case LZY_REQUEST_HEART:
				{
					m_pCTcpServer->ClientList[m_DeviceNo].m_conn_time = t_now;
					m_pCTcpServer->ClientList[m_DeviceNo].m_refresh_time = t_now;
					m_pCTcpServer->ClientList[m_DeviceNo].m_status = 1;

					SocketSendToClient(m_pQTcpSocket, (char)LZY_REPLY_HEART);
					msleep(1000);
					break;
				}
				case LZY_REQUEST_NONE:
				{
					m_pCTcpServer->ClientList[m_DeviceNo].m_status = 0;
					break;
				}
				case LZY_REQUEST_LOGIN:
				{
					bool isLogined = false;
					for (DeviceNo = 0; DeviceNo < MAX_CLIENT; DeviceNo++)
					{
						if (strcmp((char *)m_pCTcpServer->ClientList[DeviceNo].deviceName, (char *)ClientData.header.deviceName) == 0)
						{	//设备已存在
							isLogined = true;
							break;
						}
					}
					if (!isLogined)
					{
						DeviceNo = m_pCTcpServer->ClientLogNum++;
					}
					m_DeviceNo = DeviceNo;

					m_pCTcpServer->ClientList[m_DeviceNo].m_status = 1;

					m_pCTcpServer->ClientList[m_DeviceNo].oTcpSocket = m_pQTcpSocket;
					m_pCTcpServer->ClientList[m_DeviceNo].ClientIP = m_pQTcpSocket->peerAddress().toString();
					memcpy(m_pCTcpServer->ClientList[m_DeviceNo].deviceName, ClientData.header.deviceName, 32);
					m_pCTcpServer->ClientList[m_DeviceNo].m_conn_time = t_now;
					m_pCTcpServer->ClientList[m_DeviceNo].m_refresh_time = t_now;
					m_pCTcpServer->ClientList[m_DeviceNo].m_status = 1;
					if (isLogined)
					{
						m_pCTcpServer->ClientList[m_DeviceNo].m_first = false;
					}
					else
					{
						m_pCTcpServer->ClientList[m_DeviceNo].m_first = true;
					}
					QApplication::postEvent(m_pCTcpServer->m_parent, new MyEvent(m_DeviceNo));
					SocketSendToClient(m_pQTcpSocket, (char)LZY_REPLY_LOGIN);

					stationID = (char*)m_pCTcpServer->ClientList[m_DeviceNo].deviceName;
					stationID = stationID.simplified();

					even = QString::fromUtf8(QStringLiteral("通信").toUtf8().data());
					desc = QString::fromUtf8(QStringLiteral("终端登录成功！").toUtf8().data());
					obj = QString::fromUtf8(QStringLiteral("设备").toUtf8().data());
					sql = "insert into logdata ([stationID],[even],[description],[object],[writetime]) \
									values('" + stationID + " ','" + even + "','" + desc + "','" + obj + "',getdate())";
					query.clear();
					query.prepare(sql);
					query.exec();

					msleep(1000);
					break;
				}
				case LZY_REPLY_READ:
				{
					m_pCTcpServer->ClientList[m_DeviceNo].m_status = 1;

					memcpy(m_pCTcpServer->ClientList[m_DeviceNo].buf, (char *)&ClientData.info, sizeof(ClientData.info));
					m_pCTcpServer->ClientList[m_DeviceNo].m_byte = sizeof(ClientData.info);
					pCmdData = (LZY_DATA_Struct *)m_pCTcpServer->ClientList[m_DeviceNo].buf;
					stationID = (char*)m_pCTcpServer->ClientList[m_DeviceNo].deviceName;
					stationID = stationID.simplified();

					time_t stopTime = time(NULL);
					long elapsed = stopTime - startTime;
					if (elapsed >= 3600)
					{
						qDebug() << "QTime.currentTime =" << elapsed << "s";
						startTime = stopTime;
						sql = QString().sprintf("\
									insert into statudata (stationID,humi,temp,sf6,O2,O3,writeTime,flag) values ('") + stationID;
						sql += QString().sprintf("',%d,%d,%d,%d,%d,getdate(),1)",
							pCmdData->envhumids[0], pCmdData->envtempes[0], pCmdData->envSf6gas, pCmdData->envOxygen, pCmdData->envOzones[0]);
						query.clear();
						query.prepare(sql);
						query.exec();
					}

					if (pCmdData->alarmDoor)
					{
						if (isAlarmDoor == false)
						{
							isAlarmDoor = true;
							even = QString::fromUtf8(QStringLiteral("报警").toUtf8().data());
							desc = QString::fromUtf8(QStringLiteral("门禁没有正常开启或正常关闭！").toUtf8().data());
							obj = QString::fromUtf8(QStringLiteral("门禁设备").toUtf8().data());
							sql = "insert into logdata ([stationID],[even],[description],[object],[writetime]) \
									values('" + stationID + " ','" + even + "','" + desc + "','" + obj + "',getdate())";
							query.clear();
							query.prepare(sql);
							query.exec();
						}
					}
					else isAlarmDoor = false;

					if (pCmdData->alarmIrin)
					{
						if (isAlarmIR == false)
						{
							isAlarmIR = true;
							even = QStringLiteral("报警");
							desc = QStringLiteral("室内有生物移动迹象！");
							obj = QStringLiteral("红外传感器");
							sql = "insert into logdata ([stationID],[even],[description],[object],[writetime]) \
									values('" + stationID+" ','"+even+"','"+desc+"','"+obj+"',getdate())";
							query.clear();
							query.prepare(sql);
							query.exec();
						}
					}
					else isAlarmIR = false;

					if (pCmdData->alarmOxygen)
					{
						if (isAlarmO2 == false)
						{
							isAlarmO2 = true;
							even = QString::fromUtf8(QStringLiteral("报警").toUtf8().data());
							desc = QString::fromUtf8(QStringLiteral("室内氧气含量低！").toUtf8().data());
							obj = QString::fromUtf8(QStringLiteral("氧传感器").toUtf8().data());
							sql = "insert into logdata ([stationID],[even],[description],[object],[writetime]) \
									values('" + stationID + " ','" + even + "','" + desc + "','" + obj + "',getdate())";
							query.clear();
							query.prepare(sql);
							query.exec();
						}
					}
					else isAlarmO2 = false;

					if (pCmdData->alarmOzone)
					{
						if (isAlarmO3 == false)
						{
							isAlarmO3 = true;
							even = QString::fromUtf8(QStringLiteral("报警").toUtf8().data());
							desc = QString::fromUtf8(QStringLiteral("室内臭氧含量超标！").toUtf8().data());
							obj = QString::fromUtf8(QStringLiteral("臭氧传感器").toUtf8().data());
							sql = "insert into logdata ([stationID],[even],[description],[object],[writetime]) \
									values('" + stationID + " ','" + even + "','" + desc + "','" + obj + "',getdate())";
							query.clear();
							query.prepare(sql);
							query.exec();
						}
					}
					else isAlarmO3 = false;

					if (pCmdData->alarmSf6gas)
					{
						if (isAlarmSF6 == false)
						{
							isAlarmSF6 = true;
							even = QString::fromUtf8(QStringLiteral("报警").toUtf8().data());
							desc = QString::fromUtf8(QStringLiteral("室内六氟化硫气体超标！").toUtf8().data());
							obj = QString::fromUtf8(QStringLiteral("六氟化硫传感器").toUtf8().data());
							sql = "insert into logdata ([stationID],[even],[description],[object],[writetime]) \
									values('" + stationID + " ','" + even + "','" + desc + "','" + obj + "',getdate())";
							query.clear();
							query.prepare(sql);
							query.exec();
						}
					}
					else isAlarmSF6 = false;

					if (pCmdData->alarmSmog)
					{
						if (isAlarmSmog == false)
						{
							isAlarmSmog = true;
							even = QString::fromUtf8(QStringLiteral("报警").toUtf8().data());
							desc = QString::fromUtf8(QStringLiteral("室内烟雾浓度超标！").toUtf8().data());
							obj = QString::fromUtf8(QStringLiteral("烟雾传感器").toUtf8().data());
							sql = "insert into logdata ([stationID],[even],[description],[object],[writetime]) \
									values('" + stationID + " ','" + even + "','" + desc + "','" + obj + "',getdate())";
							query.clear();
							query.prepare(sql);
							query.exec();
						}
					}
					else isAlarmSmog = false;

					if (pCmdData->alarmWater)
					{
						if (isAlarmWater == false)
						{
							isAlarmWater = true;
							even = QString::fromUtf8(QStringLiteral("报警").toUtf8().data());
							desc = QString::fromUtf8(QStringLiteral("室内水位超过警戒值！").toUtf8().data());
							obj = QString::fromUtf8(QStringLiteral("水位传感器").toUtf8().data());
							sql = "insert into logdata ([stationID],[even],[description],[object],[writetime]) \
									values('" + stationID + " ','" + even + "','" + desc + "','" + obj + "',getdate())";
							query.clear();
							query.prepare(sql);
							query.exec();
						}
					}
					else isAlarmWater = false;

					if (m_DeviceNo == m_pCTcpServer->SelectedDeviceNo)
					{
						m_pCTcpServer->ClientList[m_DeviceNo].m_first = false;
						QApplication::postEvent(m_pCTcpServer->m_parent, new MyEvent(m_DeviceNo));
					}
					break;
				}
				default:
				{
					break;
				}
				}
			}
		}
		msleep(100);
		timeOut--;
		if ((m_pCTcpServer->m_sendToClientRequest) && (m_DeviceNo == m_pCTcpServer->SelectedDeviceNo))
		{
			//如果是对本设备的控制请求，则发送控制数据
			SocketSendToClient(m_pQTcpSocket, m_pCTcpServer->m_messageType);
			m_pCTcpServer->m_sendToClientRequest = 0;
		}
		else {
			sleep(1);
			//发送设备取数据请求
			SocketSendToClient(m_pQTcpSocket, (char)LZY_REQUEST_READ);
		}
	}
	pdataBase->closeDB();
	delete pdataBase;
	m_pQTcpSocket->disconnectFromHost();
	m_pQTcpSocket->waitForDisconnected();
	m_pCTcpServer->ClientList[m_DeviceNo].m_status = 0;
	QApplication::postEvent(m_pCTcpServer->m_parent, new MyEvent(m_DeviceNo));
}


void ServerHandleThread::SocketSendToClient(QTcpSocket *oTcpSocket, char msgType)
{
	QByteArray sendData;

	m_pCTcpServer->MessageCmd.header.magic = ntohl(LZY_MAGIC);
	m_pCTcpServer->MessageCmd.header.protocol = (LZY_PROTOCOL);
	m_pCTcpServer->MessageCmd.header.messageType = (msgType);
	sendData.append((char*)&m_pCTcpServer->MessageCmd, sizeof(m_pCTcpServer->MessageCmd));
	oTcpSocket->write(sendData);
	oTcpSocket->flush();
}


void CTcpServer::timerEvent(QTimerEvent *event)
{
	QByteArray sendData;

	if (event->timerId() == m_nTimerID)
	{
		for (int DeviceNo = 0; DeviceNo < ClientLogNum; DeviceNo++)
		{
			if (ClientList[DeviceNo].m_status)
			{	//设备在线

			}
		}
	}
}

void CTcpServer::handleTimeout()
{
	qDebug() << "Enter timeout processing function\n";
	killTimer(m_nTimerID);
}



void CTcpServer::on_pushButton_clicked(BYTE cmdType, BYTE optType)
{
	MessageCmd.cmd.cmdType = cmdType;
	switch (cmdType)
	{
	case LZY_CTRL_CMD_CTRLMODE:	//控制模式
		MessageCmd.cmd.sysmodeCtrl=optType;
		break;

	case LZY_CTRL_CMD_AIR_STATU: //空调控制
		MessageCmd.cmd.aircdtCtrl = optType;
		break;

	case LZY_CTRL_CMD_DEHUMI:	//除湿机控制，发脉冲开关信号
		MessageCmd.cmd.dehumiCtrl = optType;
		break;

	case LZY_CTRL_CMD_DOOR:		//门禁控制，
		MessageCmd.cmd.doorgdCtrl = optType;
		break;

	case LZY_CTRL_CMD_VENFAN:	//风机组控制
		MessageCmd.cmd.fanoutCtrl = optType;
		break;

	case LZY_CTRL_CMD_LIGHT:		//灯光组控制
		MessageCmd.cmd.lightsCtrl = optType;
		break;

	case LZY_CTRL_CMD_WTPUMP:		//水泵控制
		MessageCmd.cmd.wtpumpCtrl = optType;
		break;
	}

	m_messageType = (byte)LZY_REQUEST_CRTL;
	m_sendToClientRequest = 1;
}