/*******************************************************************************
 * Copyright (c) 2017-2018  David Graeff <david.graeff@web.de>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 */
#pragma once 
/**
 * This file contains some helper templates and macros.
 * - offset_of(&Object::member)
 * - is_base_of_template<Derived, Base> with Base<N> and N -> int
 */

#include <type_traits>
#include <functional>
#include <cstdint>

template<class T>
struct remove_member_pointer {
  typedef T type;
};

template<class Parent, class T>
struct remove_member_pointer<T Parent::*> {
  typedef T type;
};

template<class T>
struct baseof_member_pointer {
  typedef T type;
};

template<class Parent, class T>
struct baseof_member_pointer<T Parent::*> {
  typedef Parent type;
};

template <template <int...> class C, int...Ts>
std::true_type is_base_of_template_impl(const C<Ts...>*);

template <template <int...> class C>
std::false_type is_base_of_template_impl(...);

template <typename T, template <int...> class C>
using is_base_of_template = decltype(is_base_of_template_impl<C>(std::declval<T*>()));

template <template <typename...> class C, typename...Ts>
std::true_type is_base_of_template_impl_f(const C<Ts...>*);

template <template <typename...> class C>
std::false_type is_base_of_template_impl_f(...);

template <typename T, template <typename...> class C>
using is_base_of_template_f = decltype(is_base_of_template_impl_f<C>(std::declval<T*>()));

// We need to determine the offset of c++ class members.
// That's not an easy task to do in compile time.
// This mixture of templates and a macro works for clang with some
// compiler warnings, which we ignore. Gcc is not entirely standard
// conform by allowing dynamic_casts in constant expressions.
// C++11-compatible offset_of: not constexpr, but works for member pointer offset calculation

// Always use a runtime offset_of for C++
template <typename T1, typename T2>
inline uintptr_t offset_of(T1 T2::*member) {
    T2 obj{};
    return reinterpret_cast<uintptr_t>(&(obj.*member)) - reinterpret_cast<uintptr_t>(&obj);
}


