#ifndef __WGTRP_H__
#define __WGTRP_H__
#include <QWidget>
#include <QMenu>
#include "ui_wgtrp.h"
#include "log.h"
#include "SipProcesser.h"
#include "RealPlay.h"
#include <QCursor>

class CWgtRp:public QWidget
{
	Q_OBJECT
public:
	CWgtRp(QWidget *parent = NULL);
	~CWgtRp();

	WId WinID();
	bool IsUse();

	void SetRpInfo(CRealPlay *pRp, QString sDev, QString sUacID);

	Qt::CursorShape GetShapeByPos(int x, int y);
	int GetPTZCmdByPos(int x, int y, bool bPress);

	void SetMyFocus(bool bFocus);
protected:
	bool eventFilter(QObject *obj, QEvent *event);
	virtual void mousePressEvent(QMouseEvent *event);
	virtual void mouseReleaseEvent(QMouseEvent * event);
signals:
	void focusEvent(QString sDev, QWidget *pWgt);
	void signalPTZControl(int iPtzCmd);
public slots:
	void slot_menuTriggered(QAction* action);
private:
	Ui::wgtRp		ui;

	CRealPlay		*m_pRp;

	QString			m_strDev;
	QString			m_strUacID;
	QMenu				m_menu;
	QAction				*m_pCloseRp;
};
#endif //__WGTRP_H__
