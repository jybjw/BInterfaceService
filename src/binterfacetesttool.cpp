#include <QWindow>
#include <QDomDocument>
#include <QDateTime>
#include <QDate>
#include <QApplication>
#include <QDesktopWidget>
#include "binterfacetesttool.h"
#include "log.h"
#include "SGSDK_Constant.h"
#include "AVDecode.h"
#include "dlgalarmtype.h"
#include "TcpServer.h"
#include <QLabel.h>
#include "QtAboutChart.h"

#define LOAD_XML_CONFIG

map<string, stVecResource>		m_mapUacIDDevInfo;
map<string, stVecResource>		m_mapNotifyResource;
static CRealPlay				m_rp;
BInterfaceTestTool				*g_pBTool = NULL;

/*********************************************************************************************/
void BInterfaceTestTool::on_pushButtonAlarm_clicked()
{

	//QSqlQueryModel *model = new QSqlQueryModel(ui.tableViewLogData);
	QString sql = QStringLiteral("select * from logdata where even='报警' and  stationID='") + m_stationID + "'  order by id desc";

	m_model->setQuery(sql, QSqlDatabase::database(m_connectionName));
	m_model->setHeaderData(0, Qt::Horizontal, QStringLiteral("序号"));
	m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("位置"));
	m_model->setHeaderData(2, Qt::Horizontal, QStringLiteral("事件"));
	m_model->setHeaderData(3, Qt::Horizontal, QStringLiteral("描述"));
	m_model->setHeaderData(4, Qt::Horizontal, QStringLiteral("对象"));
	m_model->setHeaderData(5, Qt::Horizontal, QStringLiteral("时间"));
	ui.tableViewLogData->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui.tableViewLogData->setModel(m_model);

}

void BInterfaceTestTool::on_pushButtonCtrl_clicked()
{
	//QSqlQueryModel *model = new QSqlQueryModel(ui.tableViewLogData);

	QString sql = QStringLiteral("select * from logdata where even='控制' and  stationID='") + m_stationID + "'  order by id desc";

	m_model->setQuery(sql, QSqlDatabase::database(m_connectionName));
	m_model->setHeaderData(0, Qt::Horizontal, QStringLiteral("序号"));
	m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("位置"));
	m_model->setHeaderData(2, Qt::Horizontal, QStringLiteral("事件"));
	m_model->setHeaderData(3, Qt::Horizontal, QStringLiteral("描述"));
	m_model->setHeaderData(4, Qt::Horizontal, QStringLiteral("对象"));
	m_model->setHeaderData(5, Qt::Horizontal, QStringLiteral("时间"));
	ui.tableViewLogData->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui.tableViewLogData->setModel(m_model);


}

void BInterfaceTestTool::on_pushButtonComm_clicked()
{
	//QSqlQueryModel *model = new QSqlQueryModel(ui.tableViewLogData);

	QString sql = QStringLiteral("select * from logdata where even='通信' and  stationID='") + m_stationID + "'  order by id desc";

	m_model->setQuery(sql, QSqlDatabase::database(m_connectionName));
	m_model->setHeaderData(0, Qt::Horizontal, QStringLiteral("序号"));
	m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("位置"));
	m_model->setHeaderData(2, Qt::Horizontal, QStringLiteral("事件"));
	m_model->setHeaderData(3, Qt::Horizontal, QStringLiteral("描述"));
	m_model->setHeaderData(4, Qt::Horizontal, QStringLiteral("对象"));
	m_model->setHeaderData(5, Qt::Horizontal, QStringLiteral("时间"));
	ui.tableViewLogData->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui.tableViewLogData->setModel(m_model);

}

void BInterfaceTestTool::on_pushButtonConfig_clicked()
{
}


void BInterfaceTestTool::setConnString(QString sIp, int iPort, QString sDbNm, QString sUserNm, QString sPwd)
{
	QString dsn = QString("Driver={sql server};SERVER=%1;PORT=%2;DATABASE=%3;UID=%4;PWD=%5;")
		.arg(sIp)
		.arg(iPort)
		.arg(sDbNm)
		.arg(sUserNm)
		.arg(sPwd);

	m_ConnString = dsn;
}

bool BInterfaceTestTool::event(QEvent *event)
{
	if (event->type() == MyEvent::TYPE)
	{
		MyEvent* se = dynamic_cast<MyEvent*>(event);
		if (se != NULL)
		{
			//ui.edtEvent->appendPlainText(QString::number(se->data()));
			int index = se->data();
			LZY_DATA_Struct *pCmdData;
			pCmdData=(LZY_DATA_Struct *)m_CTcpServer->ClientList[index].buf;
			updateUI(pCmdData);
			QString stationID = (char*)m_CTcpServer->ClientList[index].deviceName;
			stationID = stationID.simplified();
			if (m_CTcpServer->ClientList[index].m_status)
			{
				if (m_CTcpServer->ClientList[index].m_first)
				{
					//初始化设备树
					//QListWidgetItem *add_item = new QListWidgetItem(ui.listWidgetDevice);
					//add_item->setText(QStringLiteral("江阴站"));
					if (ui.listWidgetDevice->count() == 0)
					{
						m_stationID = stationID;
					}
					ui.listWidgetDevice->setIconSize(QSize(32, 32));
					ui.listWidgetDevice->setViewMode(QListView::ListMode);
					ui.listWidgetDevice->addItem(new QListWidgetItem(QIcon(QObject::tr("./icon/onLine.ico")), stationID));
					//ui.listWidgetDevice->addItem(new QListWidgetItem(QIcon(QObject::tr("./icon/app.ico")), QObject::tr((char*)m_CTcpServer->ClientList[index].deviceName)));
				}
				else {
					QList<QListWidgetItem *> list = ui.listWidgetDevice->findItems(stationID, Qt::MatchExactly);

					if (!list.isEmpty())
					{
						list.at(0)->setIcon(QIcon(QObject::tr("./icon/onLine.ico")));
					}

				}
			}
			else {
				QList<QListWidgetItem *> list = ui.listWidgetDevice->findItems(stationID, Qt::MatchExactly);
				
				if (!list.isEmpty())
				{
					list.at(0)->setIcon(QIcon(QObject::tr("./icon/offLine.ico")));
				}
			}
		}
	}
	return QWidget::event(event);
}


/*左下角list item点击事件 响应函数*/
void BInterfaceTestTool::on_listWidgetDevice_itemClicked(QListWidgetItem *item)
{
	int index = ui.listWidgetDevice->row(item);
	m_CTcpServer->SelectedDeviceNo = index;
	m_stationID = (char*)( m_CTcpServer->ClientList[index].deviceName);
	m_stationID = m_stationID.simplified();
	//setSelectedDeviceNo(index);
	//ui.edtEvent->appendPlainText(QString::number(index));
}

void BInterfaceTestTool::saveLogToDB(QString even, QString desc, QString obj)
{
	connectDB();

	QString sql = "insert into logdata ([stationID],[even],[description],[object],[writetime]) \
									values('" + m_stationID + " ','" + even + "','" + desc + "','" + obj + "',getdate())";
	m_query.clear();
	m_query.prepare(sql);
	m_query.exec();
}

void BInterfaceTestTool::on_pushButtonDoor_clicked()
{
	if(QString::compare(ui.pushButtonDoor->text(), QStringLiteral("打开"))==0)
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_DOOR,1);
	else
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_DOOR, 0);

	QString even = QStringLiteral("控制");
	QString desc = QStringLiteral("控制门禁：") + ui.pushButtonDoor->text();
	QString obj = QStringLiteral("门禁");
	saveLogToDB(even, desc,obj);
}

void BInterfaceTestTool::on_pushButtonLight_clicked()
{
	if (QString::compare(ui.pushButtonLight->text(), QStringLiteral("打开")) == 0)
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_LIGHT, 1);
	else
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_LIGHT, 0);

	QString even = QStringLiteral("控制");
	QString desc = QStringLiteral("控制灯光：") + ui.pushButtonLight->text();
	QString obj = QStringLiteral("灯光");
	saveLogToDB(even, desc, obj);
}

void BInterfaceTestTool::on_pushButtonFan_clicked()
{
	if (QString::compare(ui.pushButtonFan->text(), QStringLiteral("打开")) == 0)
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_VENFAN, 1);
	else
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_VENFAN, 0);

	QString even = QStringLiteral("控制");
	QString desc = QStringLiteral("控制排风扇：") + ui.pushButtonFan->text();
	QString obj = QStringLiteral("排风扇");
	saveLogToDB(even, desc, obj);
}

void BInterfaceTestTool::on_pushButtonAirCdt_clicked()
{
	if (QString::compare(ui.pushButtonAirCdt->text(), QStringLiteral("打开")) == 0)
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_AIR_STATU, 1);
	else
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_AIR_STATU, 0);

	QString even = QStringLiteral("控制");
	QString desc = QStringLiteral("控制空调：") + ui.pushButtonAirCdt->text();
	QString obj = QStringLiteral("空调");
	saveLogToDB(even, desc, obj);
}

void BInterfaceTestTool::on_pushButtonDehumi_clicked()
{
	if (QString::compare(ui.pushButtonDehumi->text(), QStringLiteral("打开")) == 0)
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_DEHUMI, 1);
	else
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_DEHUMI, 0);

	QString even = QStringLiteral("控制");
	QString desc = QStringLiteral("控制除湿器：") + ui.pushButtonDehumi->text();
	QString obj = QStringLiteral("除湿器");
	saveLogToDB(even, desc, obj);
}

void BInterfaceTestTool::on_pushButtonPump_clicked()
{
	if (QString::compare(ui.pushButtonPump->text(), QStringLiteral("打开")) == 0)
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_WTPUMP, 1);
	else
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_WTPUMP, 0);

	QString even = QStringLiteral("控制");
	QString desc = QStringLiteral("控制水泵：") + ui.pushButtonPump->text();
	QString obj = QStringLiteral("水泵");
	saveLogToDB(even, desc, obj);
}

