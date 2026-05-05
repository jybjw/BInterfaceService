#include <QDateTime>
#include "wgthiswnd.h"

CWgtHisWnd::CWgtHisWnd(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);

	InitWidget();
}

CWgtHisWnd::~CWgtHisWnd()
{
	if (m_bUse)
	{
		m_bUse = false;
		StopPlayBack();
	}
}

void CWgtHisWnd::InitWidget()
{
	connect(&m_timer, SIGNAL(timeout()), this, SLOT(slottimerout()));
	m_timer.setInterval(1000);

	connect(ui.sliderPlayTime, SIGNAL(sliderReleased()), this, SLOT(slotSliderMoved()));

	m_hWgtWnd = (HWND)ui.wgtWnd->winId();

	m_bUse = false;
}

WId CWgtHisWnd::GetWindId()
{
	return (WId)m_hWgtWnd;
}

bool CWgtHisWnd::IsUse()
{
	return m_bUse;
}

int CWgtHisWnd::GetFileTotalTime(QString szStart, QString szEnd)
{
	QDateTime dtStart = QDateTime::fromString(szStart, "yyyy-MM-ddThh:mm:ssZ");
	QDateTime dtEnd = QDateTime::fromString(szEnd, "yyyy-MM-ddThh:mm:ssZ");
	return dtStart.secsTo(dtEnd);
}

void CWgtHisWnd::SetHistoryInfo(stHistoryVideo *pInfo, CRtspTool		*hisTool)
{
	m_pHisInfo = pInfo;
	m_pHisTool = hisTool;

	m_bUse = true;

	int iTotal = GetFileTotalTime(QString(pInfo->szBeginTime), QString(pInfo->szEndTime));
	ui.lblTotalTime->setText(QString::number(iTotal));

	ui.sliderPlayTime->setMaximum(iTotal);
	ui.sliderPlayTime->setMinimum(0);
	m_iSliderPosition = 0;

	ui.btnFast->setEnabled(true);
	ui.btnPause->setEnabled(true);
	ui.btnSlow->setEnabled(true);
	ui.btnStop->setEnabled(true);
	ui.sliderPlayTime->setEnabled(true);
	m_timer.start();
}

void CWgtHisWnd::StopPlayBack()
{
	if (m_bUse)
	{
		on_btnStop_clicked();
	}
}

void CWgtHisWnd::slottimerout()
{
	m_iSliderPosition++;
	ui.sliderPlayTime->setSliderPosition(m_iSliderPosition);
}

void CWgtHisWnd::on_btnPlay_clicked()
{
	ui.btnPlay->setEnabled(false);
	ui.btnPause->setEnabled(true);
	m_pHisTool->OptionHistoryPlay(m_hWgtWnd, EM_HISTORY_PLAY);
	m_timer.start();
}

void CWgtHisWnd::on_btnFast_clicked()
{
	m_pHisTool->OptionHistoryPlay(m_hWgtWnd, EM_HISTORY_FAST);
}

void CWgtHisWnd::on_btnPause_clicked()
{
	ui.btnPlay->setEnabled(true);
	ui.btnPause->setEnabled(false);
	m_pHisTool->OptionHistoryPlay(m_hWgtWnd, EM_HISTORY_PAUSE);
	m_timer.stop();
}
void CWgtHisWnd::on_btnStop_clicked()
{
	ui.btnFast->setEnabled(false);
	ui.btnPause->setEnabled(false);
	ui.btnPlay->setEnabled(false);
	ui.btnSlow->setEnabled(false);
	ui.btnStop->setEnabled(false);
	ui.sliderPlayTime->setEnabled(false);
	ui.sliderPlayTime->setSliderPosition(0);
	ui.lblTotalTime->setText(QString::number(0));

	m_timer.stop();
	m_bUse = false;
	m_pHisTool->OptionHistoryPlay(m_hWgtWnd, EM_HISTORY_STOP);
}
void CWgtHisWnd::on_btnSlow_clicked()
{
	m_pHisTool->OptionHistoryPlay(m_hWgtWnd, EM_HISTORY_SLOW);
}

void CWgtHisWnd::slotSliderMoved()
{
	int iTotal = ui.lblTotalTime->text().toInt();
	int iVal = ui.sliderPlayTime->sliderPosition();
	CLog::GetInstance()->Print("slider pos:%d", iVal);
	if (iVal > 0 && iVal <= iTotal)
	{
		float fpos = (float)iVal/(float)iTotal;
		m_pHisTool->OptionHistoryPlay(m_hWgtWnd, EM_HISTORY_PLAYBYPOS,  fpos);
		m_iSliderPosition = iVal;
	}
}
	