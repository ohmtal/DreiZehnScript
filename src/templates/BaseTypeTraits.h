//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#pragma once
#include <tuple>
#include <utility>
#include <type_traits>
#include <string_view>


namespace DreiZehn {

    // Base Template
    template<typename T, typename Enable = void>
    struct ValueConverter;



    template<typename T>
    struct UserObjectTraits;

    template<typename T, typename = void>
    struct NativeStructTraits;



} // namespace DreiZehn
