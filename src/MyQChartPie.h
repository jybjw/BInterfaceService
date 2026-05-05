#pragma once
#include "MyQChart.h"
#include <QPieSeries>
#include <QPieSlice>

class MyQChartPie :
	public MyQChart
{
public:
	MyQChartPie(QSqlQuery query, QStringList barSet, int colStart);
	virtual ~MyQChartPie();
	virtual	void InitAx();			//初始化坐标轴
	virtual	void InitDate();		//初始化数据
	virtual	void refreshDate();		//刷新数据
	virtual void refreshAx();		//刷新坐标轴;
	void setTitle(QString title);
	QSqlQuery m_query;
	int m_colStart;
private:
	QPieSlice *setArray[10];
	QStringList str;
	QPieSeries * series;
	int m_setNumber;
};