void BInterfaceTestTool::on_pushButtonStatus_clicked()
{
	if (QString::compare(ui.pushButtonStatus->text(), QStringLiteral("自动")) == 0)
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_CTRLMODE, 0);
	else
		m_CTcpServer->on_pushButton_clicked((byte)LZY_CTRL_CMD_CTRLMODE, 1);

	QString even = QStringLiteral("控制");
	QString desc = QStringLiteral("自动控制：") + ui.pushButtonStatus->text();
	QString obj = QStringLiteral("终端");
	saveLogToDB(even, desc, obj);
}


void BInterfaceTestTool::updateUI(LZY_DATA_Struct *pCmdData)
{
	//环境数据
	ui.lineEditHumi1->setText(QString().sprintf("%d.%1d %", pCmdData->envhumids[0] / 10, pCmdData->envhumids[0] % 10));
	ui.lineEditHumi2->setText(QString().sprintf("%d.%1d %", pCmdData->envhumids[1] / 10, pCmdData->envhumids[1] % 10));

	ui.lineEditTemp1->setText(QString().sprintf("%d.%1d ", pCmdData->envtempes[0] / 10, pCmdData->envtempes[0] % 10)+QStringLiteral("℃"));
	ui.lineEditTemp2->setText(QString().sprintf("%d.%1d ", pCmdData->envtempes[1] / 10, pCmdData->envtempes[1] % 10)+QStringLiteral("℃"));
	ui.lineEditWater1->setText(QString().sprintf("%d mm", pCmdData->envWaters[0]));
	ui.lineEditWater2->setText(QString().sprintf("%d mm", pCmdData->envWaters[1]));
	ui.lineEditOzone1->setText(QString().sprintf("%d.%02d ppm", pCmdData->envOzones[0] / 100, pCmdData->envOzones[0] % 100));
	ui.lineEditOzone2->setText(QString().sprintf("%d.%02d ppm", pCmdData->envOzones[1] / 100, pCmdData->envOzones[1] % 100));
	ui.lineEditOxygen->setText(QString().sprintf("%d.%1d %", pCmdData->envOxygen / 10, pCmdData->envOxygen % 10));
	ui.lineEditSF6->setText(QString().sprintf("%d.%2d ppm", pCmdData->envSf6gas / 1000, pCmdData->envSf6gas % 1000));
	
	//报警信息
	if (pCmdData->alarmIrin & 0x01)	ui.lineEditIRS1->setText(QStringLiteral("报警"));
	else	ui.lineEditIRS1->setText(QStringLiteral("正常"));

	if (pCmdData->alarmIrin & 0x02)	ui.lineEditIRS2->setText(QStringLiteral("报警"));
	else	ui.lineEditIRS2->setText(QStringLiteral("正常"));

	if (pCmdData->alarmIrin & 0x04)	ui.lineEditIRS3->setText(QStringLiteral("报警"));
	else	ui.lineEditIRS3->setText(QStringLiteral("正常"));

	if (pCmdData->alarmIrin & 0x08)	ui.lineEditIRS4->setText(QStringLiteral("报警"));
	else	ui.lineEditIRS4->setText(QStringLiteral("正常"));

	if (pCmdData->alarmSmog & 0x01)	ui.lineEditSmog1->setText(QStringLiteral("报警"));
	else	ui.lineEditSmog1->setText(QStringLiteral("正常"));

	if (pCmdData->alarmSmog & 0x02)	ui.lineEditSmog2->setText(QStringLiteral("报警"));
	else	ui.lineEditSmog2->setText(QStringLiteral("正常"));

	if (pCmdData->alarmSmog & 0x04)	ui.lineEditSmog3->setText(QStringLiteral("报警"));
	else	ui.lineEditSmog3->setText(QStringLiteral("正常"));

	if (pCmdData->alarmSmog & 0x08)	ui.lineEditSmog4->setText(QStringLiteral("报警"));
	else	ui.lineEditSmog4->setText(QStringLiteral("正常"));
	
	//状态信息
	if (pCmdData->staDoorgd == 0)
	{
		ui.pushButtonDoor->setText(QStringLiteral("打开"));
		QImage imageDoor("./icon/DoorOff.png");
		ui.labelDoor->setScaledContents(true);
		ui.labelDoor->setPixmap(QPixmap::fromImage(imageDoor));
		ui.labelDoor->show();
	}
	else {
		ui.pushButtonDoor->setText(QStringLiteral("关闭"));	
		QImage imageDoor("./icon/DoorOn.png");
		ui.labelDoor->setScaledContents(true);
		ui.labelDoor->setPixmap(QPixmap::fromImage(imageDoor));
		ui.labelDoor->show();
	}

	if (pCmdData->staLights == 0)
	{
		ui.pushButtonLight->setText(QStringLiteral("打开"));
		QImage imageLight("./icon/LightOff.png");
		ui.labelLight->setScaledContents(true);
		ui.labelLight->setPixmap(QPixmap::fromImage(imageLight));
		ui.labelLight->show();
	}
	else {
		ui.pushButtonLight->setText(QStringLiteral("关闭"));
		QImage imageLight("./icon/LightOn.png");
		ui.labelLight->setScaledContents(true);
		ui.labelLight->setPixmap(QPixmap::fromImage(imageLight));
		ui.labelLight->show();
	}
	if (pCmdData->staVenfan == 0)
	{
		ui.pushButtonFan->setText(QStringLiteral("打开"));
		QImage imageFan("./icon/FanOff.png");
		ui.labelFan->setScaledContents(true);
		ui.labelFan->setPixmap(QPixmap::fromImage(imageFan));
		ui.labelFan->show();
	}
	else {
		ui.pushButtonFan->setText(QStringLiteral("关闭"));
		QImage imageFan("./icon/FanOn.png");
		ui.labelFan->setScaledContents(true);
		ui.labelFan->setPixmap(QPixmap::fromImage(imageFan));
		ui.labelFan->show();
	}
	if (pCmdData->staAirctl == 0)
	{
		ui.pushButtonAirCdt->setText(QStringLiteral("打开"));
		QImage imageAirCdt("./icon/AircdtOff.png");
		ui.labelAirCdt->setScaledContents(true);
		ui.labelAirCdt->setPixmap(QPixmap::fromImage(imageAirCdt));
		ui.labelAirCdt->show();
	}
	else {
		ui.pushButtonAirCdt->setText(QStringLiteral("关闭"));
		QImage imageAirCdt("./icon/AircdtOn.png");
		ui.labelAirCdt->setScaledContents(true);
		ui.labelAirCdt->setPixmap(QPixmap::fromImage(imageAirCdt));
		ui.labelAirCdt->show();
	}
	if (pCmdData->staDehumi == 0)
	{
		ui.pushButtonDehumi->setText(QStringLiteral("打开"));
		QImage imageDehumi("./icon/DehumiOff.png");
		ui.labelDehumi->setScaledContents(true);
		ui.labelDehumi->setPixmap(QPixmap::fromImage(imageDehumi));
		ui.labelDehumi->show();
	}
	else {
		ui.pushButtonDehumi->setText(QStringLiteral("关闭"));
		QImage imageDehumi("./icon/DehumiOn.png");
		ui.labelDehumi->setScaledContents(true);
		ui.labelDehumi->setPixmap(QPixmap::fromImage(imageDehumi));
		ui.labelDehumi->show();
	}
	if (pCmdData->staWtpump == 0)
	{
		ui.pushButtonPump->setText(QStringLiteral("打开"));
		QImage imagePump("./icon/PumpOff.png");
		ui.labelPump->setScaledContents(true);
		ui.labelPump->setPixmap(QPixmap::fromImage(imagePump));
		ui.labelPump->show();
	}
	else {
		ui.pushButtonPump->setText(QStringLiteral("关闭"));
		QImage imagePump("./icon/PumpOn.png");
		ui.labelPump->setScaledContents(true);
		ui.labelPump->setPixmap(QPixmap::fromImage(imagePump));
		ui.labelPump->show();
	}
	if (pCmdData->sysCtrlMode)
	{
		ui.pushButtonStatus->setText(QStringLiteral("自动"));
		ui.pushButtonDoor->setEnabled(false);
		ui.pushButtonLight->setEnabled(false);
		ui.pushButtonFan->setEnabled(false);
		ui.pushButtonAirCdt->setEnabled(false);
		ui.pushButtonDehumi->setEnabled(false);
		ui.pushButtonPump->setEnabled(false);
	}
	else {
		ui.pushButtonStatus->setText(QStringLiteral("手动"));
		ui.pushButtonDoor->setEnabled(true);
		ui.pushButtonLight->setEnabled(true);
		ui.pushButtonFan->setEnabled(true);
		ui.pushButtonAirCdt->setEnabled(true);
		ui.pushButtonDehumi->setEnabled(true);
		ui.pushButtonPump->setEnabled(true);
	}

	int alarm = pCmdData->alarmDoor + pCmdData->alarmIrin + pCmdData->alarmOxygen + pCmdData->alarmOzone +
		pCmdData->alarmSf6gas + pCmdData->alarmSmog + pCmdData->alarmWater;

	QImage imageStatus("./icon/Safe.png");

	if (alarm)
	{
		imageStatus= QImage("./icon/error.png");
	}
	else {
		imageStatus = QImage("./icon/Safe.png");
	}
	ui.labelStatus->setScaledContents(true);
	ui.labelStatus->setPixmap(QPixmap::fromImage(imageStatus));
	ui.labelStatus->show();
}


