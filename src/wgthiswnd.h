#ifndef WGTHISWND_H
#define WGTHISWND_H
#include <QWidget>
#include "ui_wgthiswnd.h"
#include <QTimer>
#include "RtspTool.h"
#include "SipProcesser.h"
#include "log.h"
class CWgtHisWnd : public QWidget
{
	Q_OBJECT

public:
	CWgtHisWnd(QWidget *parent = 0);
	~CWgtHisWnd();

	void InitWidget();

	WId GetWindId();

	bool IsUse();

	int GetFileTotalTime(QString szStart, QString szEnd);

	void SetHistoryInfo(stHistoryVideo	*pInfo, CRtspTool		*hisTool);

	void StopPlayBack();
public slots:
	void slottimerout();
	void slotSliderMoved();

	void on_btnPlay_clicked();
	void on_btnFast_clicked();
	void on_btnPause_clicked();
	void on_btnStop_clicked();
	void on_btnSlow_clicked();
private:
	Ui::wgtHisWnd ui;

	stHistoryVideo	*m_pHisInfo;

	QTimer			m_timer;

	CRtspTool		*m_pHisTool;
	HWND			m_hWgtWnd;

	int				m_iSliderPosition;

	bool			m_bUse;
};
#endif // WGTHISWND_H
