#pragma once
#include <QBarSet>
#include <QBarSeries>
#include <QBarCategoryAxis>
#include <QtSql>
#include "MyQChart.h"


class MyQChartBar :
	public MyQChart
{
public:
	MyQChartBar(QSqlQuery query, QStringList barSet, int colStart);
	virtual ~MyQChartBar();

	virtual	void InitAx();			//初始化坐标轴
	virtual	void InitDate();		//初始化数据
	virtual	void refreshDate();		//刷新数据
	virtual void refreshAx();		//刷新坐标轴
	void setTitle(QString title);

	QSqlQuery m_query;
	int m_colStart;
private:
	QBarSet *setArray[10];
	QStringList str;
	QBarSeries * series;
	QBarCategoryAxis * m_axisx;

	int m_setNumber;
};