void BInterfaceTestTool::on_pushButtonServer_clicked()
{
	if (m_CTcpServer == nullptr)
	{
		//1. 建立服务器端套接字
		CTcpServer* m_pTcpServer = new CTcpServer();
		m_CTcpServer = m_pTcpServer;
		m_CTcpServer->m_parent = this;

		//2. 启动服务端
		if (!m_pTcpServer->listen(QHostAddress::Any, 12013))
		{
			qDebug() << "m_pTcpServer->listen() error";
		}
		m_pTcpServer->m_connString = m_ConnString;
	}
}

void BInterfaceTestTool::on_pushButtonDay_clicked()
{
	m_chartDataType = 0;
	showGraphic();
}

void BInterfaceTestTool::on_pushButtonWeek_clicked()
{
	m_chartDataType = 1;
	showGraphic();
}
void BInterfaceTestTool::on_pushButtonMonth_clicked()
{
	m_chartDataType = 2;
	showGraphic();
}

void BInterfaceTestTool::on_pushButtonYear_clicked()
{
	m_chartDataType = 3;
	showGraphic();
}

void BInterfaceTestTool::connectDB()
{
	if (m_connectionName=="")
	{
		QString connectionName = "mainDBconnection";
		CDataBase *pdataBase = new CDataBase(connectionName);
		if (pdataBase->connDB(m_ConnString)==false)
		{
			QMessageBox::warning(nullptr, QStringLiteral("警告"), QStringLiteral("无法连接数据库"));
		}
		QSqlQuery query(QSqlDatabase::database(connectionName));
		m_query = query;
		m_connectionName = connectionName;
	}
}

void BInterfaceTestTool::showGraphic()
{
	connectDB();
	m_query.clear();
	int colStart = 0;
	QString title = QStringLiteral("日数据");
	if (m_chartDataType == 0)
	{
		QString sql;
		if (m_stationID == "")
		{
			sql = "select top 24 year(WriteTime), MONTH(WriteTime), DAY(WriteTime), DATEPART(hour, WriteTime), AVG(humi), AVG(temp), AVG(sf6), AVG(o2),AVG(O3)\
			from statuData where DateDiff(dd,WriteTime,getdate())=0 \
			group by year(WriteTime), MONTH(WriteTime), DAY(WriteTime), DATEPART(hour, WriteTime)";
		}
		else {
			sql = "select top 24 year(WriteTime), MONTH(WriteTime), DAY(WriteTime), DATEPART(hour, WriteTime), AVG(humi), AVG(temp), AVG(sf6), AVG(o2),AVG(O3)\
			from statuData where DateDiff(dd,WriteTime,getdate())=0 and stationID='" + m_stationID + "'\
			group by year(WriteTime), MONTH(WriteTime), DAY(WriteTime), DATEPART(hour, WriteTime)";
		}
		m_query.prepare(sql);
		colStart = 4;
		title = QStringLiteral("日数据");
	}
	if (m_chartDataType == 1)
	{
		QString sql = "select top 7 year(WriteTime), MONTH(WriteTime), DAY(WriteTime), AVG(humi), AVG(temp), AVG(sf6), AVG(o2),AVG(O3)\
						from statuData where DateDiff(dd,WriteTime,getdate())<=7 and stationID='" + m_stationID + "'\
						group by year(WriteTime), MONTH(WriteTime), DAY(WriteTime)";

		m_query.prepare(sql);
		colStart = 3;
		title = QStringLiteral("周数据");
	}
	if (m_chartDataType == 2)
	{
		QString sql = "select top 31 year(WriteTime), MONTH(WriteTime), DAY(WriteTime), AVG(humi), AVG(temp), AVG(sf6), AVG(o2),AVG(O3)\
						from statuData where DateDiff(mm,WriteTime,getdate())=0 and stationID='" + m_stationID + "'\
						group by year(WriteTime), MONTH(WriteTime), DAY(WriteTime)";
		
		m_query.prepare(sql);
		colStart = 3;
		title = QStringLiteral("月数据");
	}
	if (m_chartDataType == 3)
	{
		QString sql = "select top 12 year(WriteTime), MONTH(WriteTime),  AVG(humi), AVG(temp), AVG(sf6), AVG(o2),AVG(O3) \
						from statuData where DateDiff(yy,WriteTime,getdate())=0 and stationID='" + m_stationID + "'\
						group by year(WriteTime), MONTH(WriteTime)";

		m_query.prepare(sql);
		colStart = 2;
		title = QStringLiteral("年数据");
	}

	bool ret = m_query.exec();
	if (ret)
	{
		if (m_QtAboutChart == nullptr)
		{
			QStringList barSet = { QStringLiteral("湿度"),QStringLiteral("温度"),QStringLiteral("六氟化硫"),QStringLiteral("氧气"),QStringLiteral("臭氧"), };
			QtAboutChart *myQtAboutChart = new QtAboutChart(ui.frameChart, 3, m_query, barSet, colStart, title);
			myQtAboutChart->refreshData();
			myQtAboutChart->refreshAx();
			myQtAboutChart->resizeToFit();
			m_QtAboutChart = myQtAboutChart;
		}
		else {
			m_QtAboutChart->setTitle(title);
			m_QtAboutChart->setQuery(m_query);
			m_QtAboutChart->setColStart(colStart);
			m_QtAboutChart->refreshData();
			m_QtAboutChart->refreshAx();
			m_QtAboutChart->resizeToFit();
		}
	}
//	pdataBase->closeDB();
}


void BInterfaceTestTool::setCurrentIndex(int index)
{
	if (index == 1)
	{
		if (m_QtAboutChart == nullptr)
		{
			m_chartDataType = 0;
			showGraphic();
		}
		if (m_QtAboutChart != nullptr)
			m_QtAboutChart->resizeToFit();

	}
	if (index == 2)
	{
		connectDB();

		if (m_model == nullptr)
		{
			QSqlQueryModel *model = new QSqlQueryModel(ui.tableViewLogData);
			m_model = model;
		}
		QString sql;
		if (m_stationID == "")
		{
			sql = "select top 50 * from logdata order by id desc";
		}
		else {
			sql = QStringLiteral("select * from logdata where  stationID='") + m_stationID + "'  order by id desc";
		}
		m_model->setQuery(sql, QSqlDatabase::database(m_connectionName));
		m_model->setHeaderData(0, Qt::Horizontal, QStringLiteral("序号"));
		m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("位置"));
		m_model->setHeaderData(2, Qt::Horizontal, QStringLiteral("事件"));
		m_model->setHeaderData(3, Qt::Horizontal, QStringLiteral("描述"));
		m_model->setHeaderData(4, Qt::Horizontal, QStringLiteral("对象"));
		m_model->setHeaderData(5, Qt::Horizontal, QStringLiteral("时间"));
		ui.tableViewLogData->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
		ui.tableViewLogData->setModel(m_model);
	}
}


void BInterfaceTestTool::resizeEvent(QResizeEvent *event)
{
	QWidget::resizeEvent(event);

	if (ui.tabWidget->currentIndex() == 1)
	{
		if (m_QtAboutChart == nullptr)
		{
			showGraphic();
		}
		if (m_QtAboutChart != nullptr) 
			m_QtAboutChart->resizeToFit();
	}
}

/*********************************************************************************************/


BInterfaceTestTool::BInterfaceTestTool(QWidget *parent)
	: QMainWindow(parent)
	, m_bInitServer(false)
	, m_pCurrentWgt(NULL)
	, m_iAlarmType(0)
{
	QIcon icon("./icon/LzyAi.ico");
	setWindowIcon(icon);

	ui.setupUi(this);

	InitWidget();

	ui.tabWidget->setTabIcon(0, QIcon("./icon/status.png"));
	ui.tabWidget->setTabIcon(1, QIcon("./icon/chart.png"));
	ui.tabWidget->setTabIcon(2, QIcon("./icon/log.png"));
	ui.tabWidget->setTabIcon(3, QIcon("./icon/camera.png"));
	ui.tabWidget->setTabIcon(4, QIcon("./icon/record.png"));
	ui.tabWidget->setTabIcon(5, QIcon("./icon/config.png"));
	connect(&m_timer, SIGNAL(timeout()), this, SLOT(slotRevMsg()));
	m_timer.start(100);
	g_pBTool = this;
	setMouseTracking(true);
	m_connectionName = "";
	m_QtAboutChart = nullptr;
	m_CTcpServer = nullptr;
	m_model = nullptr;
}

BInterfaceTestTool::~BInterfaceTestTool()
{
	stStopRealPlay srp;
	sprintf_s(srp.szUacID,SG_DEVICE_CODE_LEN,"%s",m_szUacID.toStdString().c_str());
	
// 	if (ui.wgtHisWin1->IsUse())
// 	{
// 		ui.wgtHisWin1->StopPlayBack();
// 	}
// 
// 	if (ui.wgtHisWin2->IsUse())
// 	{
// 		ui.wgtHisWin2->StopPlayBack();
// 	}
// 
// 	QMap<QWidget*, QString>::iterator it = m_mapWin.begin();
// 	for (; it != m_mapWin.end(); it++)
// 	{
// 		if (it.value().size() < SG_DEVICE_CODE_LEN)
// 		{
// 			sprintf_s(srp.szDevID,SG_DEVICE_CODE_LEN,"%s",it.value().toStdString().c_str());
// 			m_rp.StopRealPlay(&srp);
// 		}
// 	}
// 	
// 	Sleep(5000);
}

