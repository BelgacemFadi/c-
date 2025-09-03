/****************************************************************************
** Meta object code from reading C++ file 'commandewindow.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.19)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../commandewindow.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'commandewindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.19. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CommandeWindow_t {
    QByteArrayData data[13];
    char stringdata0[246];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CommandeWindow_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CommandeWindow_t qt_meta_stringdata_CommandeWindow = {
    {
QT_MOC_LITERAL(0, 0, 14), // "CommandeWindow"
QT_MOC_LITERAL(1, 15, 21), // "on_Beneficier_clicked"
QT_MOC_LITERAL(2, 37, 0), // ""
QT_MOC_LITERAL(3, 38, 18), // "on_Ajouter_clicked"
QT_MOC_LITERAL(4, 57, 34), // "on_le_modifier_btn_confirm_cl..."
QT_MOC_LITERAL(5, 92, 26), // "on_le_research_btn_clicked"
QT_MOC_LITERAL(6, 119, 27), // "on_le_supprimer_btn_clicked"
QT_MOC_LITERAL(7, 147, 26), // "on_le_modifier_btn_clicked"
QT_MOC_LITERAL(8, 174, 28), // "on_le_modifier_btn_2_clicked"
QT_MOC_LITERAL(9, 203, 9), // "logAction"
QT_MOC_LITERAL(10, 213, 6), // "action"
QT_MOC_LITERAL(11, 220, 7), // "details"
QT_MOC_LITERAL(12, 228, 17) // "showCommandeStats"

    },
    "CommandeWindow\0on_Beneficier_clicked\0"
    "\0on_Ajouter_clicked\0"
    "on_le_modifier_btn_confirm_clicked\0"
    "on_le_research_btn_clicked\0"
    "on_le_supprimer_btn_clicked\0"
    "on_le_modifier_btn_clicked\0"
    "on_le_modifier_btn_2_clicked\0logAction\0"
    "action\0details\0showCommandeStats"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CommandeWindow[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   59,    2, 0x08 /* Private */,
       3,    0,   60,    2, 0x08 /* Private */,
       4,    0,   61,    2, 0x08 /* Private */,
       5,    0,   62,    2, 0x08 /* Private */,
       6,    0,   63,    2, 0x08 /* Private */,
       7,    0,   64,    2, 0x08 /* Private */,
       8,    0,   65,    2, 0x08 /* Private */,
       9,    2,   66,    2, 0x08 /* Private */,
      12,    0,   71,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   10,   11,
    QMetaType::Void,

       0        // eod
};

void CommandeWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CommandeWindow *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->on_Beneficier_clicked(); break;
        case 1: _t->on_Ajouter_clicked(); break;
        case 2: _t->on_le_modifier_btn_confirm_clicked(); break;
        case 3: _t->on_le_research_btn_clicked(); break;
        case 4: _t->on_le_supprimer_btn_clicked(); break;
        case 5: _t->on_le_modifier_btn_clicked(); break;
        case 6: _t->on_le_modifier_btn_2_clicked(); break;
        case 7: _t->logAction((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        case 8: _t->showCommandeStats(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject CommandeWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_CommandeWindow.data,
    qt_meta_data_CommandeWindow,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *CommandeWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CommandeWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CommandeWindow.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int CommandeWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 9;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
