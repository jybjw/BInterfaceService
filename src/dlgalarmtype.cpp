#include "dlgalarmtype.h"

CDlgAlarmType::CDlgAlarmType(QDialog *parent)
	: QDialog(parent)
	, m_iType(0)
{
	ui.setupUi(this);

	m_mapCbBox[ui.cb0] = 0;
	m_mapCbBox[ui.cb1] = 1;

	m_mapCbBox[ui.cb2] = 2;
	m_mapCbBox[ui.cb8] = 8;

	m_mapCbBox[ui.cb9] = 9;
	m_mapCbBox[ui.cb10] = 10;

	m_mapCbBox[ui.cb11] = 11;
	m_mapCbBox[ui.cb16] = 16;
}

CDlgAlarmType::~CDlgAlarmType()
{

}

int CDlgAlarmType::GetAlarmType()
{
	return m_iType;
}

void CDlgAlarmType::GetSubAlarm(stGetSubAlarm *pAlarm)
{
	memcpy(pAlarm, &m_subAlarm, sizeof(stGetSubAlarm));
}

void CDlgAlarmType::GetSubDev(stGetSubDev *pDev)
{
	memcpy(pDev, &m_subDev, sizeof(stGetSubDev));
}

void CDlgAlarmType::SetDeviceList(map<string, stVecResource> &mapInfo)
{
	for(map<string, stVecResource>::iterator it = mapInfo.begin(); it != mapInfo.end(); it++)
	{
		for (int iRes = 0; iRes < it->second.nSubNum; iRes++)
		{
			ui.cmbDev->addItem(it->second.pResource[iRes].szName, it->second.pResource[iRes].szID);
		}
	}
}


void CDlgAlarmType::on_btnCancel_clicked()
{
	reject();
}

void CDlgAlarmType::on_btnOK_clicked()
{
	m_iType = ui.rBtnAlarm->isChecked()?0:1;

	if (0 == m_iType)
	{
		m_subAlarm.iCnt = 0;
		QMap<QCheckBox*,int>::iterator	it;
		for (it = m_mapCbBox.begin(); it != m_mapCbBox.end(); it++)
		{
			if (it.key()->isChecked())
			{
				m_subAlarm.iCnt++;
			}
		}

		m_subAlarm.Expires	= ui.edtExpireTime->text().toInt();
		
		m_subAlarm.pGetSubAlarmItem				= new stGetSubAlarmItem[m_subAlarm.iCnt];

		int  iCnt = 0;
		for (it = m_mapCbBox.begin(); it != m_mapCbBox.end(); it++)
		{
			if (it.key()->isChecked())
			{
				m_subAlarm.pGetSubAlarmItem[iCnt].nType	=  1<<it.value();
				sprintf_s(m_subAlarm.pGetSubAlarmItem[iCnt].szDevID, SG_DEVICE_CODE_LEN, "%s", ui.cmbDev->currentData(Qt::UserRole).toString().toStdString().c_str());
				iCnt++;
			}
		}
	}
	else if (1 == m_iType)
	{
		m_subDev.Expires	= ui.edtExpireTime->text().toInt();
		m_subDev.iCnt		= 1;
		m_subDev.pGetSubDevItem = new stGetSubDevItem[m_subDev.iCnt];
		sprintf_s(m_subDev.pGetSubDevItem[0].szDevID, SG_DEVICE_CODE_LEN, "%s", ui.cmbDev->currentData(Qt::UserRole).toString().toStdString().c_str());
	}
	accept();
}

void CDlgAlarmType::on_cbAllSelect_toggled(bool checked)
{
	QMap<QCheckBox*,int>::iterator	it;
	for (it = m_mapCbBox.begin(); it != m_mapCbBox.end(); it++)
	{
		it.key()->setCheckState(checked?Qt::Checked:Qt::Unchecked);
	}
}

void CDlgAlarmType::on_rBtnAlarm_toggled(bool checked)
{
	ui.frmAlarm->setEnabled(checked);
}