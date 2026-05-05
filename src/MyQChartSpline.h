#pragma once
#include <QSplineSeries>
#include "MyQChart.h"


class MyQChartSpline :
	public MyQChart
{
public:
	MyQChartSpline(QSqlQuery query, QStringList barSet, int colStart);
	virtual ~MyQChartSpline();
	virtual	void InitAx();			//初始化坐标轴
	virtual	void refreshDate();		//刷新数据
	virtual void refreshAx();		//刷新坐标轴
	void setTitle(QString title);

	template <typename A_Val, typename B_Val>void addDate(A_Val valX, B_Val valY);
	QSqlQuery m_query;
	int m_colStart;
private:
	QStringList str;
	QSplineSeries * setArray[10];
	int m_setNumber;
	int m_maxX;
};

template <typename A_Val, typename B_Val>
void MyQChartSpline::addDate(A_Val valX, B_Val valY)
{
	series->append(valX, valY);
	m_chartView->chart()->update();
}