void BInterfaceTestTool::InitWidget()
{
	m_vWin.append(ui.wgtWin1);
	m_vWin.append(ui.wgtWin2);
	m_vWin.append(ui.wgtWin3);
	m_vWin.append(ui.wgtWin4);

	connect(ui.tabWidget, SIGNAL(currentChanged(int)), this, SLOT(setCurrentIndex(int)));


	connect(ui.wgtWin1, SIGNAL(focusEvent(QString,QWidget*)), this, SLOT(slot_focusEvent(QString,QWidget*)));
	connect(ui.wgtWin2, SIGNAL(focusEvent(QString,QWidget*)), this, SLOT(slot_focusEvent(QString,QWidget*)));
	connect(ui.wgtWin3, SIGNAL(focusEvent(QString,QWidget*)), this, SLOT(slot_focusEvent(QString,QWidget*)));
	connect(ui.wgtWin4, SIGNAL(focusEvent(QString,QWidget*)), this, SLOT(slot_focusEvent(QString,QWidget*)));
	connect(ui.wgtWin1, SIGNAL(signalPTZControl(int)), this, SLOT(slot_PTZControl(int)));
	connect(ui.wgtWin2, SIGNAL(signalPTZControl(int)), this, SLOT(slot_PTZControl(int)));
	connect(ui.wgtWin3, SIGNAL(signalPTZControl(int)), this, SLOT(slot_PTZControl(int)));
	connect(ui.wgtWin4, SIGNAL(signalPTZControl(int)), this, SLOT(slot_PTZControl(int)));

#ifdef NEW_ONE
	connect(ui.wgtTest, SIGNAL(focusEvent(QString,QWidget*)), this, SLOT(slot_focusEvent(QString,QWidget*)));
	connect(ui.wgtTest, SIGNAL(signalPTZControl(int)), this, SLOT(slot_PTZControl(int)));
	ui.frmRp->hide();
	ui.btnExitFull->hide();
	ui.btnFull->hide();
#endif
	//云台
	ui.btnLeftUp->installEventFilter(this);
	ui.btnUp->installEventFilter(this);
	ui.btnRightUp->installEventFilter(this);
	ui.btnLeft->installEventFilter(this);
	ui.btnCenter->installEventFilter(this);
	ui.btnRight->installEventFilter(this);
	ui.btnLeftDown->installEventFilter(this);
	ui.btnDown->installEventFilter(this);
	ui.btnRightDown->installEventFilter(this);
	//预置位
	ui.btnAddPresent->installEventFilter(this);
	ui.btnDelPresent->installEventFilter(this);
	ui.btnMovePresent->installEventFilter(this);

	//光圈
	ui.btnIrisClose->installEventFilter(this);
	ui.btnIrisOpen->installEventFilter(this);
	ui.btnFocusFar->installEventFilter(this);
	ui.btnFocusNear->installEventFilter(this);
	ui.btnZoomIn->installEventFilter(this);
	ui.btnZoomOut->installEventFilter(this);

	ui.dtEdtStartTime->setDate(QDate::currentDate().addYears(0));
	ui.dtEdtEndTime->setDate(QDate::currentDate().addDays(1));

	QStringList sList;
	for (int i = 1; i < 256; i++)
	{
		sList << QString::number(i);
	}
	ui.cmbPresentNo->addItems(sList);


	//历史视频告警类型
	m_pListWgt = new QListWidget(this);
	QLineEdit	*pLineEdt = new QLineEdit(this);
	pLineEdt->setReadOnly(true);
	QMap<int, QString> mapInfo;
	mapInfo[0] = QStringLiteral("视频丢失");
	mapInfo[1] = QStringLiteral("移动侦测");
	mapInfo[2] = QStringLiteral("视频遮挡");
	mapInfo[8] = QStringLiteral("设备高温");
	mapInfo[9] = QStringLiteral("设备低温");
	mapInfo[10] = QStringLiteral("风扇故障");
	mapInfo[11] = QStringLiteral("磁盘故障");
	mapInfo[16] = QStringLiteral("状态事件");
	mapInfo[20] = QStringLiteral("定时录像");
	mapInfo[21] = QStringLiteral("用户请求录像");

	QCheckBox	*pBox = NULL;
	QListWidgetItem *pWgtItem = NULL;
	for (QMap<int, QString>::iterator it=mapInfo.begin(); it != mapInfo.end(); it++)
	{
		pWgtItem = new QListWidgetItem(m_pListWgt);
		pWgtItem->setData(Qt::UserRole, QString::number(it.key()));
		pBox = new QCheckBox(it.value(), this);
		m_pListWgt->setItemWidget(pWgtItem, pBox);
		connect(pBox, SIGNAL(stateChanged(int)), this, SLOT(slot_stateChanged(int)));
	}
	ui.cmbType->setModel(m_pListWgt->model());
	ui.cmbType->setView(m_pListWgt);
	ui.cmbType->setLineEdit(pLineEdt);
	ui.cmbType->setEditText(QString("-1"));
	connect(pLineEdt, SIGNAL(textChanged(const QString&)), this, SLOT(slot_textChanged(const QString&)));

	LoadConfig();

	/********************************************************/
	ui.tabSensorData->setStyleSheet("background-color:NavajoWhite;font-size:16pt;");

	QImage imageTemp("./icon/temp.png");
	ui.labelTemp->setScaledContents(true);
	ui.labelTemp->setPixmap(QPixmap::fromImage(imageTemp));
	ui.labelTemp->show();
	ui.lineEditTemp1->setDisabled(true);
	ui.lineEditTemp2->setDisabled(true);
	ui.groupBoxTemp->setStyleSheet("background-color:SkyBlue");

	QImage imageHumidity("./icon/humidity.png");
	ui.labelHumidity->setScaledContents(true);
	ui.labelHumidity->setPixmap(QPixmap::fromImage(imageHumidity));
	ui.labelHumidity->show();
	ui.lineEditHumi1->setDisabled(true);
	ui.lineEditHumi2->setDisabled(true);
	ui.groupBoxHumi->setStyleSheet("background-color:SkyBlue");

	QImage imageWater("./icon/waterLevel.png");
	ui.labelWater->setScaledContents(true);
	ui.labelWater->setPixmap(QPixmap::fromImage(imageWater));
	ui.labelWater->show();
	ui.lineEditWater1->setDisabled(true);
	ui.lineEditWater2->setDisabled(true);
	ui.groupBoxWater->setStyleSheet("background-color:SkyBlue");

	QImage imageOzone("./icon/Ozone.png");
	ui.labelOzone->setScaledContents(true);
	ui.labelOzone->setPixmap(QPixmap::fromImage(imageOzone));
	ui.labelOzone->show();
	ui.lineEditOzone1->setDisabled(true);
	ui.lineEditOzone2->setDisabled(true);
	ui.groupBoxOzone->setStyleSheet("background-color:SkyBlue");

	QImage imageOxygen("./icon/Oxygen.png");
	ui.labelOxygen->setScaledContents(true);
	ui.labelOxygen->setPixmap(QPixmap::fromImage(imageOxygen));
	ui.labelOxygen->show();
	ui.lineEditOxygen->setDisabled(true);
	ui.groupBoxOxygen->setStyleSheet("background-color:SkyBlue");

	QImage imageSF6("./icon/SF6gas.png");
	ui.labelSF6->setScaledContents(true);
	ui.labelSF6->setPixmap(QPixmap::fromImage(imageSF6));
	ui.labelSF6->show();
	ui.lineEditSF6->setDisabled(true);
	ui.groupBoxSF6->setStyleSheet("background-color:SkyBlue");

	QImage imageIRS("./icon/IRSOff.png");
	ui.labelIRS->setScaledContents(true);
	ui.labelIRS->setPixmap(QPixmap::fromImage(imageIRS));
	ui.labelIRS->show();
	ui.lineEditIRS1->setDisabled(true);
	ui.lineEditIRS2->setDisabled(true);
	ui.lineEditIRS3->setDisabled(true);
	ui.lineEditIRS4->setDisabled(true);
	ui.groupBoxIRS->setStyleSheet("background-color:SkyBlue");

	QImage imageSmog("./icon/SmogOff.png");
	ui.labelSmog->setScaledContents(true);
	ui.labelSmog->setPixmap(QPixmap::fromImage(imageSmog));
	ui.labelSmog->show();
	ui.lineEditSmog1->setDisabled(true);
	ui.lineEditSmog2->setDisabled(true);
	ui.lineEditSmog3->setDisabled(true);
	ui.lineEditSmog4->setDisabled(true);
	ui.groupBoxSmog->setStyleSheet("background-color:SkyBlue");

	QImage imageDoor("./icon/DoorOff.png");
	ui.labelDoor->setScaledContents(true);
	ui.labelDoor->setPixmap(QPixmap::fromImage(imageDoor));
	ui.labelDoor->show();
	QImage imageLight("./icon/LightOff.png");
	ui.labelLight->setScaledContents(true);
	ui.labelLight->setPixmap(QPixmap::fromImage(imageLight));
	ui.labelLight->show();
	QImage imageFan("./icon/FanOff.png");
	ui.labelFan->setScaledContents(true);
	ui.labelFan->setPixmap(QPixmap::fromImage(imageFan));
	ui.labelFan->show();
	ui.groupBoxIntoRoom->setStyleSheet("background-color:SkyBlue");

	QImage imageAirCdt("./icon/AircdtOff.png");
	ui.labelAirCdt->setScaledContents(true);
	ui.labelAirCdt->setPixmap(QPixmap::fromImage(imageAirCdt));
	ui.labelAirCdt->show();
	QImage imageDehumi("./icon/DehumiOff.png");
	ui.labelDehumi->setScaledContents(true);
	ui.labelDehumi->setPixmap(QPixmap::fromImage(imageDehumi));
	ui.labelDehumi->show();
	QImage imagePump("./icon/PumpOff.png");
	ui.labelPump->setScaledContents(true);
	ui.labelPump->setPixmap(QPixmap::fromImage(imagePump));
	ui.labelPump->show();
	ui.groupBoxEnvi->setStyleSheet("background-color:SkyBlue");

	QImage imageStatus("./icon/Safe.png");
	ui.labelStatus->setScaledContents(true);
	ui.labelStatus->setPixmap(QPixmap::fromImage(imageStatus));
	ui.labelStatus->show();
	ui.groupBoxStatus->setStyleSheet("background-color:SkyBlue");

	QImage imageTxRx("./icon/internetRun.png");
	ui.labelTxRx->setScaledContents(true);
	ui.labelTxRx->setPixmap(QPixmap::fromImage(imageTxRx));
	
	connect(ui.listWidgetDevice, SIGNAL(itemClicked(QListWidgetItem *)), this, SLOT(on_listWidgetDevice_itemClicked(QListWidgetItem *)));//自定义区域添加点击事件的信号槽；连接
}

