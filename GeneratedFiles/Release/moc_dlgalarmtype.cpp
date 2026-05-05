/****************************************************************************
** Meta object code from reading C++ file 'dlgalarmtype.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../src/dlgalarmtype.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dlgalarmtype.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CDlgAlarmType_t {
    QByteArrayData data[7];
    char stringdata0[105];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CDlgAlarmType_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CDlgAlarmType_t qt_meta_stringdata_CDlgAlarmType = {
    {
QT_MOC_LITERAL(0, 0, 13), // "CDlgAlarmType"
QT_MOC_LITERAL(1, 14, 16), // "on_btnOK_clicked"
QT_MOC_LITERAL(2, 31, 0), // ""
QT_MOC_LITERAL(3, 32, 20), // "on_btnCancel_clicked"
QT_MOC_LITERAL(4, 53, 22), // "on_cbAllSelect_toggled"
QT_MOC_LITERAL(5, 76, 7), // "checked"
QT_MOC_LITERAL(6, 84, 20) // "on_rBtnAlarm_toggled"

    },
    "CDlgAlarmType\0on_btnOK_clicked\0\0"
    "on_btnCancel_clicked\0on_cbAllSelect_toggled\0"
    "checked\0on_rBtnAlarm_toggled"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CDlgAlarmType[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   34,    2, 0x0a /* Public */,
       3,    0,   35,    2, 0x0a /* Public */,
       4,    1,   36,    2, 0x0a /* Public */,
       6,    1,   39,    2, 0x0a /* Public */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,    5,
    QMetaType::Void, QMetaType::Bool,    5,

       0        // eod
};

void CDlgAlarmType::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CDlgAlarmType *_t = static_cast<CDlgAlarmType *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->on_btnOK_clicked(); break;
        case 1: _t->on_btnCancel_clicked(); break;
        case 2: _t->on_cbAllSelect_toggled((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 3: _t->on_rBtnAlarm_toggled((*reinterpret_cast< bool(*)>(_a[1]))); break;
        default: ;
        }
    }
}

const QMetaObject CDlgAlarmType::staticMetaObject = {
    { &QDialog::staticMetaObject, qt_meta_stringdata_CDlgAlarmType.data,
      qt_meta_data_CDlgAlarmType,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *CDlgAlarmType::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CDlgAlarmType::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CDlgAlarmType.stringdata0))
        return static_cast<void*>(const_cast< CDlgAlarmType*>(this));
    return QDialog::qt_metacast(_clname);
}

int CDlgAlarmType::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 4;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
