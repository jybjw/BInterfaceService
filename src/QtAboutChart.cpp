#include "QtAboutChart.h"
#include <QDebug>


QtAboutChart::QtAboutChart(QWidget *parent, int chartType, QSqlQuery query, QStringList barSet,int colStart, QString Title)
{
	m_parent = parent;
	m_chartType = chartType;
	m_Title = Title;

	if (m_chartType == 0)
		m_Mychart = new MyQChartBar(query, barSet, colStart);
	if (m_chartType == 1)
		m_Mychart1 = new MyQChartLine(query, barSet, colStart);
	if (m_chartType == 2)
		m_Mychart2 = new MyQChartPie(query, barSet, colStart);
	if (m_chartType == 3)
		m_Mychart3 = new MyQChartSpline(query, barSet, colStart);

	InitLayout();

	if (m_chartType == 0)
		m_Mychart->InitAx();
	if (m_chartType == 1)
		m_Mychart1->InitAx();
	if (m_chartType == 2)
		m_Mychart2->InitAx();
	if (m_chartType == 3)
		m_Mychart3->InitAx();

	//SetTimer(1000);
}

void QtAboutChart::setColStart(int colStart)
{
	if (m_chartType == 0)
		m_Mychart->m_colStart = colStart;
	if (m_chartType == 1)
		m_Mychart1->m_colStart = colStart;
	if (m_chartType == 2)
		m_Mychart2->m_colStart = colStart;
	if (m_chartType == 3)
		m_Mychart3->m_colStart = colStart;
}


void QtAboutChart::resizeToFit()
{
	QChartView *myChart;
	if (m_chartType == 0)
		myChart = m_Mychart->getView();
	if (m_chartType == 1)
		myChart = m_Mychart1->getView();
	if (m_chartType == 2)
		myChart = m_Mychart2->getView();
	if (m_chartType == 3)
		myChart = m_Mychart3->getView();
	myChart->resize(m_parent->width(), m_parent->height());
}

void QtAboutChart::InitLayout()
{
	//指针置空
	m_layout = NULL;

	//在mainWindow中的widget中展示
	m_layout = new QVBoxLayout();
	QChartView *myChart;
	if (m_chartType == 0)
	{
		m_Mychart->setTitlrText(m_Title);
		myChart = m_Mychart->getView();
	}
	if (m_chartType == 1)
	{
		m_Mychart1->setTitlrText(m_Title);
		myChart = m_Mychart1->getView();
	}
	if (m_chartType == 2)
	{
		m_Mychart2->setTitlrText(m_Title);
		myChart = m_Mychart2->getView();
	}
	if (m_chartType == 3)
	{
		m_Mychart3->setTitlrText(m_Title);
		myChart = m_Mychart3->getView();
	}
	myChart->resize(m_parent->width(),m_parent->height());
	m_layout->addWidget(myChart);
	m_parent->setLayout(m_layout);	
}


void QtAboutChart::refreshData()
{
	if (m_chartType == 0)
		m_Mychart->refreshDate();
	if (m_chartType == 1)
		m_Mychart1->refreshDate();
	if (m_chartType == 2)
		m_Mychart2->refreshDate();
	if (m_chartType == 3)
		m_Mychart3->refreshDate();
}

void QtAboutChart::refreshAx()
{
	if (m_chartType == 0)
		m_Mychart->refreshAx();
	if (m_chartType == 1)
		m_Mychart1->refreshAx();
	if (m_chartType == 2)
		m_Mychart2->refreshAx();
	if (m_chartType == 3)
		m_Mychart3->refreshAx();

}

void QtAboutChart::setTitle(QString title)
{
	if (m_chartType == 0)
		m_Mychart->setTitle(title);
	if (m_chartType == 1)
		m_Mychart1->setTitle(title);
	if (m_chartType == 2)
		m_Mychart2->setTitle(title);
	if (m_chartType == 3)
		m_Mychart3->setTitle(title);
}

void QtAboutChart::setQuery(QSqlQuery query)
{
	if (m_chartType == 0)
		m_Mychart->m_query= query;
	if (m_chartType == 1)
		m_Mychart1->m_query = query;
	if (m_chartType == 2)
		m_Mychart2->m_query = query;
	if (m_chartType == 3)
		m_Mychart3->m_query = query;

}