void BInterfaceTestTool::LoadConfig()
{
	CAvDecodeInstance::GetDecoderInstance()->LoadAVDecode(100);
#ifdef LOAD_XML_CONFIG
	QDomDocument doc;
	QString sXmlPath = QCoreApplication::applicationDirPath()+QString("/config.xml");
	QFile xmlFile(sXmlPath);

	if (!xmlFile.open(QIODevice::ReadOnly))
	{
		return;
	}

	if (!doc.setContent(&xmlFile))
	{
		xmlFile.close();
		return;
	}
	QDomElement root = doc.documentElement();
	QDomElement nodeLogin = root.firstChildElement("login");
	ui.edtIpv4->setText(nodeLogin.attribute("ip"));
	ui.edtUasID->setText(nodeLogin.attribute("uas"));
	ui.edtPort->setText(nodeLogin.attribute("port"));
	ui.edtUser->setText(nodeLogin.attribute("user"));
	ui.edtPasswd->setText(nodeLogin.attribute("password"));

	QDomElement nodeUac = nodeLogin.nextSibling().toElement();
	QDomNodeList nodeList = nodeUac.elementsByTagName("camera");
	if (!nodeList.size())
	{
		return;
	}
	/* connect to database server */
	QDomElement DataBaseServer = root.firstChildElement("DataBaseServer");
	QString ServerIP = DataBaseServer.attribute("ip");
	int ServerPort = DataBaseServer.attribute("port").toInt();
	QString db = DataBaseServer.attribute("db");
	QString user = DataBaseServer.attribute("user");
	QString password = DataBaseServer.attribute("password");

	setConnString(ServerIP, ServerPort, db, user, password);

	stVecResource		stRes;
	stResource			s;
	string				strTemp;
	strTemp		= nodeUac.attribute("id").toStdString();
	sprintf_s(stRes.szUacID, SG_DEVICE_CODE_LEN,"%s", strTemp.c_str());
	ui.edtUacID->setText(nodeUac.attribute("id"));

	stRes.nSubNum		= nodeList.size();
	stRes.pResource		= new stResource[stRes.nSubNum];
	for (int i = 0; i < stRes.nSubNum; i++)
	{
		QDomElement ele = nodeList.at(i).toElement();
		strTemp		= ele.attribute("id").toStdString();
		sprintf_s(s.szID, SG_DEVICE_CODE_LEN,"%s", strTemp.c_str());
		strTemp	= ele.attribute("name").toStdString();
		sprintf_s(s.szName, MAX_FIELD_BYTES,"%s", strTemp.c_str());
		
		memcpy(&(stRes.pResource[i]), &s, sizeof(stResource));
	}

	m_mapUacIDDevInfo[stRes.szUacID] = stRes;
#endif
	QListWidgetItem	*pItem = NULL;

	for(map<string, stVecResource>::iterator it = m_mapUacIDDevInfo.begin(); it != m_mapUacIDDevInfo.end(); it++)
	{
		for (int iRes = 0; iRes < it->second.nSubNum; iRes++)
		{
			pItem = new QListWidgetItem(it->second.pResource[iRes].szName);
			pItem->setData(Qt::UserRole, it->second.pResource[iRes].szID);
			ui.lstCameras->addItem(pItem);

			ui.cmbHisDev->addItem(it->second.pResource[iRes].szName, it->second.pResource[iRes].szID);
		}
	}

#ifdef LOAD_XML_CONFIG
	xmlFile.close();
#endif
}

void BInterfaceTestTool::on_btnStartServer_clicked()
{
	SipProcesserParam param;
	memcpy(param.szUasID, ui.edtUacID->text().toStdString().c_str(),19);
	QLineEdit   *pEdt = ui.rBtnIpv4->isChecked()?ui.edtIpv4:ui.edtIpv6;

	sprintf_s(param.szUasIP,100,"%s", pEdt->text().toStdString().c_str());
	sprintf_s(param.szUsername,64,"%s", ui.edtUacID->text().toStdString().c_str());
	memcpy(param.szPassword, ui.edtPasswd->text().toStdString().c_str(),64);
	param.nIPType = ui.rBtnIpv4->isChecked()?1:2;
	param.nUasExpires = 3600;
	param.nUasPort = ui.edtPort->text().toInt();	

	m_szUacID	= ui.edtUacID->text();
	m_szIP		= pEdt->text();
	CSipProcesser::Instance()->SetParam(&param,SIPProFun);
	CSipProcesser::Instance()->OpenProcesser();

	ui.btnStartServer->setEnabled(false);
	ui.btnStopServer->setEnabled(true);

	m_bInitServer = true;
	m_szUasID = ui.edtUasID->text();

	m_historyTool.Initialize();
}


void BInterfaceTestTool::on_btnStopServer_clicked()
{
	ui.btnStartServer->setEnabled(true);
	ui.btnStopServer->setEnabled(false);
}

void BInterfaceTestTool::on_btnClearLog_clicked()
{
	ui.edtLog->clear();
}

