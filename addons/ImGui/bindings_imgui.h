//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT

//-----------------------------------------------------------------------------
// ImGui Console Types
//-----------------------------------------------------------------------------
#pragma once
#include "core/engineApi.h"

#include "imgui.h"
namespace DreiZehn {

// ------------------------------------------------------------------------------
void InitBindings_ImGui(); // NOTE this must be called on init!
// ------------------------------------------------------------------------------

    IMPLEMENT_STRUCT(ImVec2);
    IMPLEMENT_STRUCT(ImVec4);



} // namespace DreiZehn {
