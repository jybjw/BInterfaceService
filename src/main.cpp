#include "binterfacetesttool.h"
#include <QtWidgets/QApplication>
#include <QMessageBox>
#include "log.h"
#include "licensedlg.h"
#include "license_dll.h"

bool g_bLicenseOk = false;

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	do 
	{
		QString dstFile = QDir::currentPath() + "/BIT.key1";
		if (!VerifyKey1(dstFile.toLatin1().data()))
		{
			LicenseDlg  dlg;
			dlg.setWindowTitle(QString("Authorize"));
			dlg.setFixedSize(dlg.width(), dlg.height());
			dlg.exec();

			if (!g_bLicenseOk)
				return 0;
		}

		HANDLE hApplication = CreateMutex(NULL, TRUE, "Global\\binterafcetool.exe"); 
		if(GetLastError() == ERROR_ALREADY_EXISTS) 
		{
			QMessageBox::about(NULL, QStringLiteral("提示"), QStringLiteral("已有一个B接口服务程序实例在运行，请先关闭正在运行的程序实例！"));
			CloseHandle(hApplication);
			return 0;
		}

		
		BInterfaceTestTool		g_BInTool;

		g_BInTool.show();
		
		CloseHandle(hApplication);
		a.exec();
	} while (0);

	return 0;
}
