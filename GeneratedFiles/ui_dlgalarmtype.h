/********************************************************************************
** Form generated from reading UI file 'dlgalarmtype.ui'
**
** Created by: Qt User Interface Compiler version 5.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLGALARMTYPE_H
#define UI_DLGALARMTYPE_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_dlgAlarmType
{
public:
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_3;
    QRadioButton *rBtnAlarm;
    QRadioButton *rBtnStatus;
    QHBoxLayout *horizontalLayout_4;
    QSpacerItem *horizontalSpacer_4;
    QLabel *label;
    QComboBox *cmbDev;
    QHBoxLayout *horizontalLayout_19;
    QSpacerItem *horizontalSpacer_5;
    QLabel *label_11;
    QLineEdit *edtExpireTime;
    QFrame *frmAlarm;
    QVBoxLayout *verticalLayout;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QCheckBox *cb0;
    QCheckBox *cb1;
    QCheckBox *cb2;
    QCheckBox *cb8;
    QCheckBox *cb9;
    QCheckBox *cb10;
    QCheckBox *cb11;
    QCheckBox *cb16;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout;
    QCheckBox *cbAllSelect;
    QSpacerItem *horizontalSpacer_2;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *btnOK;
    QPushButton *btnCancel;

    void setupUi(QDialog *dlgAlarmType)
    {
        if (dlgAlarmType->objectName().isEmpty())
            dlgAlarmType->setObjectName(QStringLiteral("dlgAlarmType"));
        dlgAlarmType->resize(227, 220);
        verticalLayout_2 = new QVBoxLayout(dlgAlarmType);
        verticalLayout_2->setSpacing(5);
        verticalLayout_2->setObjectName(QStringLiteral("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(5);
        horizontalLayout_3->setObjectName(QStringLiteral("horizontalLayout_3"));
        rBtnAlarm = new QRadioButton(dlgAlarmType);
        rBtnAlarm->setObjectName(QStringLiteral("rBtnAlarm"));
        rBtnAlarm->setChecked(true);

        horizontalLayout_3->addWidget(rBtnAlarm);

        rBtnStatus = new QRadioButton(dlgAlarmType);
        rBtnStatus->setObjectName(QStringLiteral("rBtnStatus"));

        horizontalLayout_3->addWidget(rBtnStatus);


        verticalLayout_2->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QStringLiteral("horizontalLayout_4"));
        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_4);

        label = new QLabel(dlgAlarmType);
        label->setObjectName(QStringLiteral("label"));

        horizontalLayout_4->addWidget(label);

        cmbDev = new QComboBox(dlgAlarmType);
        cmbDev->setObjectName(QStringLiteral("cmbDev"));

        horizontalLayout_4->addWidget(cmbDev);


        verticalLayout_2->addLayout(horizontalLayout_4);

        horizontalLayout_19 = new QHBoxLayout();
        horizontalLayout_19->setObjectName(QStringLiteral("horizontalLayout_19"));
        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_19->addItem(horizontalSpacer_5);

        label_11 = new QLabel(dlgAlarmType);
        label_11->setObjectName(QStringLiteral("label_11"));

        horizontalLayout_19->addWidget(label_11);

        edtExpireTime = new QLineEdit(dlgAlarmType);
        edtExpireTime->setObjectName(QStringLiteral("edtExpireTime"));

        horizontalLayout_19->addWidget(edtExpireTime);


        verticalLayout_2->addLayout(horizontalLayout_19);

        frmAlarm = new QFrame(dlgAlarmType);
        frmAlarm->setObjectName(QStringLiteral("frmAlarm"));
        frmAlarm->setFrameShape(QFrame::StyledPanel);
        frmAlarm->setFrameShadow(QFrame::Raised);
        verticalLayout = new QVBoxLayout(frmAlarm);
        verticalLayout->setSpacing(5);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        groupBox = new QGroupBox(frmAlarm);
        groupBox->setObjectName(QStringLiteral("groupBox"));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setSpacing(5);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        cb0 = new QCheckBox(groupBox);
        cb0->setObjectName(QStringLiteral("cb0"));

        gridLayout->addWidget(cb0, 0, 0, 1, 1);

        cb1 = new QCheckBox(groupBox);
        cb1->setObjectName(QStringLiteral("cb1"));

        gridLayout->addWidget(cb1, 0, 1, 1, 1);

        cb2 = new QCheckBox(groupBox);
        cb2->setObjectName(QStringLiteral("cb2"));

        gridLayout->addWidget(cb2, 0, 2, 1, 1);

        cb8 = new QCheckBox(groupBox);
        cb8->setObjectName(QStringLiteral("cb8"));

        gridLayout->addWidget(cb8, 1, 0, 1, 1);

        cb9 = new QCheckBox(groupBox);
        cb9->setObjectName(QStringLiteral("cb9"));

        gridLayout->addWidget(cb9, 1, 1, 1, 1);

        cb10 = new QCheckBox(groupBox);
        cb10->setObjectName(QStringLiteral("cb10"));

        gridLayout->addWidget(cb10, 1, 2, 1, 1);

        cb11 = new QCheckBox(groupBox);
        cb11->setObjectName(QStringLiteral("cb11"));

        gridLayout->addWidget(cb11, 2, 0, 1, 1);

        cb16 = new QCheckBox(groupBox);
        cb16->setObjectName(QStringLiteral("cb16"));

        gridLayout->addWidget(cb16, 2, 1, 1, 1);

        horizontalSpacer = new QSpacerItem(75, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer, 2, 2, 1, 1);


        verticalLayout->addWidget(groupBox);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        cbAllSelect = new QCheckBox(frmAlarm);
        cbAllSelect->setObjectName(QStringLiteral("cbAllSelect"));

        horizontalLayout->addWidget(cbAllSelect);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(horizontalLayout);


        verticalLayout_2->addWidget(frmAlarm);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QStringLiteral("horizontalLayout_2"));
        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_3);

        btnOK = new QPushButton(dlgAlarmType);
        btnOK->setObjectName(QStringLiteral("btnOK"));

        horizontalLayout_2->addWidget(btnOK);

        btnCancel = new QPushButton(dlgAlarmType);
        btnCancel->setObjectName(QStringLiteral("btnCancel"));

        horizontalLayout_2->addWidget(btnCancel);


        verticalLayout_2->addLayout(horizontalLayout_2);


        retranslateUi(dlgAlarmType);

        QMetaObject::connectSlotsByName(dlgAlarmType);
    } // setupUi

    void retranslateUi(QDialog *dlgAlarmType)
    {
        dlgAlarmType->setWindowTitle(QApplication::translate("dlgAlarmType", "\350\256\242\351\230\205\344\272\213\344\273\266", Q_NULLPTR));
        rBtnAlarm->setText(QApplication::translate("dlgAlarmType", "\345\221\212\350\255\246", Q_NULLPTR));
        rBtnStatus->setText(QApplication::translate("dlgAlarmType", "\347\212\266\346\200\201", Q_NULLPTR));
        label->setText(QApplication::translate("dlgAlarmType", "\350\256\276\345\244\207\345\210\227\350\241\250\357\274\232", Q_NULLPTR));
        label_11->setText(QApplication::translate("dlgAlarmType", "\346\227\266\351\227\264\351\227\264\351\232\224(\342\211\2453600s)", Q_NULLPTR));
        edtExpireTime->setText(QApplication::translate("dlgAlarmType", "3600", Q_NULLPTR));
        groupBox->setTitle(QApplication::translate("dlgAlarmType", "\347\261\273\345\236\213", Q_NULLPTR));
        cb0->setText(QApplication::translate("dlgAlarmType", "\350\247\206\351\242\221\344\270\242\345\244\261", Q_NULLPTR));
        cb1->setText(QApplication::translate("dlgAlarmType", "\347\247\273\345\212\250\344\276\246\346\265\213", Q_NULLPTR));
        cb2->setText(QApplication::translate("dlgAlarmType", "\350\247\206\351\242\221\351\201\256\346\214\241", Q_NULLPTR));
        cb8->setText(QApplication::translate("dlgAlarmType", "\350\256\276\345\244\207\351\253\230\346\270\251", Q_NULLPTR));
        cb9->setText(QApplication::translate("dlgAlarmType", "\350\256\276\345\244\207\344\275\216\346\270\251", Q_NULLPTR));
        cb10->setText(QApplication::translate("dlgAlarmType", "\351\243\216\346\211\207\346\225\205\351\232\234", Q_NULLPTR));
        cb11->setText(QApplication::translate("dlgAlarmType", "\347\243\201\347\233\230\346\225\205\351\232\234", Q_NULLPTR));
        cb16->setText(QApplication::translate("dlgAlarmType", "\347\212\266\346\200\201\344\272\213\344\273\266", Q_NULLPTR));
        cbAllSelect->setText(QApplication::translate("dlgAlarmType", "\345\205\250\351\200\211/\345\205\250\344\270\215\351\200\211", Q_NULLPTR));
        btnOK->setText(QApplication::translate("dlgAlarmType", "\347\241\256\350\256\244", Q_NULLPTR));
        btnCancel->setText(QApplication::translate("dlgAlarmType", "\351\200\200\345\207\272", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class dlgAlarmType: public Ui_dlgAlarmType {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLGALARMTYPE_H
