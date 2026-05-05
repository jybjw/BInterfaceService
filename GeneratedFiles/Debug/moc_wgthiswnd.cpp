/****************************************************************************
** Meta object code from reading C++ file 'wgthiswnd.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../src/wgthiswnd.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'wgthiswnd.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CWgtHisWnd_t {
    QByteArrayData data[9];
    char stringdata0[137];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CWgtHisWnd_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CWgtHisWnd_t qt_meta_stringdata_CWgtHisWnd = {
    {
QT_MOC_LITERAL(0, 0, 10), // "CWgtHisWnd"
QT_MOC_LITERAL(1, 11, 12), // "slottimerout"
QT_MOC_LITERAL(2, 24, 0), // ""
QT_MOC_LITERAL(3, 25, 15), // "slotSliderMoved"
QT_MOC_LITERAL(4, 41, 18), // "on_btnPlay_clicked"
QT_MOC_LITERAL(5, 60, 18), // "on_btnFast_clicked"
QT_MOC_LITERAL(6, 79, 19), // "on_btnPause_clicked"
QT_MOC_LITERAL(7, 99, 18), // "on_btnStop_clicked"
QT_MOC_LITERAL(8, 118, 18) // "on_btnSlow_clicked"

    },
    "CWgtHisWnd\0slottimerout\0\0slotSliderMoved\0"
    "on_btnPlay_clicked\0on_btnFast_clicked\0"
    "on_btnPause_clicked\0on_btnStop_clicked\0"
    "on_btnSlow_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CWgtHisWnd[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   49,    2, 0x0a /* Public */,
       3,    0,   50,    2, 0x0a /* Public */,
       4,    0,   51,    2, 0x0a /* Public */,
       5,    0,   52,    2, 0x0a /* Public */,
       6,    0,   53,    2, 0x0a /* Public */,
       7,    0,   54,    2, 0x0a /* Public */,
       8,    0,   55,    2, 0x0a /* Public */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void CWgtHisWnd::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CWgtHisWnd *_t = static_cast<CWgtHisWnd *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->slottimerout(); break;
        case 1: _t->slotSliderMoved(); break;
        case 2: _t->on_btnPlay_clicked(); break;
        case 3: _t->on_btnFast_clicked(); break;
        case 4: _t->on_btnPause_clicked(); break;
        case 5: _t->on_btnStop_clicked(); break;
        case 6: _t->on_btnSlow_clicked(); break;
        default: ;
        }
    }
    Q_UNUSED(_a);
}

const QMetaObject CWgtHisWnd::staticMetaObject = {
    { &QWidget::staticMetaObject, qt_meta_stringdata_CWgtHisWnd.data,
      qt_meta_data_CWgtHisWnd,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *CWgtHisWnd::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CWgtHisWnd::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CWgtHisWnd.stringdata0))
        return static_cast<void*>(const_cast< CWgtHisWnd*>(this));
    return QWidget::qt_metacast(_clname);
}

int CWgtHisWnd::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 7;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
