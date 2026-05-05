/********************************************************************************
** Form generated from reading UI file 'wgthiswnd.ui'
**
** Created by: Qt User Interface Compiler version 5.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WGTHISWND_H
#define UI_WGTHISWND_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_wgtHisWnd
{
public:
    QVBoxLayout *verticalLayout_2;
    QWidget *wgtWnd;
    QWidget *wgtControl;
    QVBoxLayout *verticalLayout;
    QGroupBox *groupBox_3;
    QVBoxLayout *verticalLayout_8;
    QHBoxLayout *horizontalLayout_16;
    QPushButton *btnPlay;
    QPushButton *btnStop;
    QPushButton *btnPause;
    QPushButton *btnSlow;
    QPushButton *btnFast;
    QHBoxLayout *horizontalLayout_17;
    QLabel *lblStartTime;
    QSlider *sliderPlayTime;
    QLabel *lblTotalTime;

    void setupUi(QWidget *wgtHisWnd)
    {
        if (wgtHisWnd->objectName().isEmpty())
            wgtHisWnd->setObjectName(QStringLiteral("wgtHisWnd"));
        wgtHisWnd->resize(403, 300);
        verticalLayout_2 = new QVBoxLayout(wgtHisWnd);
        verticalLayout_2->setSpacing(2);
        verticalLayout_2->setObjectName(QStringLiteral("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        wgtWnd = new QWidget(wgtHisWnd);
        wgtWnd->setObjectName(QStringLiteral("wgtWnd"));
        wgtWnd->setStyleSheet(QStringLiteral("background-color: rgb(39, 39, 39);"));

        verticalLayout_2->addWidget(wgtWnd);

        wgtControl = new QWidget(wgtHisWnd);
        wgtControl->setObjectName(QStringLiteral("wgtControl"));
        wgtControl->setMaximumSize(QSize(16777215, 65));
        verticalLayout = new QVBoxLayout(wgtControl);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        groupBox_3 = new QGroupBox(wgtControl);
        groupBox_3->setObjectName(QStringLiteral("groupBox_3"));
        verticalLayout_8 = new QVBoxLayout(groupBox_3);
        verticalLayout_8->setSpacing(5);
        verticalLayout_8->setObjectName(QStringLiteral("verticalLayout_8"));
        verticalLayout_8->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_16 = new QHBoxLayout();
        horizontalLayout_16->setObjectName(QStringLiteral("horizontalLayout_16"));
        btnPlay = new QPushButton(groupBox_3);
        btnPlay->setObjectName(QStringLiteral("btnPlay"));
        btnPlay->setEnabled(false);

        horizontalLayout_16->addWidget(btnPlay);

        btnStop = new QPushButton(groupBox_3);
        btnStop->setObjectName(QStringLiteral("btnStop"));
        btnStop->setEnabled(false);

        horizontalLayout_16->addWidget(btnStop);

        btnPause = new QPushButton(groupBox_3);
        btnPause->setObjectName(QStringLiteral("btnPause"));
        btnPause->setEnabled(false);

        horizontalLayout_16->addWidget(btnPause);

        btnSlow = new QPushButton(groupBox_3);
        btnSlow->setObjectName(QStringLiteral("btnSlow"));
        btnSlow->setEnabled(false);

        horizontalLayout_16->addWidget(btnSlow);

        btnFast = new QPushButton(groupBox_3);
        btnFast->setObjectName(QStringLiteral("btnFast"));
        btnFast->setEnabled(false);

        horizontalLayout_16->addWidget(btnFast);


        verticalLayout_8->addLayout(horizontalLayout_16);

        horizontalLayout_17 = new QHBoxLayout();
        horizontalLayout_17->setObjectName(QStringLiteral("horizontalLayout_17"));
        lblStartTime = new QLabel(groupBox_3);
        lblStartTime->setObjectName(QStringLiteral("lblStartTime"));

        horizontalLayout_17->addWidget(lblStartTime);

        sliderPlayTime = new QSlider(groupBox_3);
        sliderPlayTime->setObjectName(QStringLiteral("sliderPlayTime"));
        sliderPlayTime->setEnabled(false);
        sliderPlayTime->setOrientation(Qt::Horizontal);

        horizontalLayout_17->addWidget(sliderPlayTime);

        lblTotalTime = new QLabel(groupBox_3);
        lblTotalTime->setObjectName(QStringLiteral("lblTotalTime"));

        horizontalLayout_17->addWidget(lblTotalTime);


        verticalLayout_8->addLayout(horizontalLayout_17);


        verticalLayout->addWidget(groupBox_3);


        verticalLayout_2->addWidget(wgtControl);


        retranslateUi(wgtHisWnd);

        QMetaObject::connectSlotsByName(wgtHisWnd);
    } // setupUi

    void retranslateUi(QWidget *wgtHisWnd)
    {
        wgtHisWnd->setWindowTitle(QApplication::translate("wgtHisWnd", "Form", Q_NULLPTR));
        groupBox_3->setTitle(QApplication::translate("wgtHisWnd", "\345\275\225\345\203\217\346\222\255\346\224\276\346\216\247\345\210\266", Q_NULLPTR));
        btnPlay->setText(QApplication::translate("wgtHisWnd", "\346\222\255\346\224\276", Q_NULLPTR));
        btnStop->setText(QApplication::translate("wgtHisWnd", "\345\201\234\346\255\242", Q_NULLPTR));
        btnPause->setText(QApplication::translate("wgtHisWnd", "\346\232\202\345\201\234", Q_NULLPTR));
        btnSlow->setText(QApplication::translate("wgtHisWnd", "\345\277\253\351\200\200", Q_NULLPTR));
        btnFast->setText(QApplication::translate("wgtHisWnd", "\345\277\253\350\277\233", Q_NULLPTR));
        lblStartTime->setText(QApplication::translate("wgtHisWnd", "0", Q_NULLPTR));
        lblTotalTime->setText(QApplication::translate("wgtHisWnd", "0", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class wgtHisWnd: public Ui_wgtHisWnd {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WGTHISWND_H
