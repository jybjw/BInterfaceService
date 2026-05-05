#include "DataBase.h"
#include <QtSql>
#include <QtWidgets>
#include <QString>

CDataBase::CDataBase(QString connectName)
{
	m_connectName = connectName;

	/*查询系统支持的数据库驱动
	QStringList drivers = QSqlDatabase::drivers();
	foreach(QString driver, drivers)
		qDebug() << driver;
	*/
}


CDataBase::~CDataBase()
{
}


bool CDataBase::connDB(QString connString)
{
	m_dataBase = QSqlDatabase::addDatabase("QODBC", m_connectName);
	m_dataBase.setDatabaseName(connString);

	/*连接sql 2000*/
	bool ret = m_dataBase.open();
	return ret;
}

void CDataBase::closeDB()
{
	m_dataBase.close();
}

QSqlQuery CDataBase::queryDB(const QString &sql)
{
	QSqlQuery query(QSqlDatabase::database(m_connectName));

	query.exec(sql);
	return query;

}