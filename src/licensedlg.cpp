#include "licensedlg.h"
#include "ui_licensedlg.h"
#include "license_dll.h"

extern bool g_bLicenseOk;

LicenseDlg::LicenseDlg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LicenseDlg)
{
    ui->setupUi(this);

    ui->label->setStyleSheet("font-size50:px;color:red");
}

LicenseDlg::~LicenseDlg()
{
    delete ui;
}
//导出key0文件
void LicenseDlg::on_key0Button_clicked()
{
	QString dirpath = QFileDialog::getSaveFileName(this, "save", "BIT.key0");
	//QString dirpath = QFileDialog::getExistingDirectory(this, QString("文件夹选择"));
	QString dstFile = dirpath;//+"/BIT.key0";

    char srcFile[256]={0};
    if(!GenerateKey0(srcFile, 256))
    {
        ui->label->setText("key文件生成失败!");
    }

	//目标文件已存在则删除
	if (QFile::exists(dstFile))
		QFile::remove(dstFile);

	//拷贝到目标目录
    if(!QFile::copy(srcFile, dstFile))
    {
		ui->label->setText("key文件导出失败!");
    }
	
	//删除中间文件
	QFile::remove(srcFile);

	return;
}

//导入key1文件
void LicenseDlg::on_licenseButton_clicked()
{
    QString srcFile = QFileDialog::getOpenFileName(NULL, "请选择license文件", "", "Key(*.key1)");
    if (srcFile.isEmpty())
    {
        return;
    }

    QString dstFile = QDir::currentPath() +"/BIT.key1";

    //目标文件已存在则删除
    if(QFile::exists(dstFile))
        QFile::remove(dstFile);

    //拷贝到目标目录
    if(!QFile::copy(srcFile, dstFile))
    {
		ui->label->setText("导入license失败!");
        return;
    }

	//验证
	if (!VerifyKey1(dstFile.toLatin1().data()))
	{
		ui->label->setText("无效license文件!");
		return;
	}

	ui->label->setText("授权成功!");
	g_bLicenseOk = true;

	return;
}
