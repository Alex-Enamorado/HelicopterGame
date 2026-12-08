/****************************************************************************
** Meta object code from reading C++ file 'MenuPrincipal.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../MenuPrincipal.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'MenuPrincipal.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.12.0. It"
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
struct qt_meta_tag_ZN13MenuPrincipalE_t {};
} // unnamed namespace

template <> constexpr inline auto MenuPrincipal::qt_create_metaobjectdata<qt_meta_tag_ZN13MenuPrincipalE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "MenuPrincipal",
        "jugar",
        "",
        "arcade",
        "continuar",
        "niveles",
        "records",
        "tienda",
        "instrucciones",
        "salir",
        "cerrarSesion"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'jugar'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'arcade'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'continuar'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'niveles'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'records'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'tienda'
        QtMocHelpers::SignalData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'instrucciones'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'salir'
        QtMocHelpers::SignalData<void()>(9, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'cerrarSesion'
        QtMocHelpers::SignalData<void()>(10, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<MenuPrincipal, qt_meta_tag_ZN13MenuPrincipalE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject MenuPrincipal::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13MenuPrincipalE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13MenuPrincipalE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN13MenuPrincipalE_t>.metaTypes,
    nullptr
} };

void MenuPrincipal::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<MenuPrincipal *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->jugar(); break;
        case 1: _t->arcade(); break;
        case 2: _t->continuar(); break;
        case 3: _t->niveles(); break;
        case 4: _t->records(); break;
        case 5: _t->tienda(); break;
        case 6: _t->instrucciones(); break;
        case 7: _t->salir(); break;
        case 8: _t->cerrarSesion(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (MenuPrincipal::*)()>(_a, &MenuPrincipal::jugar, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (MenuPrincipal::*)()>(_a, &MenuPrincipal::arcade, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (MenuPrincipal::*)()>(_a, &MenuPrincipal::continuar, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (MenuPrincipal::*)()>(_a, &MenuPrincipal::niveles, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (MenuPrincipal::*)()>(_a, &MenuPrincipal::records, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (MenuPrincipal::*)()>(_a, &MenuPrincipal::tienda, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (MenuPrincipal::*)()>(_a, &MenuPrincipal::instrucciones, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (MenuPrincipal::*)()>(_a, &MenuPrincipal::salir, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (MenuPrincipal::*)()>(_a, &MenuPrincipal::cerrarSesion, 8))
            return;
    }
}

const QMetaObject *MenuPrincipal::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MenuPrincipal::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13MenuPrincipalE_t>.strings))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int MenuPrincipal::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void MenuPrincipal::jugar()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void MenuPrincipal::arcade()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void MenuPrincipal::continuar()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void MenuPrincipal::niveles()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void MenuPrincipal::records()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void MenuPrincipal::tienda()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void MenuPrincipal::instrucciones()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void MenuPrincipal::salir()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void MenuPrincipal::cerrarSesion()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}
QT_WARNING_POP