void BInterfaceTestTool::SIPProFun(PkgMessage *pInfo)
{
	if(pInfo == NULL) return ;
	int nCmdType = pInfo->GetCmd();
	switch(nCmdType)
	{
	case ID_CMD_REAL_VIDEO:
		{
			pstRealVideo pReg =  (pstRealVideo)pInfo->PkgBuffer();
			if(pReg ==  NULL) break;
			CLog::GetInstance()->Print("CNRClientDemoDlg::SIPProFun StartRealPlay:szUacID:%s,szID:%s,szSendIP:%s,szRecvIP:%s,szSps:%s,\
									   nSendPort:%d,nRecvPort:%d,nDecodeTag:%d,nRet:%d",pReg->szUacID,pReg->szID,pReg->szSendIP,\
									   pReg->szRecvIP,pReg->szSps,pReg->nSendPort,pReg->nRecvPort,pReg->nDecodeTag,pReg->nRet);
			m_rp.StartRealPlayResp(pReg);
			break;
		}
	case ID_CMD_REAL_VIDEO_BYE:
		{
			pstRealVideoBye pReg =  (pstRealVideoBye)pInfo->PkgBuffer();
			if(pReg ==  NULL) break;
			CLog::GetInstance()->Print("CNRClientDemoDlg::SIPProFun StopRealPlay:szUacID:%s,szID:%s,nRet:%d",pReg->szUacID,pReg->szID,pReg->nRet);
			m_rp.StopRealPlayResp(pReg);
			break;
		}
	case ID_CMD_REGISTER:
		{
			pstRegister pReg =  (pstRegister)pInfo->PkgBuffer();
			if(pReg ==  NULL) break;
			CLog::GetInstance()->Print("CNRClientDemoDlg::SIPProFun Register  uacID:%s.uacIP:%s,uacPort:%d,IPType:%d,result:%d",\
				pReg->szUacID,pReg->szUacIP,pReg->nUacPort,pReg->nIPType,pReg->nResult);

			map<string, stVecResource>::iterator iter = m_mapUacIDDevInfo.find(pReg->szUacID);
			if (iter == m_mapUacIDDevInfo.end()) break;

			if (!pReg->nResult)
			{
				CLog::GetInstance()->Print("Register Success %s", pReg->szUacID);
			}
			else
			{
				CLog::GetInstance()->Print("Register Fail:%sCode:%d", pReg->szUacID, pReg->nResult);
			}			
			break;
		}
	case ID_CMD_NOTIFY:
		{
			pstVecNotify pReg =  (pstVecNotify)pInfo->PkgBuffer();
			if(pReg ==  NULL) break;
			CLog::GetInstance()->Print("CNRClientDemoDlg::SIPProFun notify uacID:%s.DevID:%s,nSubNum:%d,nSub:%d,size:%d,nRet:%d",pReg->szUacID,pReg->szDevID,pReg->nSubNum,pReg->nSub,pReg->nSubNum,pReg->nRet);
			if(pReg->nRet!=RET_NOTIFY_OK)
				return;
		}
		break;
	case ID_CMD_RESOURCE:
		{
			pstVecResource pReg =  (pstVecResource)pInfo->PkgBuffer();
			if(pReg ==  NULL) break;
			CLog::GetInstance()->Print("CNRClientDemoDlg::SIPProFun resource uacID:%s.DevID:%s,nSubNum:%d,nRealNum:%d,nStartIndex:%d,nEndIndex:%d,nRet:%d",\
				pReg->szUacID,pReg->szDevID,pReg->nSubNum,pReg->nRealNum,pReg->nStartIndex,pReg->nEndIndex,pReg->nRet);
			map<string, stVecResource>::iterator iter = m_mapNotifyResource.find(pReg->szUacID);
			if (iter != m_mapNotifyResource.end())
			{
				if (iter->second.pResource)
				{
					delete [] iter->second.pResource;
				}
				m_mapNotifyResource.erase(iter);
			}

			stVecResource		stRes;
			stResource			s;

			memcpy(stRes.szUacID, pReg->szUacID, SG_DEVICE_CODE_LEN);

			stRes.nSubNum = pReg->nSubNum;
			stRes.pResource = new stResource[stRes.nSubNum];
			for(int nNotifyCount= 0;nNotifyCount< pReg->nSubNum;nNotifyCount++)
			{
				memcpy(s.szID, pReg->pResource[nNotifyCount].szID, SG_DEVICE_CODE_LEN);
				memcpy(s.szName, pReg->pResource[nNotifyCount].szName, MAX_FIELD_BYTES);
				s.nStatus			= pReg->pResource[nNotifyCount].nStatus;
				s.nDecoderTag		= pReg->pResource[nNotifyCount].nDecoderTag;

				memcpy(&(stRes.pResource[nNotifyCount]), &s, sizeof(stResource));
			}

			m_mapNotifyResource[stRes.szUacID] = stRes;

			BInterfaceTestTool *pDlg = g_pBTool;
			if (pDlg)
			{
				pDlg->ShowResource();
			}
			break;
		}
	case ID_CMD_PTZ:
		{
			pstPTZ pReg =  (pstPTZ)pInfo->PkgBuffer();
			if(pReg ==  NULL) break;
			CLog::GetInstance()->Print("CNRClientDemoDlg::SIPProFun ptz szUacID:%s,szID:%s,nRet:%d\n",pReg->szUacID,pReg->szID,pReg->nRet);
			map<string, stVecResource>::iterator iter = m_mapUacIDDevInfo.find(pReg->szUacID);
			if (iter == m_mapUacIDDevInfo.end()) break;
			break;
		}
	case ID_CMD_SUB_ALARM:
		{
			pstRecvSubAlarm pReg =  (pstRecvSubAlarm)pInfo->PkgBuffer();
			if(pReg ==  NULL) break;
			CLog::GetInstance()->Print("CNRClientDemoDlg::SIPProFun sub alarm szUacID:%s,szEvent:%s,nExpires:%d,nRet:%d",pReg->szUacID,pReg->szEvent,pReg->nExpires,pReg->nRet);
			map<string, stVecResource>::iterator iter = m_mapUacIDDevInfo.find(pReg->szUacID);
			if (iter == m_mapUacIDDevInfo.end()) break;

			if (!pReg->nRet)
			{
				CLog::GetInstance()->Print("%s Dingy Alarm Success", pReg->szUacID);
			}
			else
			{
				CLog::GetInstance()->Print("%s Dingy Alarm Fail:Code:%d", pReg->szUacID, pReg->nRet);
			}


			break;
		}
	case ID_CMD_NOTIFY_ALARM:
		{
			pstNotifyAlarm pReq = (pstNotifyAlarm)pInfo->PkgBuffer();
			if(pReq ==  NULL) break;
		}
		break;
	case ID_CMD_SUB_DEV:
		{
			pstRecvSubDev pReg =  (pstRecvSubDev)pInfo->PkgBuffer();
			if(pReg ==  NULL) break;
			CLog::GetInstance()->Print("CNRClientDemoDlg::SIPProFun sub devcie szUacID:%s,szEvent:%s,nExpires:%d,nRet:%d",pReg->szUacID,pReg->szEvent,pReg->nExpires,pReg->nRet);

			map<string, stVecResource>::iterator iter = m_mapUacIDDevInfo.find(pReg->szUacID);
			if (iter == m_mapUacIDDevInfo.end()) break;


			if (!pReg->nRet)
			{
				CLog::GetInstance()->Print("%s Dingy Dev Success", pReg->szUacID);
			}
			else
			{
				CLog::GetInstance()->Print("%s Dingy Dev Fail:Code:%d", pReg->szUacID, pReg->nRet);
			}
			break;
		}
	case ID_CMD_HISTORY_VIDEO:
		{
			pstVecHistoryVideo pReg =  (pstVecHistoryVideo)pInfo->PkgBuffer();
			if(pReg ==  NULL) break;
			CLog::GetInstance()->Print("CNRClientDemoDlg::SIPProFun history video uacID:%s,nSubNum:%d,nRealNum:%d,nStartIndex:%d,nEndIndex:%d,nRet:%d",\
				pReg->szUacID,pReg->nSubNum,pReg->nRealNum,pReg->nStartIndex,pReg->nEndIndex,pReg->nRet);

			if (pReg->nRealNum == 0)
			{
				break;
			}
			map<string, stVecResource>::iterator iter = m_mapUacIDDevInfo.find(pReg->szUacID);
			if (iter == m_mapUacIDDevInfo.end()) break;

			//以下添加数据到m_mapUacIDDevInfo
			//todo


			if (RET_GETHISTORY_OK == pReg->nRet)
			{
				QString strTempInfo;
				for (int i = 0; i < pReg->nSubNum; i++)
				{
					stHistoryVideo* pstTemp = new stHistoryVideo();

					strncpy(pstTemp->szFileName,pReg->pHistoryVideo[i].szFileName, FILE_NAME_LEN);
					strncpy(pstTemp->szFileUrl, pReg->pHistoryVideo[i].szFileUrl, FILE_URL_LEN);
					strncpy(pstTemp->szBeginTime, pReg->pHistoryVideo[i].szBeginTime, MAX_TIME_LEN);
					strncpy(pstTemp->szEndTime, pReg->pHistoryVideo[i].szEndTime, MAX_TIME_LEN);
					pstTemp->nType = pReg->pHistoryVideo[i].nType;
					pstTemp->nSize = pReg->pHistoryVideo[i].nSize;
					pstTemp->nDecodeTag = pReg->pHistoryVideo[i].nDecodeTag;

					BInterfaceTestTool *pDlg = g_pBTool;
					if (pDlg)
					{
						pDlg->ShowHistoryUrl(pstTemp);
					}
				}
			}
			if(pReg->nRet!=RET_GETHISTORY_OK)//查找失败
			{

			}
			else//查找成功
			{

			}

			break;
		}
	case ID_CMD_ERRCODE:
		{
			pstErrCode pReg =  (pstErrCode)pInfo->PkgBuffer();
			if(pReg ==  NULL) break;
			CLog::GetInstance()->Print("CNRClientDemoDlg::SIPProFun error szUacID:%s,szID:%s,nErrCode:%s,nType:%d,szErrMsg:%s",pReg->szUacID,pReg->szID,pReg->nErrCode,pReg->nType,pReg->nType);
			break;
		}
	default:
		{
			pstRecvSubDev pReg =  (pstRecvSubDev)pInfo->PkgBuffer();
			if(pReg ==  NULL) break;
			CLog::GetInstance()->Print("CNRClientDemoDlg::SIPProFun uac:%s error type:%d",pReg->szUacID,nCmdType);
			break;
		}

	}
}

CWgtRp* BInterfaceTestTool::GetFreeWind()
{
	CWgtRp		*pWin = NULL;
#ifdef NEW_ONE
	pWin	= ui.winTest;
#else
	do 
	{
		pWin = ui.wgtWin1;
		if (pWin && !pWin->IsUse())
		{
			break;
		}

		pWin = ui.wgtWin2;
		if (pWin && !pWin->IsUse())
		{
			break;
		}

		pWin = ui.wgtWin3;
		if (pWin && !pWin->IsUse())
		{
			break;
		}

		pWin = ui.wgtWin4;
		if (pWin && !pWin->IsUse())
		{
			break;
		}
	} while (0);
#endif

	return pWin;
}

void BInterfaceTestTool::ShowHistoryUrl(stHistoryVideo *pHisInfo)
{
	QListWidgetItem *pItem = new QListWidgetItem(QString(pHisInfo->szFileUrl));
	pItem->setData(Qt::UserRole, (int)pHisInfo);
	ui.lstWgtHistory->addItem(pItem);
}

void BInterfaceTestTool::ShowResource()
{
	ui.lstResource->clear();
	QListWidgetItem *pItem = NULL;
	for(map<string, stVecResource>::iterator it = m_mapNotifyResource.begin(); it != m_mapNotifyResource.end(); it++)
	{
		for (int iRes = 0; iRes < it->second.nSubNum; iRes++)
		{
			pItem = new QListWidgetItem(it->second.pResource[iRes].szName);
			pItem->setData(Qt::UserRole, it->second.pResource[iRes].szID);
			ui.lstResource->addItem(pItem);
		}
	}
}

void BInterfaceTestTool::on_lstCameras_itemDoubleClicked(QListWidgetItem *item)
{
	if (item)
	{
		stStartRealPlay srp;
		sprintf_s(srp.szUacID,SG_DEVICE_CODE_LEN,"%s",m_szUacID.toStdString().c_str());
		sprintf_s(srp.szDevID,SG_DEVICE_CODE_LEN,"%s",item->data(Qt::UserRole).toString().toStdString().c_str());
		sprintf_s(srp.szRTPDstIP,MAX_FIELD_BYTES,"%s",m_szIP.toStdString().c_str());
		
		CWgtRp *pRp = GetFreeWind();
		if (NULL == pRp)
		{
			CLog::GetInstance()->Print("error to play no window");
			return;
		}

		srp.hWnd = (HWND)pRp->WinID();
		int nRet = m_rp.StartRealPlay(&srp);
		if (nRet)
		{
			stStopRealPlay srp;
			sprintf_s(srp.szUacID,SG_DEVICE_CODE_LEN,"%s",m_szUacID.toStdString().c_str());
			sprintf_s(srp.szDevID,SG_DEVICE_CODE_LEN,"%s",m_strCurrentDev.toStdString().c_str());

			m_rp.StopRealPlay(&srp);
		}
		else
		{
			m_strCurrentDev = srp.szDevID;
			pRp->SetRpInfo(&m_rp, m_strCurrentDev, m_szUacID);
		}

		CLog::GetInstance()->Print(":?StartRealPlay result = %d, [%s, %s, %s, %d]", nRet, srp.szUacID, srp.szDevID, srp.szRTPDstIP, srp.hWnd);
	}
}

