#pragma once
#include "MyQChart.h"
#include <QLineSeries>

class MyQChartLine :
	public MyQChart
{
public:
	MyQChartLine(QSqlQuery query, QStringList barSet, int colStart);
	virtual ~MyQChartLine();
	virtual	void InitAx();			//初始化坐标轴
	virtual	void refreshDate();		//刷新数据
	virtual void refreshAx();		//刷新坐标轴
	void setTitle(QString title);

	template <typename A_Val, typename B_Val>void addDate(A_Val valX, B_Val valY);
	QSqlQuery m_query;
	int m_colStart;
private:
	QStringList str;
	QLineSeries * setArray[10];
	int m_setNumber;
	int m_maxX;
};

template <typename A_Val, typename B_Val>
void MyQChartLine::addDate(A_Val valX, B_Val valY)
{
	series->append(valX, valY);
	m_chartView->chart()->update();
}
