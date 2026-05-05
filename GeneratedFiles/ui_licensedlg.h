/********************************************************************************
** Form generated from reading UI file 'licensedlg.ui'
**
** Created by: Qt User Interface Compiler version 5.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LICENSEDLG_H
#define UI_LICENSEDLG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LicenseDlg
{
public:
    QWidget *horizontalLayoutWidget;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *key0Button;
    QSpacerItem *horizontalSpacer;
    QPushButton *licenseButton;
    QSpacerItem *horizontalSpacer_3;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QLabel *label;

    void setupUi(QDialog *LicenseDlg)
    {
        if (LicenseDlg->objectName().isEmpty())
            LicenseDlg->setObjectName(QStringLiteral("LicenseDlg"));
        LicenseDlg->resize(381, 216);
        LicenseDlg->setSizeGripEnabled(false);
        horizontalLayoutWidget = new QWidget(LicenseDlg);
        horizontalLayoutWidget->setObjectName(QStringLiteral("horizontalLayoutWidget"));
        horizontalLayoutWidget->setGeometry(QRect(0, 120, 381, 51));
        horizontalLayout = new QHBoxLayout(horizontalLayoutWidget);
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);

        key0Button = new QPushButton(horizontalLayoutWidget);
        key0Button->setObjectName(QStringLiteral("key0Button"));

        horizontalLayout->addWidget(key0Button);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        licenseButton = new QPushButton(horizontalLayoutWidget);
        licenseButton->setObjectName(QStringLiteral("licenseButton"));

        horizontalLayout->addWidget(licenseButton);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_3);

        verticalLayoutWidget = new QWidget(LicenseDlg);
        verticalLayoutWidget->setObjectName(QStringLiteral("verticalLayoutWidget"));
        verticalLayoutWidget->setGeometry(QRect(0, 40, 381, 51));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(verticalLayoutWidget);
        label->setObjectName(QStringLiteral("label"));
        label->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(label);


        retranslateUi(LicenseDlg);

        QMetaObject::connectSlotsByName(LicenseDlg);
    } // setupUi

    void retranslateUi(QDialog *LicenseDlg)
    {
        LicenseDlg->setWindowTitle(QApplication::translate("LicenseDlg", "Dialog", Q_NULLPTR));
        key0Button->setText(QApplication::translate("LicenseDlg", "\345\257\274\345\207\272key", Q_NULLPTR));
        licenseButton->setText(QApplication::translate("LicenseDlg", "\345\257\274\345\205\245license", Q_NULLPTR));
        label->setText(QApplication::translate("LicenseDlg", "license\346\216\210\346\235\203\345\244\261\350\264\245\357\274\201\350\257\267\345\257\274\345\207\272key\346\226\207\344\273\266\344\272\244\345\216\202\345\256\266\346\216\210\346\235\203.", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class LicenseDlg: public Ui_LicenseDlg {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LICENSEDLG_H
