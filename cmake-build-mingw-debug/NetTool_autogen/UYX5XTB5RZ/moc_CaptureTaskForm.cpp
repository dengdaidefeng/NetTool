/****************************************************************************
** Meta object code from reading C++ file 'CaptureTaskForm.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../ui/CaptureTaskForm.h"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CaptureTaskForm.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.5.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSCaptureTaskFormENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSCaptureTaskFormENDCLASS = QtMocHelpers::stringData(
    "CaptureTaskForm",
    "payloadCaptured",
    "",
    "payload",
    "btn_start",
    "btn_stop",
    "btn_clear",
    "btn_filter",
    "packetParsed",
    "PacketInfo",
    "info",
    "showContextMenu",
    "pos"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSCaptureTaskFormENDCLASS_t {
    uint offsetsAndSizes[26];
    char stringdata0[16];
    char stringdata1[16];
    char stringdata2[1];
    char stringdata3[8];
    char stringdata4[10];
    char stringdata5[9];
    char stringdata6[10];
    char stringdata7[11];
    char stringdata8[13];
    char stringdata9[11];
    char stringdata10[5];
    char stringdata11[16];
    char stringdata12[4];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSCaptureTaskFormENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSCaptureTaskFormENDCLASS_t qt_meta_stringdata_CLASSCaptureTaskFormENDCLASS = {
    {
        QT_MOC_LITERAL(0, 15),  // "CaptureTaskForm"
        QT_MOC_LITERAL(16, 15),  // "payloadCaptured"
        QT_MOC_LITERAL(32, 0),  // ""
        QT_MOC_LITERAL(33, 7),  // "payload"
        QT_MOC_LITERAL(41, 9),  // "btn_start"
        QT_MOC_LITERAL(51, 8),  // "btn_stop"
        QT_MOC_LITERAL(60, 9),  // "btn_clear"
        QT_MOC_LITERAL(70, 10),  // "btn_filter"
        QT_MOC_LITERAL(81, 12),  // "packetParsed"
        QT_MOC_LITERAL(94, 10),  // "PacketInfo"
        QT_MOC_LITERAL(105, 4),  // "info"
        QT_MOC_LITERAL(110, 15),  // "showContextMenu"
        QT_MOC_LITERAL(126, 3)   // "pos"
    },
    "CaptureTaskForm",
    "payloadCaptured",
    "",
    "payload",
    "btn_start",
    "btn_stop",
    "btn_clear",
    "btn_filter",
    "packetParsed",
    "PacketInfo",
    "info",
    "showContextMenu",
    "pos"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSCaptureTaskFormENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   56,    2, 0x06,    1 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       4,    0,   59,    2, 0x08,    3 /* Private */,
       5,    0,   60,    2, 0x08,    4 /* Private */,
       6,    0,   61,    2, 0x08,    5 /* Private */,
       7,    0,   62,    2, 0x08,    6 /* Private */,
       8,    1,   63,    2, 0x08,    7 /* Private */,
      11,    1,   66,    2, 0x08,    9 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QByteArray,    3,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 9,   10,
    QMetaType::Void, QMetaType::QPoint,   12,

       0        // eod
};

Q_CONSTINIT const QMetaObject CaptureTaskForm::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSCaptureTaskFormENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSCaptureTaskFormENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSCaptureTaskFormENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<CaptureTaskForm, std::true_type>,
        // method 'payloadCaptured'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QByteArray &, std::false_type>,
        // method 'btn_start'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'btn_stop'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'btn_clear'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'btn_filter'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'packetParsed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const PacketInfo &, std::false_type>,
        // method 'showContextMenu'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QPoint &, std::false_type>
    >,
    nullptr
} };

void CaptureTaskForm::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CaptureTaskForm *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->payloadCaptured((*reinterpret_cast< std::add_pointer_t<QByteArray>>(_a[1]))); break;
        case 1: _t->btn_start(); break;
        case 2: _t->btn_stop(); break;
        case 3: _t->btn_clear(); break;
        case 4: _t->btn_filter(); break;
        case 5: _t->packetParsed((*reinterpret_cast< std::add_pointer_t<PacketInfo>>(_a[1]))); break;
        case 6: _t->showContextMenu((*reinterpret_cast< std::add_pointer_t<QPoint>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CaptureTaskForm::*)(const QByteArray & );
            if (_t _q_method = &CaptureTaskForm::payloadCaptured; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
    }
}

const QMetaObject *CaptureTaskForm::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CaptureTaskForm::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSCaptureTaskFormENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int CaptureTaskForm::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void CaptureTaskForm::payloadCaptured(const QByteArray & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
QT_WARNING_POP
