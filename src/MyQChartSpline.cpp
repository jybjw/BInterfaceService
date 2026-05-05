#include "MyQChartSpline.h"

MyQChartSpline::MyQChartSpline(QSqlQuery query, QStringList barSet, int colStart)
{
	m_setNumber = barSet.size();
	m_colStart = colStart;
	m_query = query;

	for (int i = 0; i < m_setNumber;++i)
	{
		setArray[i] = new QSplineSeries();
		QString tmp = barSet.at(i);
		setArray[i]->setName(tmp);
	}
}


MyQChartSpline::~MyQChartSpline()
{
	for (int i = 0; i < m_setNumber;++i)
	{
		delete setArray[i];
	}
}

void MyQChartSpline::InitAx()
{
	MyQChart::InitAx();

	for (int i = 0; i < m_setNumber;++i)
	{
		m_chartView->chart()->addSeries(setArray[i]);
		m_chart->setAxisX(m_axisX, setArray[i]);
		m_chart->setAxisY(m_axisY, setArray[i]);
	}
	m_chart->legend()->setVisible(true);					//设置图例为显示状态
	m_chart->legend()->setAlignment(Qt::AlignBottom);		//设置图例的显示位置在底部
	m_chartView->setRenderHints(QPainter::Antialiasing);	//抗锯齿
}

void MyQChartSpline::refreshDate()
{
	QVector<QPointF> points;//清空然后replace

	for (int i = 0; i < m_setNumber;++i)
	{
		setArray[i]->replace(points); //利用replace函数更新数据
	}

	int m = 0;
	while (m_query.next())
	{
		for (int i = 0; i < m_setNumber;++i)
		{
			int num = m_query.value(m_colStart + i).toInt();
			setArray[i]->append(m, float(num / 10));
		}
		str << (QString::number(m));
		m++;
	}
	m_maxX = m;
	m_chartView->chart()->update();
}

void MyQChartSpline::refreshAx()
{
	MyQChart::refrshAx(0, 0, m_maxX-1, 99);
}

void MyQChartSpline::setTitle(QString title)
{
	m_chart->setTitle(title);
}
