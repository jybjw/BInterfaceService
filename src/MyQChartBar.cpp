#include "MyQChartBar.h"
#include <QDebug>


MyQChartBar::MyQChartBar(QSqlQuery query, QStringList barSet, int colStart)
{
	m_setNumber = barSet.size();
	m_colStart = colStart;
	m_query = query;

	series = new QBarSeries();

	for (int i = 0; i< m_setNumber;++i)
	{
		QString tmp = barSet.at(i);
		setArray[i]= new QBarSet(tmp);
		series->append(setArray[i]);
	}
}


MyQChartBar::~MyQChartBar()
{
	for (int i = 0; i < m_setNumber;++i)
	{
		delete setArray[i];
	}
	delete series;
}

void MyQChartBar::InitDate()
{
	int m = 0;

	while (m_query.next())
	{
		for (int i = 0; i < m_setNumber;++i)
		{
			int num = m_query.value(m_colStart + i).toInt();
			setArray[i]->append(num/10);
		}
		str<<(QString::number(m));
		m++;
	}
	m_chartView->chart()->update();
}

void MyQChartBar::InitAx()
{
		InitDate();
		m_chart->addSeries(series);
		m_chart->setTitle(m_Title);
		m_chart->setAnimationOptions(QChart::SeriesAnimations);

		QBarCategoryAxis * axisx = new QBarCategoryAxis();
		m_axisx = axisx;
		axisx->append(str);
		m_chart->createDefaultAxes();
		m_chart->setAxisX(axisx);

		m_chart->legend()->setVisible(true);					//设置图例为显示状态
		m_chart->legend()->setAlignment(Qt::AlignBottom);		//设置图例的显示位置在底部

		m_chartView->setRenderHints(QPainter::Antialiasing);	//抗锯齿
}

void MyQChartBar::refreshDate()
{
	//修改数据
	int m = 0;
	for (int i = 0; i < m_setNumber;++i)
	{
		for(int j=0;j<setArray[i]->count();j++)
			setArray[i]->remove(m);
	}
	str.clear();
	
	m = 0;
	while (m_query.next())
	{
		for (int i = 0; i < m_setNumber;++i)
		{
			int num = m_query.value(m_colStart+i).toInt();
			setArray[i]->append(num);
		}
		str << (QString::number(m));
		m++;
	}
	m_chartView->chart()->update();
}

void MyQChartBar::refreshAx()
{
	m_axisx->clear();
	m_axisx->append(str);
	MyQChart::refreshAx();
}

void MyQChartBar::setTitle(QString title)
{
	m_chart->setTitle(title);
}

