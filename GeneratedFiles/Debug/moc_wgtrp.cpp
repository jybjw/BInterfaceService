/****************************************************************************
** Meta object code from reading C++ file 'wgtrp.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../src/wgtrp.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'wgtrp.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CWgtRp_t {
    QByteArrayData data[11];
    char stringdata0[98];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CWgtRp_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CWgtRp_t qt_meta_stringdata_CWgtRp = {
    {
QT_MOC_LITERAL(0, 0, 6), // "CWgtRp"
QT_MOC_LITERAL(1, 7, 10), // "focusEvent"
QT_MOC_LITERAL(2, 18, 0), // ""
QT_MOC_LITERAL(3, 19, 4), // "sDev"
QT_MOC_LITERAL(4, 24, 8), // "QWidget*"
QT_MOC_LITERAL(5, 33, 4), // "pWgt"
QT_MOC_LITERAL(6, 38, 16), // "signalPTZControl"
QT_MOC_LITERAL(7, 55, 7), // "iPtzCmd"
QT_MOC_LITERAL(8, 63, 18), // "slot_menuTriggered"
QT_MOC_LITERAL(9, 82, 8), // "QAction*"
QT_MOC_LITERAL(10, 91, 6) // "action"

    },
    "CWgtRp\0focusEvent\0\0sDev\0QWidget*\0pWgt\0"
    "signalPTZControl\0iPtzCmd\0slot_menuTriggered\0"
    "QAction*\0action"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CWgtRp[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    2,   29,    2, 0x06 /* Public */,
       6,    1,   34,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       8,    1,   37,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString, 0x80000000 | 4,    3,    5,
    QMetaType::Void, QMetaType::Int,    7,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 9,   10,

       0        // eod
};

void CWgtRp::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CWgtRp *_t = static_cast<CWgtRp *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->focusEvent((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QWidget*(*)>(_a[2]))); break;
        case 1: _t->signalPTZControl((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 2: _t->slot_menuTriggered((*reinterpret_cast< QAction*(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 0:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 1:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QWidget* >(); break;
            }
            break;
        case 2:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QAction* >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (CWgtRp::*_t)(QString , QWidget * );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&CWgtRp::focusEvent)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (CWgtRp::*_t)(int );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&CWgtRp::signalPTZControl)) {
                *result = 1;
                return;
            }
        }
    }
}

const QMetaObject CWgtRp::staticMetaObject = {
    { &QWidget::staticMetaObject, qt_meta_stringdata_CWgtRp.data,
      qt_meta_data_CWgtRp,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *CWgtRp::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CWgtRp::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CWgtRp.stringdata0))
        return static_cast<void*>(const_cast< CWgtRp*>(this));
    return QWidget::qt_metacast(_clname);
}

int CWgtRp::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}

// SIGNAL 0
void CWgtRp::focusEvent(QString _t1, QWidget * _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void CWgtRp::signalPTZControl(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