void BInterfaceTestTool::slotRevMsg()
{
	QString smsg;

	CLog::GetInstance()->PopMsg(smsg);
	if (!smsg.isEmpty())
	{
		ui.edtLog->insertPlainText(smsg);
	}
#ifdef SOFT_KEY
	if (!(CSoftKey::GetInstance()->KeyEncstring()&&CSoftKey::GetInstance()->KeyNormal()))
	{
		QMessageBox::about(NULL, QStringLiteral("提示"), QStringLiteral("未能找到指定的加密锁！"));
		close();
	}
#endif
}

void BInterfaceTestTool::on_btnHisSearch_clicked()
{
	int iData, iCnt = ui.lstWgtHistory->count();
	stHistoryVideo	*pInfo = NULL;
	for (int i = 0; i < iCnt; i++)
	{
		iData = ui.lstWgtHistory->item(i)->data(Qt::UserRole).toInt();
		pInfo = (stHistoryVideo *)iData;
		if (pInfo)
		{
			delete pInfo;
			pInfo = NULL;
		}
	}
	ui.lstWgtHistory->clear();

	stGetHistoryVideo hv;
	memset(&hv, 0, sizeof(stGetHistoryVideo));
	sprintf_s(hv.szUacID,19,"%s", m_szUacID.toStdString().c_str());
	sprintf_s(hv.szID,19,"%s", ui.cmbHisDev->currentData(Qt::UserRole).toString().toStdString().c_str());	
	sprintf_s(hv.szBeginTime, 64, "%s", ui.dtEdtStartTime->dateTime().toString("yyyy-MM-ddThh:mm:ssZ").toStdString().c_str());
	sprintf_s(hv.szEndTime, 64, "%s", ui.dtEdtEndTime->dateTime().toString("yyyy-MM-ddThh:mm:ssZ").toStdString().c_str());
	hv.nType = ui.cmbType->currentText().toInt();
	hv.nStartIndex = 1;
	hv.nEndIndex = ui.edtSearchMax->text().toInt();
	CLog::GetInstance()->Print("RequestGetHistoryVideo:uas=%s,dev=%s,start=%s,end=%s\n", hv.szUacID, hv.szID, hv.szBeginTime, hv.szEndTime);
	CSipProcesser::Instance()->RequestGetHistoryVideo(&hv);
}

void BInterfaceTestTool::on_btnOutLog_clicked()
{
	QFile *pFile = new QFile("mylog.txt");
	if (pFile->open(QIODevice::Append))
	{
		QByteArray arry = ui.edtLog->toPlainText().toLocal8Bit();
		pFile->write(arry.constData());
		//pFile->writeData(arry.constData(), arry.size());	
	}
	delete pFile;
	pFile = NULL;

	ui.edtLog->clear();
}

void BInterfaceTestTool::on_lstWgtHistory_itemDoubleClicked(QListWidgetItem *item)
{
	if (item)
	{
		stHistoryVideo	*pInfo = NULL;
		pInfo = (stHistoryVideo *)item->data(Qt::UserRole).toInt();
		if (pInfo)
		{
			TRtspPlayInfo tRstpPlayInfo;
			tRstpPlayInfo.strRtspFileUrl	=  pInfo->szFileUrl;
			tRstpPlayInfo.strLocalIP		= m_szIP.toStdString();
			HWND hwnd = (HWND)GetFreeHisWindId(QString(pInfo->szFileUrl), pInfo);
			if (hwnd)
			{
				m_historyTool.StartHistoryPlay(hwnd, tRstpPlayInfo);
			}
			else
			{
				CLog::GetInstance()->Print("no free history window to play!!!");
			}
		}
	}
}

WId BInterfaceTestTool::GetFreeHisWindId(QString sUrl,stHistoryVideo	*pInfo)
{
	WId		kd = 0;

	do 
	{
		CWgtHisWnd *pWnd = ui.wgtHisWin1;
		if (pWnd && !pWnd->IsUse())
		{
			kd = pWnd->GetWindId();
			pWnd->SetHistoryInfo(pInfo, &m_historyTool);
			break;
		}

		pWnd = ui.wgtHisWin2;
		if (pWnd && !pWnd->IsUse())
		{
			kd = pWnd->GetWindId();
			pWnd->SetHistoryInfo(pInfo, &m_historyTool);
		}
	} while (0);

	return kd;
}

void BInterfaceTestTool::on_btnFull_clicked()
{
	if (m_pCurrentWgt)
	{
		int iCnt = m_vWin.size();
		for (int i = 0; i < iCnt; i++)
		{
			if (m_vWin.value(i) != m_pCurrentWgt)
			{
				m_vWin.value(i)->hide();
			}
		}

		m_Rect = m_pCurrentWgt->rect();
		ui.btnFull->setEnabled(false);
		ui.btnExitFull->setEnabled(true);
		m_pCurrentWgt->resize(ui.frmRp->size());
	}
}

void BInterfaceTestTool::on_btnExitFull_clicked()
{
	if (m_pCurrentWgt)
	{
		int iCnt = m_vWin.size();
		for (int i = 0; i < iCnt; i++)
		{
			if (m_vWin.value(i) != m_pCurrentWgt)
			{
				m_vWin.value(i)->show();
			}
		}
		ui.btnFull->setEnabled(true);
		ui.btnExitFull->setEnabled(false);
		m_pCurrentWgt->resize(m_Rect.size());
	}
}

void BInterfaceTestTool::slot_focusEvent(QString sDev, QWidget *pWgt)
{
	if (pWgt != m_pCurrentWgt)
	{
		m_strCurrentDev = sDev;

		CWgtRp *pRp = (CWgtRp*)pWgt;
		if (pRp)
		{
			pRp->SetMyFocus(true);

			pRp = (CWgtRp*)m_pCurrentWgt;
			if (pRp)
			{
				pRp->SetMyFocus(false);
			}
		}
		m_pCurrentWgt = pWgt;
	}
}

void BInterfaceTestTool::slot_PTZControl(int iCmd)
{
	stGetPTZ ptz;
	sprintf_s(ptz.szUacID,SG_DEVICE_CODE_LEN,"%s",m_szUacID.toStdString().c_str());
	sprintf_s(ptz.szID,SG_DEVICE_CODE_LEN,"%s", m_strCurrentDev.toStdString().c_str());	
	ptz.nCmd = iCmd;
	ptz.nCmdParam1 = ui.cmbHSpeed->currentText().toInt();
	ptz.nCmdParam2 = ui.cmbVSpeed->currentText().toInt();
	m_rp.OperatorPTZ(&ptz);
}

