//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#pragma once
#include <functional>
#include <tuple>
#include <utility>
#include <type_traits>

template<typename Func>
struct FunctionTraits;

template<typename Ret, typename... Args>
struct FunctionTraits<Ret(*)(Args...)> {
    using ReturnType = Ret;
    using ArgsTuple = std::tuple<std::decay_t<Args>...>;
    static constexpr bool isMember = false;
};

template <typename R, typename... Args>
struct FunctionTraits<R(*)(Args...) noexcept> : FunctionTraits<R(*)(Args...)> {};

//--- class ---
template<typename Class, typename Ret, typename... Args>
struct FunctionTraits<Ret(Class::*)(Args...)> {
    using ReturnType = Ret;
    using ArgsTuple = std::tuple<Class*, std::decay_t<Args>...>;
    static constexpr bool isMember = true;
};

template<typename Class, typename Ret, typename... Args>
struct FunctionTraits<Ret(Class::*)(Args...) const> : FunctionTraits<Ret(Class::*)(Args...)> {};

template<typename Func>
struct FunctionTraits : FunctionTraits<decltype(&std::decay_t<Func>::operator())> {
    static constexpr bool isMember = false;
};

template<typename Class, typename Ret, typename... Args>
struct LambdaCallTraits {
    using ReturnType = Ret;
    using ArgsTuple = std::tuple<std::decay_t<Args>...>;
    static constexpr bool isMember = false;
};

template<typename Func>
requires requires { &std::decay_t<Func>::operator(); }
struct FunctionTraits<Func> {
private:
    template<typename C, typename R, typename... A>
    static LambdaCallTraits<C, R, A...> deduce(R(C::*)(A...) const);

    template<typename C, typename R, typename... A>
    static LambdaCallTraits<C, R, A...> deduce(R(C::*)(A...));

    using Deduced = decltype(deduce(&std::decay_t<Func>::operator()));
public:
    using ReturnType = typename Deduced::ReturnType;
    using ArgsTuple  = typename Deduced::ArgsTuple;
    static constexpr bool isMember = false;
};
