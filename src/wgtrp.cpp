#include "wgtrp.h"
#include <QMouseEvent>
#include "SGSDK_Constant.h"

CWgtRp::CWgtRp(QWidget *parent /* = NULL */)
	:QWidget(parent)
	, m_pRp(NULL)
{
	ui.setupUi(this);

	m_pCloseRp = m_menu.addAction(QStringLiteral("¹Ø±ÕÊÓÆµ"));
	connect(&m_menu, SIGNAL(triggered(QAction*)), this, SLOT(slot_menuTriggered(QAction*)));
	installEventFilter(this);
	installEventFilter(ui.wgtWnd);
	setAttribute(Qt::WA_Hover, true);
}


CWgtRp::~CWgtRp()
{
	if (!m_strDev.isEmpty())
	{
		slot_menuTriggered(NULL);
	}
}

WId CWgtRp::WinID()
{
	return ui.wgtWnd->winId();
}

bool CWgtRp::IsUse()
{
	return (!m_strDev.isEmpty());
}

void CWgtRp::SetRpInfo(CRealPlay *pRp, QString sDev, QString sUacID)
{
	m_pRp = pRp;
	m_strDev = sDev;
	m_strUacID = sUacID;
}

void CWgtRp::slot_menuTriggered(QAction* action)
{
	stStopRealPlay srp;
	sprintf_s(srp.szUacID,SG_DEVICE_CODE_LEN,"%s",m_strUacID.toStdString().c_str());
	sprintf_s(srp.szDevID,SG_DEVICE_CODE_LEN,"%s",m_strDev.toStdString().c_str());

	m_pRp->StopRealPlay(&srp);

	m_strDev.clear();

	ui.wgtWnd->repaint();
}

void CWgtRp::mousePressEvent(QMouseEvent *event)
{
	if (event->button() == Qt::RightButton)
	{
		m_pCloseRp->setEnabled(!m_strDev.isEmpty());
		m_menu.popup(event->globalPos());
	}
	else if (event->button() == Qt::LeftButton)
	{
		emit focusEvent(m_strDev, this);

		//todo
		if (!m_strDev.isEmpty())
		{
			emit signalPTZControl(GetPTZCmdByPos(event->pos().x(), event->pos().y(), true));
		}
	}
}

void CWgtRp::mouseReleaseEvent(QMouseEvent * event)
{
	if (event->button() == Qt::LeftButton)
	{
		if (!m_strDev.isEmpty())
		{
			emit signalPTZControl(GetPTZCmdByPos(event->pos().x(), event->pos().y(), false));
		}
	}
}

int CWgtRp::GetPTZCmdByPos(int x, int y, bool bPress)
{
	int sp = 0;

	int iWidth = rect().width();
	int iHeight = rect().height();

	if (x < iWidth/3)
	{
		if (y < iHeight/3)
		{
			sp = bPress?SG_SDK_UP_LEFT_ON:SG_SDK_UP_LEFT_OFF;
		}
		else if (y > iHeight/3 && y < iHeight*2/3)
		{
			sp = bPress?SG_SDK_LEFT_ON:SG_SDK_LEFT_OFF;
		} 
		else
		{
			sp = bPress?SG_SDK_DOWN_LEFT_ON:SG_SDK_DOWN_LEFT_OFF;
		}
	}
	else if (x > iWidth/3 && x < iWidth*2/3)
	{
		if (y < iHeight/3)
		{
			sp = bPress?SG_SDK_UP_ON:SG_SDK_UP_OFF;
		}
		// 		else if (y > iHeight/3 && y < iHeight*2/3)
		// 		{
		// 			sp = Qt::SizeHorCursor;
		// 		} 
		else
		{
			sp = bPress?SG_SDK_DOWN_ON:SG_SDK_DOWN_OFF;
		}
	}
	else
	{
		if (y < iHeight/3)
		{
			sp = bPress?SG_SDK_UP_RIGHT_ON:SG_SDK_UP_RIGHT_OFF;
		}
		else if (y > iHeight/3 && y < iHeight*2/3)
		{
			sp = bPress?SG_SDK_RIGHT_ON:SG_SDK_RIGHT_OFF;
		} 
		else
		{
			sp = bPress?SG_SDK_DOWN_RIGHT_ON:SG_SDK_DOWN_RIGHT_OFF;
		}
	}

	return sp;
}

Qt::CursorShape CWgtRp::GetShapeByPos(int x, int y)
{
	Qt::CursorShape sp = Qt::ArrowCursor;

	int iWidth = rect().width();
	int iHeight = rect().height();

	if (x < iWidth/3)
	{
		if (y < iHeight/3)
		{
			sp = Qt::SizeFDiagCursor;
		}
		else if (y > iHeight/3 && y < iHeight*2/3)
		{
			sp = Qt::SizeHorCursor;
		} 
		else
		{
			sp = Qt::SizeBDiagCursor;
		}
	}
	else if (x > iWidth/3 && x < iWidth*2/3)
	{
		if (y < iHeight/3)
		{
			sp = Qt::SizeVerCursor;
 		}
// 		else if (y > iHeight/3 && y < iHeight*2/3)
// 		{
// 			sp = Qt::SizeHorCursor;
// 		} 
		else
		{
			sp = Qt::SizeVerCursor;
		}
	}
	else
	{
		if (y < iHeight/3)
		{
			sp = Qt::SizeBDiagCursor;
		}
		else if (y > iHeight/3 && y < iHeight*2/3)
		{
			sp = Qt::SizeHorCursor;
		} 
		else
		{
			sp = Qt::SizeFDiagCursor;
		}
	}

	return sp;
}

void CWgtRp::SetMyFocus(bool bFocus)
{
	QString sTyle = bFocus?QString("#wgtBg{border:2px solid red;background-color: rgb(0, 0, 0);}"):QString("background-color: rgb(0, 0, 0);");
	ui.wgtBg->setStyleSheet(sTyle);
}

bool CWgtRp::eventFilter(QObject *obj, QEvent *event)
{
	if (event->type() == QEvent::HoverMove && !m_strDev.isEmpty())
	{
		QPoint po = this->cursor().pos();
		QPoint p1 = ui.wgtWnd->pos();
		int x = this->mapToGlobal(p1).x(); 
		int y =  this->mapToGlobal(p1).y();

		unsetCursor();
		QCursor s = QCursor();
		s.setShape(GetShapeByPos(po.x() - x, po.y()- y));
		this->setCursor(s);
		//event->accept();
		return true;
	}
	return QWidget::eventFilter(obj, event);
}