#include "MyQChartPie.h"



MyQChartPie::MyQChartPie(QSqlQuery query, QStringList barSet, int colStart)
{
	m_setNumber = barSet.size();
	m_colStart = colStart;
	m_query = query;
	m_query.next();

	for (int i = 0; i< m_setNumber;++i)
	{
		QString tmp = barSet.at(i);
		int num = m_query.value(m_colStart + i).toInt();
		setArray[i] = new QPieSlice(tmp,num);
	}
	series = new QPieSeries();

}


MyQChartPie::~MyQChartPie()
{
	delete series;
}

void  MyQChartPie::InitAx()
{
	InitDate();
	m_chart->addSeries(series);
	m_chart->setTitle(m_Title);

	m_chartView->setRenderHint(QPainter::Antialiasing);
}

void MyQChartPie::InitDate()
{
	QList<QPieSlice*> sliceList;

	for (int i = 0; i< m_setNumber;++i)
	{
		sliceList << setArray[i];
	}

	series->append(sliceList);
	series->setLabelsVisible();
}

void MyQChartPie::refreshDate()
{
	QList<QPieSlice*> sliceList;

	for (int i = 0; i< m_setNumber;++i)
	{
		int num = m_query.value(m_colStart + i).toInt();
		setArray[i]->setValue(num);
	}
}

void MyQChartPie::refreshAx()
{
	MyQChart::refreshAx();
}

void MyQChartPie::setTitle(QString title)
{
	m_chart->setTitle(title);
}