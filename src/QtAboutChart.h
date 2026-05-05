#pragma once

#include <QLineSeries>
#include <QVBoxlayout>
#include <QHBoxlayout>
#include <QValueAxis>
#include <QtSql>
#include <QTimer>
#include <QString>
#include "MyQChartSpline.h"
#include "MyQChartLine.h"
#include "MyQChartBar.h"
#include "MyQChartPie.h"

QT_CHARTS_USE_NAMESPACE


class QtAboutChart : public QWidget
{
public:
	QtAboutChart(QWidget *parent, int chartType, QSqlQuery query, QStringList barSet, int colStart, QString Title);

	void InitLayout();
	void resizeToFit();
	void refreshData();
	void refreshAx();
	void setQuery(QSqlQuery query);
	void setColStart(int colStart);		//设置显示数据起始字段
	void setTitle(QString title);

	QVBoxLayout *m_layout;

public slots:
	void slotsTimerDeal();

	int m_chartType;
	QString m_Title;

private:

	QWidget *m_parent;

	//QChart *m_chart;
	//QChartView *m_chartView;

	MyQChartBar *m_Mychart;
	MyQChartLine *m_Mychart1;
	MyQChartPie *m_Mychart2;
	MyQChartSpline *m_Mychart3;

	QLineSeries *series;
	QHBoxLayout *m_hlayout1;
	QHBoxLayout *m_hlayout2;

	QValueAxis *m_axisX;
	QValueAxis *m_axisY;

	QTimer *timer;
	QWidget *widget;
};
