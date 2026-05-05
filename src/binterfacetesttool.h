#ifndef BINTERFACETESTTOOL_H
#define BINTERFACETESTTOOL_H
#include <string>
using std::string;
#include <map>
using std::map;
#include <QtWidgets/QMainWindow>
#include "ui_binterfacetesttool.h"
#include "SipProcesser.h"
#include "RealPlay.h"
#include "CPtsLog.h"
#include <QMessageBox>
#include <QTimer>
#include <QMap>
#include <QMenu>
#include <QVector>
#include "RtspTool.h"
#if 0//ndef _DEBUG
#include "CSoftKey.h"
#pragma comment(lib,"SoftKey.lib")
#define SOFT_KEY
#endif
#include <QtSql>
#include "DataBase.h"
#include "lzydefine.h"
#include "TcpServer.h"
#include "QtAboutChart.h"
/*********************************************************************************************/


class BInterfaceTestTool : public QMainWindow
{
	Q_OBJECT

public:
	BInterfaceTestTool(QWidget *parent = 0);
	~BInterfaceTestTool();

	void InitWidget();
	void LoadConfig();

	CWgtRp* GetFreeWind();
	WId GetFreeHisWindId(QString sUrl,stHistoryVideo	*pInfo);

	void ShowHistoryUrl(stHistoryVideo *pHisInfo);
	void ShowResource();
	
	static void SIPProFun(PkgMessage *pInfo);

	bool event(QEvent *event);
	void updateUI(LZY_DATA_Struct * pCmdData);
	CTcpServer*			m_CTcpServer;
	QtAboutChart*		m_QtAboutChart;
	QSqlQueryModel*		m_model;

	virtual void	resizeEvent(QResizeEvent *event);
	void showGraphic();

	QString m_ConnString;
	QString m_stationID;

	void setConnString(QString sIp, int iPort, QString sDbNm, QString sUserNm, QString sPwd);
	void connectDB();
	void saveLogToDB(QString even, QString desc, QString obj);

protected:
	bool eventFilter(QObject *obj, QEvent *event);

public slots:
	void on_btnStartServer_clicked();
	void on_btnStopServer_clicked();
	void on_btnClearLog_clicked();
	void on_lstCameras_itemDoubleClicked(QListWidgetItem *item);
	void slotRevMsg();

	//
	void on_btnHisSearch_clicked();
	void on_btnOutLog_clicked();
	void on_lstWgtHistory_itemDoubleClicked(QListWidgetItem *item);

	//
	void on_btnFull_clicked();
	void on_btnExitFull_clicked();

	void slot_focusEvent(QString sDev, QWidget *pWgt);
	void slot_PTZControl(int iCmd);

	void on_btnClearEvent_clicked();
	void on_btnDingYue_clicked();
	void on_btnCancelDy_clicked();

	void on_btnGetResource_clicked();

	void slot_stateChanged(int iSta);
	void slot_textChanged(const QString&s);


	/**************** 自定义按键 ***************/
	void on_listWidgetDevice_itemClicked(QListWidgetItem *item);
	void on_pushButtonClose_clicked();
	void on_pushButtonServer_clicked();
	void on_pushButtonDoor_clicked();
	void on_pushButtonLight_clicked();
	void on_pushButtonFan_clicked();
	void on_pushButtonAirCdt_clicked();
	void on_pushButtonDehumi_clicked();
	void on_pushButtonPump_clicked();
	void on_pushButtonStatus_clicked();
	void setCurrentIndex(int index);
	void on_pushButtonDay_clicked();
	void on_pushButtonWeek_clicked();
	void on_pushButtonMonth_clicked();
	void on_pushButtonYear_clicked();
	void on_pushButtonAlarm_clicked();
	void on_pushButtonCtrl_clicked();
	void on_pushButtonComm_clicked();
	void on_pushButtonConfig_clicked();


private:
	Ui::BInterfaceTestToolClass ui;

	int m_chartDataType;

	QSqlQuery m_query;
	QString	m_connectionName;
	//private data
	QString				m_szUacID;
	QString				m_szUasID;
	QString				m_strCurrentDev;
	QString				m_szIP;
	QTimer				m_timer;
	
	QWidget				*m_pCurrentWgt;
	bool				m_bInitServer;
	CRtspTool			m_historyTool;
	QRect				m_Rect;
	QVector<QWidget*>	m_vWin;
	int					m_iAlarmType;
	QListWidget			*m_pListWgt;

	int					m_iType;
	bool				m_bSelect;
};
#endif // BINTERFACETESTTOOL_H
