#ifndef DLGALARMTYPE_H
#define DLGALARMTYPE_H
#include <QWidget>
#include <QDialog>
#include <QMap>
#include "ui_dlgalarmtype.h"
#include "log.h"
#include "SipDefine.h"

class CDlgAlarmType : public QDialog
{
	Q_OBJECT

public:
	CDlgAlarmType(QDialog *parent = 0);
	~CDlgAlarmType();

	int GetAlarmType();

	void GetSubAlarm(stGetSubAlarm *pAlarm);
	void GetSubDev(stGetSubDev *pDev);

	void SetDeviceList(map<string, stVecResource> &mapInfo);
public slots:
	void on_btnOK_clicked();
	void on_btnCancel_clicked();
	void on_cbAllSelect_toggled(bool checked);
	void on_rBtnAlarm_toggled(bool checked);
private:
	Ui::dlgAlarmType ui;
	int								m_iType;
	QMap<QCheckBox*, int>			m_mapCbBox;
	stGetSubAlarm					m_subAlarm;
	stGetSubDev						m_subDev;
};
#endif // WGTHISWND_H
