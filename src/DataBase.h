#pragma once
#include <QString>
#include <QtSql>

class CDataBase
{
public:
	CDataBase(QString connectName);
	~CDataBase();

	bool connDB(QString connString);
	void closeDB();
	QSqlQuery queryDB(const QString &sql);
	QString m_connectName;
	QSqlDatabase m_dataBase;
private:
};

