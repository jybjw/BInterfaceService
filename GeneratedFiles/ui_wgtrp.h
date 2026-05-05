/********************************************************************************
** Form generated from reading UI file 'wgtrp.ui'
**
** Created by: Qt User Interface Compiler version 5.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WGTRP_H
#define UI_WGTRP_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_wgtRp
{
public:
    QVBoxLayout *verticalLayout_2;
    QWidget *wgtBg;
    QVBoxLayout *verticalLayout;
    QWidget *wgtWnd;

    void setupUi(QWidget *wgtRp)
    {
        if (wgtRp->objectName().isEmpty())
            wgtRp->setObjectName(QStringLiteral("wgtRp"));
        wgtRp->resize(400, 300);
        wgtRp->setFocusPolicy(Qt::ClickFocus);
        wgtRp->setStyleSheet(QStringLiteral(""));
        verticalLayout_2 = new QVBoxLayout(wgtRp);
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName(QStringLiteral("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        wgtBg = new QWidget(wgtRp);
        wgtBg->setObjectName(QStringLiteral("wgtBg"));
        wgtBg->setFocusPolicy(Qt::ClickFocus);
        wgtBg->setStyleSheet(QStringLiteral("background-color: rgb(0, 0, 0);"));
        verticalLayout = new QVBoxLayout(wgtBg);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        verticalLayout->setContentsMargins(2, 2, 2, 2);
        wgtWnd = new QWidget(wgtBg);
        wgtWnd->setObjectName(QStringLiteral("wgtWnd"));
        wgtWnd->setStyleSheet(QStringLiteral(""));

        verticalLayout->addWidget(wgtWnd);


        verticalLayout_2->addWidget(wgtBg);


        retranslateUi(wgtRp);

        QMetaObject::connectSlotsByName(wgtRp);
    } // setupUi

    void retranslateUi(QWidget *wgtRp)
    {
        wgtRp->setWindowTitle(QApplication::translate("wgtRp", "Form", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class wgtRp: public Ui_wgtRp {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WGTRP_H