bool BInterfaceTestTool::eventFilter(QObject *obj, QEvent *event)
{
	if (event->type() == QEvent::MouseButtonPress)
	{
		//云台控制
		if (m_strCurrentDev.isEmpty())
		{
			CLog::GetInstance()->Print("please select one dev first!");
			return false;
		}
		bool	bSend = false;
		stGetPTZ ptz;
		sprintf_s(ptz.szUacID,SG_DEVICE_CODE_LEN,"%s",m_szUacID.toStdString().c_str());
		sprintf_s(ptz.szID,SG_DEVICE_CODE_LEN,"%s", m_strCurrentDev.toStdString().c_str());	
		if (obj == ui.btnLeftUp)
		{
			ptz.nCmd = SG_SDK_UP_LEFT_ON;
			ptz.nCmdParam1 = ui.cmbHSpeed->currentText().toInt();
			ptz.nCmdParam2 = ui.cmbVSpeed->currentText().toInt();
			bSend = true;
		}
		else if (obj == ui.btnUp)
		{
			ptz.nCmd = SG_SDK_UP_ON;
			ptz.nCmdParam1 = ui.cmbHSpeed->currentText().toInt();
			ptz.nCmdParam2 = ui.cmbVSpeed->currentText().toInt();
			bSend = true;
		}
		else if (obj == ui.btnRightUp)
		{
			ptz.nCmd = SG_SDK_UP_RIGHT_ON;
			ptz.nCmdParam1 = ui.cmbHSpeed->currentText().toInt();
			ptz.nCmdParam2 = ui.cmbVSpeed->currentText().toInt();
			bSend = true;
		}
		else if (obj == ui.btnLeft)
		{
			ptz.nCmd = SG_SDK_LEFT_ON;
			ptz.nCmdParam1 = ui.cmbHSpeed->currentText().toInt();
			ptz.nCmdParam2 = 1;
			bSend = true;
		}
		else if (obj == ui.btnCenter)
		{
			ptz.nCmd = SG_SDK_UP_LEFT_ON;
			ptz.nCmdParam1 = ui.cmbHSpeed->currentText().toInt();
			ptz.nCmdParam2 = ui.cmbVSpeed->currentText().toInt();
			//bSend = true;
		}
		else if (obj == ui.btnRight)
		{
			ptz.nCmd = SG_SDK_RIGHT_ON;
			ptz.nCmdParam1 = ui.cmbHSpeed->currentText().toInt();
			ptz.nCmdParam2 = 1;
			bSend = true;
		}
		else if (obj == ui.btnLeftDown)
		{
			ptz.nCmd = SG_SDK_DOWN_LEFT_ON;
			ptz.nCmdParam1 = ui.cmbHSpeed->currentText().toInt();
			ptz.nCmdParam2 = ui.cmbVSpeed->currentText().toInt();
			bSend = true;
		}
		else if (obj == ui.btnDown)
		{
			ptz.nCmd = SG_SDK_DOWN_ON;
			ptz.nCmdParam1 = 1;
			ptz.nCmdParam2 = ui.cmbVSpeed->currentText().toInt();
			bSend = true;
		}
		else if (obj == ui.btnRightDown)
		{
			ptz.nCmd = SG_SDK_DOWN_RIGHT_ON;
			ptz.nCmdParam1 = ui.cmbHSpeed->currentText().toInt();
			ptz.nCmdParam2 = ui.cmbVSpeed->currentText().toInt();
			bSend = true;
		}
		else if (obj == ui.btnAddPresent)
		{
			ptz.nCmd = SG_SDK_PRESET_SAVE;
			ptz.nCmdParam1 = ui.cmbPresentNo->currentText().toInt();
			ptz.nCmdParam2 = 1;
			bSend = true;
		}
		else if (obj == ui.btnDelPresent)
		{
			ptz.nCmd = SG_SDK_PRESET_CLEAR;
			ptz.nCmdParam1 = ui.cmbPresentNo->currentText().toInt();
			ptz.nCmdParam2 = 1;
			bSend = true;
		}
		else if (obj == ui.btnMovePresent)
		{
			ptz.nCmd = SG_SDK_PRESET_GOTO;
			ptz.nCmdParam1 = ptz.nCmdParam1 = ui.cmbPresentNo->currentText().toInt();
			ptz.nCmdParam2 = 1;
			bSend = true;
		}
		else if (obj == ui.btnIrisClose)
		{
			ptz.nCmd = SG_SDK_IRIS_CLOSE_ON;
			ptz.nCmdParam1 = 1;
			ptz.nCmdParam2 = 1;
			bSend = true;
		}
		else if (obj == ui.btnIrisOpen)
		{
			ptz.nCmd = SG_SDK_IRIS_OPEN_ON;
			ptz.nCmdParam1 = 1;
			ptz.nCmdParam2 = 1;
			bSend = true;
		}
		else if (obj == ui.btnFocusNear)
		{
			ptz.nCmd = SG_SDK_FOCUS_NEAR_ON;
			ptz.nCmdParam1 = 1;
			ptz.nCmdParam2 = 1;
			bSend = true;
		}
		else if (obj == ui.btnFocusFar)
		{
			ptz.nCmd = SG_SDK_FOCUS_FAR_ON;
			ptz.nCmdParam1 = 1;
			ptz.nCmdParam2 = 1;
			bSend = true;
		}
		else if (obj == ui.btnZoomIn)
		{
			ptz.nCmd = SG_SDK_ZOOM_IN_ON;
			ptz.nCmdParam1 = 1;
			ptz.nCmdParam2 = 1;
			bSend = true;
		}
		else if (obj == ui.btnZoomOut)
		{
			ptz.nCmd = SG_SDK_ZOOM_OUT_ON;
			ptz.nCmdParam1 =1;
			ptz.nCmdParam2 = 1;
			bSend = true;
		}

		if (bSend)
		{
			ptz.nCmdParam3 = 1;
			m_rp.OperatorPTZ(&ptz);
			CLog::GetInstance()->Print("PTZ Control :dev = %s,cmd=%d, speed h=%d, v=%d", ptz.szID, ptz.nCmd, ptz.nCmdParam1, ptz.nCmdParam2);
		}

		return false;
	}
	else if(event->type() == QEvent::MouseButtonRelease)
	{
		if (m_strCurrentDev.isEmpty())
		{
			CLog::GetInstance()->Print("please select one dev first!");
			return false;
		}

		bool	bSend = false;
		stGetPTZ ptz;
		sprintf_s(ptz.szUacID,SG_DEVICE_CODE_LEN,"%s",m_szUacID.toStdString().c_str());
		sprintf_s(ptz.szID,SG_DEVICE_CODE_LEN,"%s", m_strCurrentDev.toStdString().c_str());	
		if (obj == ui.btnLeftUp)
		{
			ptz.nCmd = SG_SDK_UP_LEFT_OFF;
			bSend = true;
		}
		else if (obj == ui.btnUp)
		{
			ptz.nCmd = SG_SDK_UP_OFF;
			bSend = true;
		}
		else if (obj == ui.btnRightUp)
		{
			ptz.nCmd = SG_SDK_UP_RIGHT_OFF;
			bSend = true;
		}
		else if (obj == ui.btnLeft)
		{
			ptz.nCmd = SG_SDK_LEFT_OFF;
			bSend = true;
		}
		else if (obj == ui.btnCenter)
		{
			ptz.nCmd = SG_SDK_UP_LEFT_OFF;
			//bSend = true;
		}
		else if (obj == ui.btnRight)
		{
			ptz.nCmd = SG_SDK_RIGHT_OFF;
			bSend = true;
		}
		else if (obj == ui.btnLeftDown)
		{
			ptz.nCmd = SG_SDK_DOWN_LEFT_OFF;
			bSend = true;
		}
		else if (obj == ui.btnDown)
		{
			ptz.nCmd = SG_SDK_DOWN_OFF;
			bSend = true;
		}
		else if (obj == ui.btnRightDown)
		{
			ptz.nCmd = SG_SDK_DOWN_RIGHT_OFF;
			bSend = true;
		}
		else if (obj == ui.btnIrisClose)
		{
			ptz.nCmd = SG_SDK_IRIS_CLOSE_OFF;
			bSend = true;
		}
		else if (obj == ui.btnIrisOpen)
		{
			ptz.nCmd = SG_SDK_IRIS_OPEN_OFF;
			bSend = true;
		}
		else if (obj == ui.btnFocusNear)
		{
			ptz.nCmd = SG_SDK_FOCUS_NEAR_OFF;
			bSend = true;
		}
		else if (obj == ui.btnFocusFar)
		{
			ptz.nCmd = SG_SDK_FOCUS_FAR_OFF;
			bSend = true;
		}
		else if (obj == ui.btnZoomIn)
		{
			ptz.nCmd = SG_SDK_ZOOM_IN_OFF;
			bSend = true;
		}
		else if (obj == ui.btnZoomOut)
		{
			ptz.nCmd = SG_SDK_ZOOM_OUT_OFF;
			bSend = true;
		}

		if (bSend)
		{
			ptz.nCmdParam1 = 1;
			ptz.nCmdParam2 = 1;
			ptz.nCmdParam3 = 1;
			m_rp.OperatorPTZ(&ptz);
		}
		return false;
	}

	return QMainWindow::eventFilter(obj, event);
}

void BInterfaceTestTool::on_btnClearEvent_clicked()
{
	ui.edtEvent->clear();
}

void BInterfaceTestTool::on_btnDingYue_clicked()
{
	CDlgAlarmType dlg;
	dlg.SetDeviceList(m_mapUacIDDevInfo);
	if (dlg.exec() == QDialog::Accepted)
	{
		if (0 == dlg.GetAlarmType())
		{
			stGetSubAlarm		subAlarm;
			dlg.GetSubAlarm(&subAlarm);

			sprintf_s(subAlarm.szUacID,SG_DEVICE_CODE_LEN,"%s",m_szUacID.toStdString().c_str());
			if (!m_rp.RequestGetSubAlarm(&subAlarm))
			{
				CLog::GetInstance()->Print("ding y fail!@");
			}
		}
		else if (1 == dlg.GetAlarmType())
		{
			stGetSubDev		subDev;
			dlg.GetSubDev(&subDev);

			sprintf_s(subDev.szUacID,SG_DEVICE_CODE_LEN,"%s",m_szUacID.toStdString().c_str());
			if(!m_rp.RequestGetSubDev(&subDev))
			{
				CLog::GetInstance()->Print("ding y fail!@");
			}
		}
	}
}

void BInterfaceTestTool::on_btnCancelDy_clicked()
{
	CDlgAlarmType dlg;
	dlg.SetDeviceList(m_mapUacIDDevInfo);
	if (dlg.exec() == QDialog::Accepted)
	{
		if (0 == dlg.GetAlarmType())
		{
			stGetSubAlarm		subAlarm;
			dlg.GetSubAlarm(&subAlarm);

			sprintf_s(subAlarm.szUacID,SG_DEVICE_CODE_LEN,"%s",m_szUacID.toStdString().c_str());
			subAlarm.Expires = 0;
			m_rp.RequestGetSubAlarm(&subAlarm);
		}
		else if (1 == dlg.GetAlarmType())
		{
			stGetSubDev		subDev;
			dlg.GetSubDev(&subDev);

			sprintf_s(subDev.szUacID,SG_DEVICE_CODE_LEN,"%s",m_szUacID.toStdString().c_str());
			subDev.Expires = 0;
			m_rp.RequestGetSubDev(&subDev);
		}
	}
}

void BInterfaceTestTool::on_btnGetResource_clicked()
{
	stGetResource stRes;

	sprintf_s(stRes.szUacID,SG_DEVICE_CODE_LEN,"%s",m_szUacID.toStdString().c_str());
	sprintf_s(stRes.szID,SG_DEVICE_CODE_LEN,"%s",m_szUasID.toStdString().c_str());
	stRes.nStartIndex	= ui.edtResStart->text().toInt();
	stRes.nEndIndex		= ui.edtResEnd->text().toInt();;
	m_rp.RequestGetResource(&stRes);
}

void BInterfaceTestTool::slot_stateChanged(int iSta)
{
	m_bSelect = true;
	int iType = 0;
	bool bSelectAll = true;

	int iCnt = m_pListWgt->count();
	QCheckBox *pBox = NULL;
	QListWidgetItem *pItem;

	for (int i = 0; i < iCnt; i++)
	{
		pItem = m_pListWgt->item(i);
		if (pItem)
		{
			pBox = (QCheckBox*)m_pListWgt->itemWidget(pItem);
			if (pBox)
			{
				if (pBox->isChecked())
				{
					iType += 1 << (pItem->data(Qt::UserRole).toInt());
				}
				else
				{
					bSelectAll = false;
				}
			}
		}
	}

	m_iType = bSelectAll?-1:iType;
	ui.cmbType->setEditText(QString::number(m_iType));
	m_bSelect = false;
}

void BInterfaceTestTool::slot_textChanged(const QString&s)
{
	if (!m_bSelect)
	{
		ui.cmbType->setEditText(QString::number(m_iType));
	}
}

/********************************************************/
void BInterfaceTestTool::on_pushButtonClose_clicked()
{
	exit(0);
}
