#ifndef LICENSEDLG_H
#define LICENSEDLG_H

#include <QDialog>
#include <QMessageBox>
#include <QFileDialog>
#include <QProcess>
#include <QDebug>

namespace Ui {
class LicenseDlg;
}

class LicenseDlg : public QDialog
{
    Q_OBJECT

public:
    explicit LicenseDlg(QWidget *parent = 0);
    ~LicenseDlg();

private slots:
    //导出key0文件
    void on_key0Button_clicked();

    //导入key1文件
    void on_licenseButton_clicked();

private:
    Ui::LicenseDlg *ui;
};

#endif // LICENSEDLG_H
