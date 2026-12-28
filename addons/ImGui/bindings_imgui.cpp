//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
//  ImGui binding ported from ElfScript
//-----------------------------------------------------------------------------

#include "bindings_imgui.h"
#include "core/engineApi.h"
#include "core/Types.h"
#include "core/VectorFunctionsImpl.h"

#include <string>
#include <format>

#include <imgui.h>
#include <imgui_internal.h>
namespace DreiZehn {
// -----------------------------------------------------------------------------
static ImU32 ParseColor(F32 r, F32 g, F32 b, F32 a = 1.0f) {
    return ImGui::ColorConvertFloat4ToU32(ImVec4(r, g, b, a));
}

// -----------------------------------------------------------------------------
void RegisterImGuiWindowConstants() {
    // Window Flags (ImGuiWindowFlags_)
    REGISTER_AUTO_CONST(ImGuiWindowFlags_None);
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoTitleBar);                // Disable title-bar
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoResize);                  // Disable user resizing with the lower-right corner
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoMove);                    // Disable user moving the window
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoScrollbar);               // Disable scrollbars (window can still scroll with mouse wheel)
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoScrollWithMouse);         // Disable user vertically scrolling with mouse wheel
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoCollapse);                // Disable user collapsing window by double-clicking it
    REGISTER_AUTO_CONST(ImGuiWindowFlags_AlwaysAutoResize);          // Resize every frame to its content
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoBackground);              // Disable drawing background color and margins
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoSavedSettings);           // Never load/save settings in .ini file
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoMouseInputs);             // Disable catching mouse inputs
    REGISTER_AUTO_CONST(ImGuiWindowFlags_MenuBar);                  // Has a menu-bar (required for ImBeginMenuBar)
    REGISTER_AUTO_CONST(ImGuiWindowFlags_HorizontalScrollbar);       // Allow horizontal scrollbar to appear
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoFocusOnAppearing);        // Disable taking focus when transitioning from hidden to visible state
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoBringToFrontOnFocus);     // Disable bringing window to front when clicking on it
    REGISTER_AUTO_CONST(ImGuiWindowFlags_AlwaysVerticalScrollbar);   // Always show vertical scrollbar
    REGISTER_AUTO_CONST(ImGuiWindowFlags_AlwaysHorizontalScrollbar); // Always show horizontal scrollbar
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoNavFocus);                // No focusing navigation inside window
    REGISTER_AUTO_CONST(ImGuiWindowFlags_UnsavedDocument);           // Display a dot next to the title (indicates unsaved changes)
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoNav);                     // Combination of NoNavInputs and NoNavFocus
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoDecoration);              // Combination of NoTitleBar, NoResize, NoScrollbar, NoCollapse
    REGISTER_AUTO_CONST(ImGuiWindowFlags_NoInputs);                  // Combination of NoMouseInputs, NoNavInputs, NoNavFocus

    // ------------ Node Flags:
    // Tree Node Flags (ImGuiTreeNodeFlags_)
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_None);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_Selected);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_Framed);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_AllowOverlap);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_NoTreePushOnOpen);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_NoAutoOpenOnLog);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_DefaultOpen);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_OpenOnDoubleClick);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_OpenOnArrow);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_Leaf);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_Bullet);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_FramePadding);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_SpanAvailWidth);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_SpanFullWidth);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_SpanLabelWidth);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_SpanAllColumns);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_LabelSpanAllColumns);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_NavLeftJumpsToParent);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_CollapsingHeader);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_DrawLinesNone);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_DrawLinesFull);
    REGISTER_AUTO_CONST(ImGuiTreeNodeFlags_DrawLinesToNodes);

    // Popup Flags (ImGuiPopupFlags_)
    REGISTER_AUTO_CONST(ImGuiPopupFlags_None);
    REGISTER_AUTO_CONST(ImGuiPopupFlags_MouseButtonLeft);
    REGISTER_AUTO_CONST(ImGuiPopupFlags_MouseButtonRight);
    REGISTER_AUTO_CONST(ImGuiPopupFlags_MouseButtonMiddle);
    REGISTER_AUTO_CONST(ImGuiPopupFlags_MouseButtonMask_);
    // REGISTER_AUTO_CONST(ImGuiPopupFlags_MouseButtonDefault_);
    REGISTER_AUTO_CONST(ImGuiPopupFlags_NoReopen);
    REGISTER_AUTO_CONST(ImGuiPopupFlags_NoOpenOverExistingPopup);
    REGISTER_AUTO_CONST(ImGuiPopupFlags_NoOpenOverItems);
    REGISTER_AUTO_CONST(ImGuiPopupFlags_AnyPopupId);
    REGISTER_AUTO_CONST(ImGuiPopupFlags_AnyPopupLevel);
    REGISTER_AUTO_CONST(ImGuiPopupFlags_AnyPopup);

    // Color Indices (ImGuiCol_)
    REGISTER_AUTO_CONST(ImGuiCol_Text);
    REGISTER_AUTO_CONST(ImGuiCol_TextDisabled);
    REGISTER_AUTO_CONST(ImGuiCol_WindowBg);
    REGISTER_AUTO_CONST(ImGuiCol_ChildBg);
    REGISTER_AUTO_CONST(ImGuiCol_PopupBg);
    REGISTER_AUTO_CONST(ImGuiCol_Border);
    REGISTER_AUTO_CONST(ImGuiCol_BorderShadow);
    REGISTER_AUTO_CONST(ImGuiCol_FrameBg);
    REGISTER_AUTO_CONST(ImGuiCol_FrameBgHovered);
    REGISTER_AUTO_CONST(ImGuiCol_FrameBgActive);
    REGISTER_AUTO_CONST(ImGuiCol_TitleBg);
    REGISTER_AUTO_CONST(ImGuiCol_TitleBgActive);
    REGISTER_AUTO_CONST(ImGuiCol_TitleBgCollapsed);
    REGISTER_AUTO_CONST(ImGuiCol_MenuBarBg);
    REGISTER_AUTO_CONST(ImGuiCol_ScrollbarBg);
    REGISTER_AUTO_CONST(ImGuiCol_ScrollbarGrab);
    REGISTER_AUTO_CONST(ImGuiCol_ScrollbarGrabHovered);
    REGISTER_AUTO_CONST(ImGuiCol_ScrollbarGrabActive);
    REGISTER_AUTO_CONST(ImGuiCol_CheckMark);
    REGISTER_AUTO_CONST(ImGuiCol_SliderGrab);
    REGISTER_AUTO_CONST(ImGuiCol_SliderGrabActive);
    REGISTER_AUTO_CONST(ImGuiCol_Button);
    REGISTER_AUTO_CONST(ImGuiCol_ButtonHovered);
    REGISTER_AUTO_CONST(ImGuiCol_ButtonActive);
    REGISTER_AUTO_CONST(ImGuiCol_Header);
    REGISTER_AUTO_CONST(ImGuiCol_HeaderHovered);
    REGISTER_AUTO_CONST(ImGuiCol_HeaderActive);
    REGISTER_AUTO_CONST(ImGuiCol_Separator);
    REGISTER_AUTO_CONST(ImGuiCol_SeparatorHovered);
    REGISTER_AUTO_CONST(ImGuiCol_SeparatorActive);
    REGISTER_AUTO_CONST(ImGuiCol_ResizeGrip);
    REGISTER_AUTO_CONST(ImGuiCol_ResizeGripHovered);
    REGISTER_AUTO_CONST(ImGuiCol_ResizeGripActive);
    REGISTER_AUTO_CONST(ImGuiCol_TabHovered);
    REGISTER_AUTO_CONST(ImGuiCol_Tab);
    REGISTER_AUTO_CONST(ImGuiCol_TabSelected);
    REGISTER_AUTO_CONST(ImGuiCol_TabSelectedOverline);
    REGISTER_AUTO_CONST(ImGuiCol_TabDimmed);
    REGISTER_AUTO_CONST(ImGuiCol_TabDimmedSelected);
    REGISTER_AUTO_CONST(ImGuiCol_TabDimmedSelectedOverline);
    REGISTER_AUTO_CONST(ImGuiCol_PlotLines);
    REGISTER_AUTO_CONST(ImGuiCol_PlotLinesHovered);
    REGISTER_AUTO_CONST(ImGuiCol_PlotHistogram);
    REGISTER_AUTO_CONST(ImGuiCol_PlotHistogramHovered);
    REGISTER_AUTO_CONST(ImGuiCol_TableHeaderBg);
    REGISTER_AUTO_CONST(ImGuiCol_TableBorderStrong);
    REGISTER_AUTO_CONST(ImGuiCol_TableBorderLight);
    REGISTER_AUTO_CONST(ImGuiCol_TableRowBg);
    REGISTER_AUTO_CONST(ImGuiCol_TableRowBgAlt);
    REGISTER_AUTO_CONST(ImGuiCol_TextLink);
    REGISTER_AUTO_CONST(ImGuiCol_TextSelectedBg);
    REGISTER_AUTO_CONST(ImGuiCol_DragDropTarget);
    REGISTER_AUTO_CONST(ImGuiCol_NavHighlight);
    REGISTER_AUTO_CONST(ImGuiCol_NavWindowingHighlight);
    REGISTER_AUTO_CONST(ImGuiCol_NavWindowingDimBg);
    REGISTER_AUTO_CONST(ImGuiCol_ModalWindowDimBg);
    REGISTER_AUTO_CONST(ImGuiCol_COUNT);

    // Style Variables (ImGuiStyleVar_)
    REGISTER_AUTO_CONST(ImGuiStyleVar_Alpha);               // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_DisabledAlpha);       // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_WindowPadding);       // ImVec2
    REGISTER_AUTO_CONST(ImGuiStyleVar_WindowRounding);      // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_WindowBorderSize);    // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_WindowMinSize);       // ImVec2
    REGISTER_AUTO_CONST(ImGuiStyleVar_WindowTitleAlign);    // ImVec2
    REGISTER_AUTO_CONST(ImGuiStyleVar_ChildRounding);       // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_ChildBorderSize);     // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_PopupRounding);       // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_PopupBorderSize);     // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_FramePadding);        // ImVec2
    REGISTER_AUTO_CONST(ImGuiStyleVar_FrameRounding);       // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_FrameBorderSize);     // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_ItemSpacing);         // ImVec2
    REGISTER_AUTO_CONST(ImGuiStyleVar_ItemInnerSpacing);    // ImVec2
    REGISTER_AUTO_CONST(ImGuiStyleVar_IndentSpacing);       // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_CellPadding);         // ImVec2
    REGISTER_AUTO_CONST(ImGuiStyleVar_ScrollbarSize);       // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_ScrollbarRounding);    // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_GrabMinSize);         // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_GrabRounding);        // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_TabRounding);         // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_TabBarBorderSize);    // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_TabBarOverlineSize);  // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_TableAngledHeadersAngle); // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_TableAngledHeadersTextAlign); // ImVec2
    REGISTER_AUTO_CONST(ImGuiStyleVar_ButtonTextAlign);     // ImVec2
    REGISTER_AUTO_CONST(ImGuiStyleVar_SelectableTextAlign); // ImVec2
    REGISTER_AUTO_CONST(ImGuiStyleVar_SeparatorTextPadding); // ImVec2
    REGISTER_AUTO_CONST(ImGuiStyleVar_SeparatorTextAlign);  // ImVec2
    REGISTER_AUTO_CONST(ImGuiStyleVar_SeparatorTextBorderSize); // float
    REGISTER_AUTO_CONST(ImGuiStyleVar_COUNT);

    // Input Text Flags (ImGuiInputTextFlags_)
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_None);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_CharsDecimal);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_CharsHexadecimal);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_CharsUppercase);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_CharsNoBlank);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_AutoSelectAll);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_EnterReturnsTrue);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_CallbackCompletion);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_CallbackHistory);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_CallbackAlways);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_CallbackCharFilter);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_AllowTabInput);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_CtrlEnterForNewLine);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_NoHorizontalScroll);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_AlwaysOverwrite);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_ReadOnly);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_Password);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_NoUndoRedo);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_CharsScientific);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_CallbackResize);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_CallbackEdit);
    REGISTER_AUTO_CONST(ImGuiInputTextFlags_EscapeClearsAll);


}

// -----------------------------------------------------------------------------
void RegisterImGuiKeyConstants() {

    // Modifiers / Chords
    REGISTER_AUTO_CONST(ImGuiMod_None);
    REGISTER_AUTO_CONST(ImGuiMod_Ctrl);
    REGISTER_AUTO_CONST(ImGuiMod_Shift);
    REGISTER_AUTO_CONST(ImGuiMod_Alt);
    REGISTER_AUTO_CONST(ImGuiMod_Super);

    // Alphabet
    REGISTER_AUTO_CONST(ImGuiKey_A); REGISTER_AUTO_CONST(ImGuiKey_B);
    REGISTER_AUTO_CONST(ImGuiKey_C); REGISTER_AUTO_CONST(ImGuiKey_D);
    REGISTER_AUTO_CONST(ImGuiKey_E); REGISTER_AUTO_CONST(ImGuiKey_F);
    REGISTER_AUTO_CONST(ImGuiKey_G); REGISTER_AUTO_CONST(ImGuiKey_H);
    REGISTER_AUTO_CONST(ImGuiKey_I); REGISTER_AUTO_CONST(ImGuiKey_J);
    REGISTER_AUTO_CONST(ImGuiKey_K); REGISTER_AUTO_CONST(ImGuiKey_L);
    REGISTER_AUTO_CONST(ImGuiKey_M); REGISTER_AUTO_CONST(ImGuiKey_N);
    REGISTER_AUTO_CONST(ImGuiKey_O); REGISTER_AUTO_CONST(ImGuiKey_P);
    REGISTER_AUTO_CONST(ImGuiKey_Q); REGISTER_AUTO_CONST(ImGuiKey_R);
    REGISTER_AUTO_CONST(ImGuiKey_S); REGISTER_AUTO_CONST(ImGuiKey_T);
    REGISTER_AUTO_CONST(ImGuiKey_U); REGISTER_AUTO_CONST(ImGuiKey_V);
    REGISTER_AUTO_CONST(ImGuiKey_W); REGISTER_AUTO_CONST(ImGuiKey_X);
    REGISTER_AUTO_CONST(ImGuiKey_Y); REGISTER_AUTO_CONST(ImGuiKey_Z);

    // Numbers
    REGISTER_AUTO_CONST(ImGuiKey_0); REGISTER_AUTO_CONST(ImGuiKey_1);
    REGISTER_AUTO_CONST(ImGuiKey_2); REGISTER_AUTO_CONST(ImGuiKey_3);
    REGISTER_AUTO_CONST(ImGuiKey_4); REGISTER_AUTO_CONST(ImGuiKey_5);
    REGISTER_AUTO_CONST(ImGuiKey_6); REGISTER_AUTO_CONST(ImGuiKey_7);
    REGISTER_AUTO_CONST(ImGuiKey_8); REGISTER_AUTO_CONST(ImGuiKey_9);

    // Function Keys
    REGISTER_AUTO_CONST(ImGuiKey_F1);  REGISTER_AUTO_CONST(ImGuiKey_F2);
    REGISTER_AUTO_CONST(ImGuiKey_F3);  REGISTER_AUTO_CONST(ImGuiKey_F4);
    REGISTER_AUTO_CONST(ImGuiKey_F5);  REGISTER_AUTO_CONST(ImGuiKey_F6);
    REGISTER_AUTO_CONST(ImGuiKey_F7);  REGISTER_AUTO_CONST(ImGuiKey_F8);
    REGISTER_AUTO_CONST(ImGuiKey_F9);  REGISTER_AUTO_CONST(ImGuiKey_F10);
    REGISTER_AUTO_CONST(ImGuiKey_F11); REGISTER_AUTO_CONST(ImGuiKey_F12);

    // Navigation & Editing
    REGISTER_AUTO_CONST(ImGuiKey_Tab);
    REGISTER_AUTO_CONST(ImGuiKey_LeftArrow);
    REGISTER_AUTO_CONST(ImGuiKey_RightArrow);
    REGISTER_AUTO_CONST(ImGuiKey_UpArrow);
    REGISTER_AUTO_CONST(ImGuiKey_DownArrow);
    REGISTER_AUTO_CONST(ImGuiKey_PageUp);
    REGISTER_AUTO_CONST(ImGuiKey_PageDown);
    REGISTER_AUTO_CONST(ImGuiKey_Home);
    REGISTER_AUTO_CONST(ImGuiKey_End);
    REGISTER_AUTO_CONST(ImGuiKey_Insert);
    REGISTER_AUTO_CONST(ImGuiKey_Delete);
    REGISTER_AUTO_CONST(ImGuiKey_Backspace);
    REGISTER_AUTO_CONST(ImGuiKey_Space);
    REGISTER_AUTO_CONST(ImGuiKey_Enter);
    REGISTER_AUTO_CONST(ImGuiKey_Escape);

    // Mouse Button Enums
    REGISTER_AUTO_CONST(ImGuiMouseButton_Left);
    REGISTER_AUTO_CONST(ImGuiMouseButton_Right);
    REGISTER_AUTO_CONST(ImGuiMouseButton_Middle);

}
// -----------------------------------------------------------------------------
void RegisterImGuiTableConstants() {

    // Table Flags (ImGuiTableFlags_)
    REGISTER_AUTO_CONST(ImGuiTableFlags_None);
    REGISTER_AUTO_CONST(ImGuiTableFlags_Resizable);        // Make columns resizable
    REGISTER_AUTO_CONST(ImGuiTableFlags_Reorderable);      // Allow reordering columns via drag-and-drop
    REGISTER_AUTO_CONST(ImGuiTableFlags_Hideable);         // Allow hiding columns via right-click
    REGISTER_AUTO_CONST(ImGuiTableFlags_Sortable);         // Enable sorting features
    REGISTER_AUTO_CONST(ImGuiTableFlags_NoSavedSettings);  // Don't save style modifications to .ini
    REGISTER_AUTO_CONST(ImGuiTableFlags_ContextMenuInBody);// Right-click inside table body opens options

    // Table Decorations / Styling
    REGISTER_AUTO_CONST(ImGuiTableFlags_RowBg);            // Alternating row background colors (Zebra stripes)
    REGISTER_AUTO_CONST(ImGuiTableFlags_BordersInnerH);    // Draw horizontal borders inside
    REGISTER_AUTO_CONST(ImGuiTableFlags_BordersOuterH);    // Draw horizontal borders outside
    REGISTER_AUTO_CONST(ImGuiTableFlags_BordersInnerV);    // Draw vertical borders inside
    REGISTER_AUTO_CONST(ImGuiTableFlags_BordersOuterV);    // Draw vertical borders outside
    REGISTER_AUTO_CONST(ImGuiTableFlags_Borders);          // Full border grid combination
    REGISTER_AUTO_CONST(ImGuiTableFlags_ScrollX);          // Enable horizontal scrolling inside table
    REGISTER_AUTO_CONST(ImGuiTableFlags_ScrollY);          // Enable vertical scrolling inside table

    // Column Configuration Flags (ImGuiTableColumnFlags_)
    REGISTER_AUTO_CONST(ImGuiTableColumnFlags_None);
    REGISTER_AUTO_CONST(ImGuiTableColumnFlags_Disabled);    // Completely hide/disable column
    REGISTER_AUTO_CONST(ImGuiTableColumnFlags_DefaultHide); // Hidden by default, user can turn it on
    REGISTER_AUTO_CONST(ImGuiTableColumnFlags_WidthFixed);
    REGISTER_AUTO_CONST(ImGuiTableColumnFlags_WidthStretch);

}

// -----------------------------------------------------------------------------
// Borrowed from OhmFlux
void RegisterColorConstants() {
    #define REGISTER_COLOR_CONST(name, x, y, z, w) \
    { \
        RegisterAutoConstant(#name,ImVec4(x,y,z,w));\
    }

    // Standard Colors
    REGISTER_COLOR_CONST(cl_NONE,        -1.0f, -1.0f, -1.0f, -1.0f);
    REGISTER_COLOR_CONST(cl_White,        1.0f,  1.0f,  1.0f,  1.0f);
    REGISTER_COLOR_CONST(cl_Black,        0.0f,  0.0f,  0.0f,  1.0f);
    REGISTER_COLOR_CONST(cl_Red,          1.0f,  0.0f,  0.0f,  1.0f);
    REGISTER_COLOR_CONST(cl_Green,        0.0f,  1.0f,  0.0f,  1.0f);
    REGISTER_COLOR_CONST(cl_Blue,         0.0f,  0.0f,  1.0f,  1.0f);
    REGISTER_COLOR_CONST(cl_Yellow,       1.0f,  1.0f,  0.0f,  1.0f);
    REGISTER_COLOR_CONST(cl_Cyan,         0.0f,  1.0f,  1.0f,  1.0f);
    REGISTER_COLOR_CONST(cl_Magenta,      1.0f,  0.0f,  1.0f,  1.0f);
    REGISTER_COLOR_CONST(cl_Gray,         0.5f,  0.5f,  0.5f,  1.0f);
    REGISTER_COLOR_CONST(cl_LightGray,    0.75f, 0.75f, 0.75f, 1.0f);
    REGISTER_COLOR_CONST(cl_DarkGray,     0.25f, 0.25f, 0.25f, 1.0f);
    REGISTER_COLOR_CONST(cl_Orange,       1.0f,  0.5f,  0.0f,  1.0f);
    REGISTER_COLOR_CONST(cl_Purple,       0.5f,  0.0f,  0.5f,  1.0f);
    REGISTER_COLOR_CONST(cl_Brown,        0.6f,  0.3f,  0.0f,  1.0f);
    REGISTER_COLOR_CONST(cl_Lime,         0.75f, 1.0f,  0.0f,  1.0f);
    REGISTER_COLOR_CONST(cl_Pink,         1.0f,  0.4f,  0.7f,  1.0f);

    // Modern / UI UI Accents
    REGISTER_COLOR_CONST(cl_Crimson,      0.86f, 0.08f, 0.24f, 1.0f);
    REGISTER_COLOR_CONST(cl_Emerald,      0.16f, 0.71f, 0.44f, 1.0f);
    REGISTER_COLOR_CONST(cl_SkyBlue,      0.53f, 0.81f, 0.98f, 1.0f);
    REGISTER_COLOR_CONST(cl_Slate,        0.18f, 0.24f, 0.31f, 1.0f);
    REGISTER_COLOR_CONST(cl_Gold,         1.00f, 0.84f, 0.00f, 1.0f);
    REGISTER_COLOR_CONST(cl_Transparent,  0.00f, 0.00f, 0.00f, 0.00f);

    // Environment Colors
    REGISTER_COLOR_CONST(cl_Aquamarine,   0.50f, 1.00f, 0.83f, 1.0f);
    REGISTER_COLOR_CONST(cl_Coral,        1.00f, 0.50f, 0.31f, 1.0f);
    REGISTER_COLOR_CONST(cl_DeepSea,      0.00f, 0.08f, 0.20f, 1.0f);
    REGISTER_COLOR_CONST(cl_Seafoam,      0.60f, 0.85f, 0.75f, 1.0f);
    REGISTER_COLOR_CONST(cl_Sand,         0.76f, 0.70f, 0.50f, 1.0f);
    REGISTER_COLOR_CONST(cl_Kelp,         0.13f, 0.29f, 0.13f, 1.0f);

    // Debug / Visualizer Colors
    REGISTER_COLOR_CONST(cl_NeonPink,     1.00f, 0.00f, 0.50f, 1.0f);
    REGISTER_COLOR_CONST(cl_ElectricBlue, 0.00f, 1.00f, 1.00f, 1.0f);
    REGISTER_COLOR_CONST(cl_AcidGreen,    0.50f, 1.00f, 0.00f, 1.0f);

    // Special FX Colors
    REGISTER_COLOR_CONST(cl_Glass,        1.00f, 1.00f, 1.00f, 0.25f);
    REGISTER_COLOR_CONST(cl_Shadow,       0.00f, 0.00f, 0.00f, 0.40f);
    REGISTER_COLOR_CONST(cl_Ghost,        0.70f, 0.70f, 1.00f, 0.50f);

    #undef REGISTER_COLOR_CONST
}

// -----------------------------------------------------------------------------
bool _InitBindings_ImGuiDone = false;
void InitBindings_ImGui() {
    if (_InitBindings_ImGuiDone) return; _InitBindings_ImGuiDone = true;
     RegisterAutoConstant("FLT_MIN", FLT_MIN);
     RegisterAutoConstant("FLT_MAX", FLT_MAX);

    REGISTER_STRUCT_NAMED_CTOR(::ImVec2,"ImVec2")
        .addField("x", &::ImVec2::x)
        .addField("y", &::ImVec2::y)
    ;
    REGISTER_STRUCT_NAMED_CTOR(::ImVec4,"ImVec4")
    .addField("x", &::ImVec4::x)
    .addField("y", &::ImVec4::y)
    .addField("z", &::ImVec4::z)
    .addField("w", &::ImVec4::w)
    ;

     RegisterImGuiWindowConstants();
     RegisterImGuiTableConstants();
     RegisterImGuiKeyConstants();
     RegisterColorConstants();

     REGISTER_AUTO_CONST(ImGuiCond_None);
     REGISTER_AUTO_CONST(ImGuiCond_Once);
     REGISTER_AUTO_CONST(ImGuiCond_FirstUseEver);
     REGISTER_AUTO_CONST(ImGuiCond_Appearing);


}
// -----------------------------------------------------------------------------
// -----------------------------------------------------------------------------
// Every platform need it's own code so it can be done in C
// DEFINE_FUNCTION(ImInit, void, (), , "Initialize Imgui ElfScript Bindings once") {
//     InitBindings_ImGui();
// }
// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImSetNextWindowSize, void, (ImVec2 size, S32 condition ),(0),"Set the next Window Size if not saved.")
{
    ImGui::SetNextWindowSize(size, condition);
}
// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImSetNextWindowPos, void, (ImVec2 size, S32 condition, ImVec2 pivot ),(0, ImVec2(0.f,0.f)),"Set the next Window Position if not saved.")
{
    ImGui::SetNextWindowPos(size, condition, pivot);
}

// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImBegin, bool, (const std::string&  name, Value pOpen, S32 windowFlags),(/*NaNValue,*/ 0 ),"")
{
    // IMGUI_API bool          Begin(const char* name, bool* p_open = NULL, ImGuiWindowFlags flags = 0);
    if (pOpen.isValuePointer() && pOpen.asValuePointer()) {
        bool value = pOpen.asValuePointer()->getBool();
        if (ImGui::Begin(name.c_str(), &value, windowFlags)) {
            *pOpen.asValuePointer() = Value(value);
            return true;
        }
        return false;
    }
    return ImGui::Begin(name.c_str());
}

DEFINE_FUNCTION(ImEnd, void, (),(),"") { ImGui::End(); }

DEFINE_FUNCTION(ImBeginGroup, void, (),(),"") { ImGui::BeginGroup(); }
DEFINE_FUNCTION(ImEndGroup, void, (),(),"") { ImGui::EndGroup(); }

// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImSameLine, void, (F32 offsetX, F32 spacing),(0.0f, -1.0f),"") {
    ImGui::SameLine(offsetX, spacing);
}
DEFINE_FUNCTION(ImNewLine, void, (),(),"") { ImGui::NewLine(); }
DEFINE_FUNCTION(ImSpacing, void, (),(),"") { ImGui::Spacing(); }
DEFINE_FUNCTION(ImDummy, void, (ImVec2 size ),(),"") { ImGui::Dummy(size); }
// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImPushID, void, (const char* str_id),(),"") { ImGui::PushID(str_id); }
DEFINE_FUNCTION(ImPopID, void, (),(),"") { ImGui::PopID(); }
// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImText, void, (const std::string&  text),(),"") { ImGui::Text("%s", text.c_str()); }
DEFINE_FUNCTION(ImTextColored, void, (ImVec4 color, const std::string&  text),(),"") {
    ImGui::TextColored(color, "%s", text.c_str());
}
DEFINE_FUNCTION(ImTextLink, bool, (const char* label),(),"") { return ImGui::TextLink(label); }
// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImBullet, void, (),(),"draw a small circle + keep the cursor on the same line") { ImGui::Bullet(); }
// -----------------------------------------------------------------------------
// ProgressBar(F32 fraction, const ImVec2& size_arg = ImVec2(-FLT_MIN, 0), const char* overlay = NULL);
DEFINE_FUNCTION(ImProgressBar, void, (F32 fraction, ImVec2 size, const std::string&  overlay),(ImVec2(-FLT_MIN, 0.f), "")  ,"a ProgressBar") {
    if (!overlay.empty()) ImGui::ProgressBar(fraction, size, overlay.c_str());
    else ImGui::ProgressBar(fraction, size);
}
// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImSeparator, void, (),(),"") { ImGui::Separator(); }
DEFINE_FUNCTION(ImSeparatorText, void, (const char* label),(),"") { ImGui::SeparatorText(label); }
// -----------------------------------------------------------------------------
// IMGUI_API bool          Button(const char* label, const ImVec2& size = ImVec2(0, 0));   // button
DEFINE_FUNCTION(ImButton, bool, (const char* label, ImVec2 size ),(ImVec2(0.f,0.f)),"") {
    return ImGui::Button(label, size);
}
// =============================================================================
//  ImGui Tab Bars
// =============================================================================

DEFINE_FUNCTION(ImBeginTabBar, bool, (const char* str_id, S32 flags),(0) ,
                     "Begins a ImGui TabBar\n")
{
    return ImGui::BeginTabBar(str_id, flags);
}

DEFINE_FUNCTION(ImBeginTabItem, bool, (const char* label, Value pOpen, S32 tabItemFlags),( 0 )
    ,"Begin a Tab Item ")
{
    //  IMGUI_API bool  BeginTabItem(const char* label, bool* p_open = NULL, ImGuiTabItemFlags flags = 0);
    if (pOpen.isValuePointer() && pOpen.asValuePointer()) {
        bool value = pOpen.asValuePointer()->getBool();
        if (ImGui::BeginTabItem(label, &value, tabItemFlags)) {
            *pOpen.asValuePointer() = Value(value);
            return true;
        }
        return false;
    }
    return ImGui::BeginTabItem(label);
}

DEFINE_FUNCTION(ImEndTabItem, void, (),() , "Ends a ImGui TabBarItem")
{
    return ImGui::EndTabItem();
}
DEFINE_FUNCTION(ImEndTabBar, void, (),() ,"Ends a ImGui TabBar")
{
    return ImGui::EndTabBar();
}

DEFINE_FUNCTION(ImTabItemButton, bool, (const char* label, S32 flags),() ,"")
{
    return ImGui::TabItemButton(label, flags);
}
// =============================================================================
//  ImGui Input
// =============================================================================
DEFINE_FUNCTION(ImCheckbox, bool, (const char* text, Value pBool),(),
    "return true if changed add a varname as reference. Can be a global variable or a Object field.\n"
    "Example: Imcheckbox(\"test\", \"&myvar\"); "
    "Example: Imcheckbox(\"test\", \"&MyObject.myvar\"); "
) {
    if (!pBool.isValuePointer()  && pBool.asValuePointer()) return false;
    bool value = pBool.asValuePointer()->getBool();
    bool result = ImGui::Checkbox(text, &value);
    if (result) {
        *pBool.asValuePointer() = Value(value);
    }
    return result;
}
// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImSliderFloat, bool, (const char* text, Value pFloat, F32 min, F32 max, const char* format, S32 flags),
    (0.f, 1.f,"%.3f", 0),
    "return true if changed add a varname as reference. Can be a global variable or a Object field.\n"
) {
    if (!pFloat.isValuePointer()  && pFloat.asValuePointer()) return false;
    F32 value = pFloat.asValuePointer()->getFloat();
    bool result = ImGui::SliderFloat(text, &value, min, max, format, flags);
    if (result) {
        *pFloat.asValuePointer() = Value(value);
    }
    return result;
}
// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImSliderInt, bool, (const char* text, Value pInt
    , S32 min, S32 max, const char* format, S32 flags),
    (0, 100,"%d", 0),
    "return true if changed add a varname as reference. Can be a global variable or a Object field.\n"
) {
    if (!pInt.isValuePointer() && pInt.asValuePointer()) return false;
    S32 value = pInt.asValuePointer()->getInt();
    bool result = ImGui::SliderInt(text, &value, min, max, format, flags);
    if (result) {
        *pInt.asValuePointer() = value;
    }
    return result;
}
// -----------------------------------------------------------------------------
// InputText(const char* label, char* buf, size_t buf_size, ImGuiInputTextFlags flags = 0, ImGuiInputTextCallback callback = NULL, void* user_data = NULL);
DEFINE_FUNCTION(ImInputText, bool, (const char* text, Value pString,  S32 flags),
    (0),
    "return true if changed add a varname as reference. Can be a global variable or a Object field.\n"
) {
    if (!pString.isValuePointer() || !pString.asValuePointer()) return false;


    char buf[1024]{};
    const char* value = pString.asValuePointer()->getStringChars();
    strlcpy(buf, value, 1024);
    bool result = ImGui::InputText(text, buf,1024, flags);
    if (result) {
        *pString.asValuePointer() = Value(std::string(buf));
    }
    return result;
}

// IMGUI_API bool          ColorEdit4(const char* label, float col[4], ImGuiColorEditFlags flags = 0);
DEFINE_FUNCTION(ImColorEdit, bool, (const char* label, ImVec4* pVec, int flags, bool using_rgba_u8), (0, true),
                     "Color Edit with ImVec4.Default is rgba U8")
{
    float col[4];
    col[0] = pVec->x * (using_rgba_u8 ? (1.0f / 255.f) : 1.f);
    col[1] = pVec->y * (using_rgba_u8 ? (1.0f / 255.f) : 1.f);
    col[2] = pVec->z * (using_rgba_u8 ? (1.0f / 255.f) : 1.f);
    col[3] = pVec->w * (using_rgba_u8 ? (1.0f / 255.f) : 1.f);
    if (ImGui::ColorEdit4(label,col,flags)) {
        pVec->x  = col[0] * (using_rgba_u8 ? 255.f : 1.f);
        pVec->y  = col[1] * (using_rgba_u8 ? 255.f : 1.f);
        pVec->z  = col[2] * (using_rgba_u8 ? 255.f : 1.f);
        pVec->w  = col[3] * (using_rgba_u8 ? 255.f : 1.f);
        return true;
    }
    return false;
}

// -----------------------------------------------------------------------------
// =============================================================================
//  ImGui Boxes
// =============================================================================
DEFINE_FUNCTION(ImCombo, bool, (
    const char* label
    , Value pIndex
    , VectorValueObject* listObj
    , S32 flags),
    (0),
                "return true if changed add a varname as reference. \n"
                "@var pIndex current item index reference\n"
                "@var ItemsTabSeparated tab separated list of items \n"
) {

    if (!pIndex.isValuePointer() || !pIndex.asValuePointer()) return false;

    S32 index = pIndex.asValuePointer()->getInt();
    bool valueChanged = false;
    std::string preview = index >= 0 && index < listObj->getSize()
            ? listObj->getElementsRef()[index].toString()
            : "---";
    if (ImGui::BeginCombo(label,preview.c_str(),flags))
    {
        S32 iter = 0;
        for (auto ele: listObj->getElementsRef()) {
            std::string str = ele.toString();
            if (str.empty()) continue;
            const bool isSelected = (iter == index);
            if (ImGui::Selectable(str.c_str(), isSelected)) {
                index = iter;
                valueChanged = true;
            }
            if (isSelected) {
                ImGui::SetItemDefaultFocus();
            }
            iter++;
        }
        ImGui::EndCombo();
    }
    if (valueChanged) {
        *pIndex.asValuePointer() = Value(index);
    }
    return valueChanged;
}

// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImListBox, bool, (
        const char* label
        , Value pIndex
        , VectorValueObject* listObj
        , S32 height_in_items),
        (-1),
        "return true if changed add a varname as reference. \n"
        "@var currentItemIndexVarName is the name of variable where the current item index lives\n"
        "@var ItemsTabSeparated tab separated list of items \n"
) {

    if (!pIndex.isValuePointer() || !pIndex.asValuePointer()) return false;

    S32 index = pIndex.asValuePointer()->getInt();
    bool valueChanged = false;
    U32 count = listObj->getSize();
    if (ImGui::BeginListBox(label,
            height_in_items > 0
                ? ImVec2(0, height_in_items * ImGui::GetTextLineHeightWithSpacing())
                : ImVec2(0,0)
        ))
    {
        S32 iter = 0;
        for (auto ele: listObj->getElementsRef()) {
            std::string str = ele.toString();
            if (str.empty()) continue;
            const bool isSelected = (iter == index);
            if (ImGui::Selectable(str.c_str(), isSelected)) {
                index = iter;
                valueChanged = true;
            }
            if (isSelected) {
                ImGui::SetItemDefaultFocus();
            }
            iter++;
        }
        ImGui::EndListBox();
    }
    if (valueChanged) {
        *pIndex.asValuePointer() = Value(index);
    }
    return valueChanged;
}
// -----------------------------------------------------------------------------
// =============================================================================
// Popups
// =============================================================================
DEFINE_FUNCTION(ImBeginPopupContextItem, bool, (const std::string&  contextId, S32 popupFlags),("",0),"") {
    return ImGui::BeginPopupContextItem(!contextId.empty() ? contextId.c_str() : nullptr, popupFlags);
}
DEFINE_FUNCTION(ImBeginPopupContextWindow, bool, (const std::string&  contextId, S32 popupFlags),("",0),"") {
    return  ImGui::BeginPopupContextWindow(!contextId.empty() ? contextId.c_str() : nullptr, popupFlags);
}

DEFINE_FUNCTION(ImBeginPopup, bool, (const std::string&  contextId, S32 popupFlags),("",0),"") {
    return ImGui::BeginPopup(!contextId.empty() ? contextId.c_str() : nullptr, popupFlags);
}

DEFINE_FUNCTION(ImBeginPopupModal, bool, (const std::string&  name, Value pOpen, S32 windowFlags),("", 0 ),"")
{

    if (pOpen.isValuePointer() && pOpen.asValuePointer()) {
        bool value = pOpen.asValuePointer()->getBool();
        if (ImGui::BeginPopupModal(name.c_str(), &value, windowFlags)) {
            *pOpen.asValuePointer() = Value(value);
            return true;
        }
        return false;
    }
    return ImGui::BeginPopupModal(name.c_str());
}


DEFINE_FUNCTION(ImIsPopupOpen, bool, (const std::string&  contextId, S32 popupFlags),(0),"") {
    return ImGui::IsPopupOpen(contextId.c_str(), popupFlags);
}
DEFINE_FUNCTION(ImOpenPopup, void, (const std::string&  contextId, S32 popupFlags),("",0),"call to mark popup as open (don't call every frame!).") {
    ImGui::OpenPopup(!contextId.empty() ? contextId.c_str() : nullptr, popupFlags);
}

DEFINE_FUNCTION(ImOpenPopupOnItemClick, void, (const std::string&  contextId, S32 popupFlags),("",1),
                     "helper to open popup when clicked on last item. Default to ImGuiPopupFlags_MouseButtonRight == 1.\n"
                     "(note: actually triggers on the mouse _released_ event to be consistent with popup behaviors)") {
    ImGui::OpenPopupOnItemClick(!contextId.empty() ? contextId.c_str() : nullptr, popupFlags);
}

DEFINE_FUNCTION(ImCloseCurrentPopup, void, (const std::string&  contextId, S32 popupFlags),("",0),"close the current popup") {
    ImGui::CloseCurrentPopup();
}

DEFINE_FUNCTION(ImEndPopup, void, (),(),"") { ImGui::EndPopup();}
// -----------------------------------------------------------------------------
// =============================================================================
// Window Menu Bars
// =============================================================================
DEFINE_FUNCTION(ImBeginMenuBar, bool, (),() ,
                     "Append to menu-bar of current window (requires ImGuiWindowFlags_MenuBar flag set on parent window).\n"
                     "Only call ImEndMenuBar() if this returns true.\n") {
    return ImGui::BeginMenuBar();
}
DEFINE_FUNCTION(ImEndMenuBar, void, (),() ,
                     "Only call if ImBeginMenuBar() returned true.\n") {
    ImGui::EndMenuBar();
}
// =============================================================================
// Main Menu Bars (Full Screen)
// =============================================================================
DEFINE_FUNCTION(ImBeginMainMenuBar, bool, (), (),
                     "Create and append to a full screen menu-bar.\n"
                     "Only call ImEndMainMenuBar() if this returns true.\n") {
    return ImGui::BeginMainMenuBar();
}
DEFINE_FUNCTION(ImEndMainMenuBar, void, (),() ,
                     "Only call if ImBeginMainMenuBar() returned true.\n") {
    ImGui::EndMainMenuBar();
}
// =============================================================================
// Sub-Menus
// =============================================================================
DEFINE_FUNCTION(ImBeginMenu, bool, (const char* label, bool enabled), (true),
                     "Create a sub-menu entry. Only call ImEndMenu() if this returns true.\n") {
    return ImGui::BeginMenu(label, enabled);
}
DEFINE_FUNCTION(ImEndMenu, void, (),() ,
                     "Only call if ImBeginMenu() returned true.\n") {
    ImGui::EndMenu();
}
// =============================================================================
// Menu Items
// =============================================================================
// Standard variant (returns true when clicked/activated)
DEFINE_FUNCTION(ImMenuItem, bool, (const char* label, const char* shortcut, bool selected, bool enabled), ("", false, true),
                     "Renders a standard menu item. Returns true when activated.\n") {
    const char* shortcutPtr = (shortcut && shortcut[0] != '\0') ? shortcut : nullptr;
    return ImGui::MenuItem(label, shortcutPtr, selected, enabled);
}

DEFINE_FUNCTION(ImMenuItemToggle, bool, (const char* label, const char* shortcut, Value pBool, bool enabled), (true),
                     "Renders a menu item with a checkbox toggle tied to a script variable.\n"
                     "Returns true if the state changed.\n") {

    if (!pBool.isValuePointer() || !pBool.asValuePointer()) return false;
    const char* shortcutPtr = (shortcut && shortcut[0] != '\0') ? shortcut : nullptr;

    bool value = pBool.asValuePointer()->getBool();
    bool result = ImGui::MenuItem(label, shortcutPtr, &value, enabled);

    if (result) {
        *pBool.asValuePointer() = value;
    }
    return result;
}
// -----------------------------------------------------------------------------
// wrapped Context menu adding menuitems and do a callback
DEFINE_FUNCTION(ImContextMenu, bool, (
    const char* contextId
    , VectorValueObject* menuEntries
    , Value pIndex
    ), (),
        "Opens a context menu on right-click for the previous widget.\n"
        "@param contextId Unique ID for the popup (optional)\n"
        "@param Vector Menuitems\n"
        "@param pIndex reference to clicked item index\n"
) {
    const char* popupId = (contextId && contextId[0] != '\0') ? contextId : nullptr;
    if (ImGui::BeginPopupContextItem(popupId)) {
        U32 count = menuEntries->getSize();

        for (U32 i = 0; i < count; ++i) {
            if (!menuEntries->getElementsRef()[i].isString()) continue;
            const char* item = menuEntries->getElementsRef()[i].getStringChars();
            if (!item || item[0] == '\0') {
                continue;
            }
            if (strcmp(item, "-") == 0) {
                ImGui::Separator();
                continue;
            }
            if (ImGui::MenuItem(item)) {
                if (pIndex.isValuePointer() && pIndex.asValuePointer()) {
                    *pIndex.asValuePointer() = i;
                }
                ImGui::EndPopup();
                return true;
            }
        }
        ImGui::EndPopup();
    }
    return false;
}
// =============================================================================
// Mouse Status (Global & Last Item)
// =============================================================================

DEFINE_FUNCTION(ImIsItemHovered, bool, (S32 flags), (0),
                     "Returns true if the last item is hovered by the mouse.\n"
                     "@param flags ImGuiHoveredFlags configuration options.\n") {
    return ImGui::IsItemHovered(flags);
}

DEFINE_FUNCTION(ImIsItemClicked, bool, (S32 mouseButton), (0),
                     "Returns true if the last item was clicked.\n"
                     "@param mouseButton 0 = Left, 1 = Right, 2 = Middle.\n") {
    return ImGui::IsItemClicked(mouseButton);
}

DEFINE_FUNCTION(ImIsItemDoubleClicked, bool, (), (),
                     "Returns true if the last item was double-clicked.\n") {
    // ImGui lacks a direct 'IsItemDoubleClicked', we check hover + double click status
    return ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left);
}

DEFINE_FUNCTION(ImIsMouseClicked, bool, (S32 mouseButton, bool repeat), (0, false),
                     "Returns true if the mouse button went from down to up in this frame globally.\n") {
    return ImGui::IsMouseClicked(mouseButton, repeat);
}

DEFINE_FUNCTION(ImIsMouseDown, bool, (S32 mouseButton), (0),
                     "Returns true if the mouse button is currently held down globally.\n") {
    return ImGui::IsMouseDown(mouseButton);
}
// =============================================================================
// Mouse Status (Global & Positional)
// =============================================================================

DEFINE_FUNCTION(ImIsMouseReleased, bool, (S32 mouseButton), (0),
                     "Returns true if the mouse button went from down to up in this frame globally.\n") {
    return ImGui::IsMouseReleased(mouseButton);
}

DEFINE_FUNCTION(ImIsMouseDoubleClicked, bool, (S32 mouseButton), (0),
                     "Returns true if the mouse button was double-clicked globally.\n") {
    return ImGui::IsMouseDoubleClicked(mouseButton);
}

DEFINE_FUNCTION(ImIsMouseReleasedWithDelay, bool, (S32 mouseButton, F32 delay), (0, -1.0f),
                     "Returns true for a delayed mouse release event.\n") {
    // If delay is negative or left default, automatically match ImGui's double-click window timing
    if (delay < 0.0f) {
        delay = ImGui::GetIO().MouseDoubleClickTime;
    }
    return ImGui::IsMouseReleasedWithDelay(mouseButton, delay);
}

DEFINE_FUNCTION(ImGetMouseClickedCount, S32, (S32 mouseButton), (0),
                     "Returns the number of successive mouse clicks recorded at the moment a click happens.\n") {
    return ImGui::GetMouseClickedCount(mouseButton);
}

DEFINE_FUNCTION(ImIsMouseHoveringRect, bool, (ImVec2 r_min, ImVec2 r_max, bool clip), (true),
                     "Checks if the mouse is hovering a specific global bounding box.\n") {
    return ImGui::IsMouseHoveringRect(r_min, r_max, clip);
}

DEFINE_FUNCTION(ImIsMousePosValid, bool, (ImVec2 pos), (),
                     "Returns true if the specified position (or current frame coordinate) is valid.\n") {
    return ImGui::IsMousePosValid(&pos);
}

DEFINE_FUNCTION(ImGetMousePos, ImVec2, (), (),
                     "Returns the global screen coordinates of the mouse cursor.\n") {
    return ImGui::GetMousePos();
}

DEFINE_FUNCTION(ImGetMousePosOnOpeningCurrentPopup, ImVec2, (),() ,
                     "Returns the mouse coordinates captured exactly at the moment the current popup opened.\n") {
    return ImGui::GetMousePosOnOpeningCurrentPopup();
}

DEFINE_FUNCTION(ImIsMouseDragging, bool, (S32 mouseButton, F32 lockThreshold), (0, -1.0f),
                     "Returns true if the mouse is actively dragging past a specified motion threshold.\n") {
    return ImGui::IsMouseDragging(mouseButton, lockThreshold);
}

DEFINE_FUNCTION(ImGetMouseDragDelta, ImVec2, (S32 mouseButton, F32 lockThreshold), (0, -1.0f),
                     "Returns the total pixel distance shifted since dragging began.\n") {
    return ImGui::GetMouseDragDelta(mouseButton, lockThreshold);
}

DEFINE_FUNCTION(ImResetMouseDragDelta, void, (S32 mouseButton), (0),
                     "Resets the mathematical baseline origin for the current drag session to the current cursor spot.\n") {
    ImGui::ResetMouseDragDelta(mouseButton);
}

DEFINE_FUNCTION(ImSetNextFrameWantCaptureMouse, void, (bool wantCaptureMouse), (),
                     "Force-overrides the application-wide io.WantCaptureMouse layout flag for the next viewport pass.\n") {
    ImGui::SetNextFrameWantCaptureMouse(wantCaptureMouse);
}

// =============================================================================
// Keyboard & Shortcuts
// =============================================================================

DEFINE_FUNCTION(ImIsKeyDown, bool, (S32 imguiKey),() ,
                     "Returns true if the specific ImGuiKey is currently held down.\n"
                     "@param imguiKey The native ImGuiKey enum integer value.\n") {
    return ImGui::IsKeyDown(static_cast<ImGuiKey>(imguiKey));
}

DEFINE_FUNCTION(ImIsKeyPressed, bool, (S32 imguiKey, bool repeat), (true),
                     "Returns true if the specific ImGuiKey was pressed down this frame.\n") {
    return ImGui::IsKeyPressed(static_cast<ImGuiKey>(imguiKey), repeat);
}

DEFINE_FUNCTION(ImShortcut, bool, (S32 imguiKeyChord),(),
                     "Evaluates a full key chord shortcut (e.g., Ctrl+S).\n"
                     "Automatically handles modifier routing and avoids execution if an input text field is active.\n"
                     "@param imguiKeyChord ImGuiKey combined with modifiers like ImGuiMod_Ctrl.\n") {
    ImGuiKey key = static_cast<ImGuiKey>(imguiKeyChord & ~ImGuiMod_Mask_);

    if (!ImGui::IsKeyPressed(key)) {
        return false;
    }

    bool reqCtrl  = (imguiKeyChord & ImGuiMod_Ctrl)  != 0;
    bool reqShift = (imguiKeyChord & ImGuiMod_Shift) != 0;
    bool reqAlt   = (imguiKeyChord & ImGuiMod_Alt)   != 0;
    bool reqSuper = (imguiKeyChord & ImGuiMod_Super) != 0;

    ImGuiIO& io = ImGui::GetIO();

    if (io.KeyCtrl  != reqCtrl)  return false;
    if (io.KeyShift != reqShift) return false;
    if (io.KeyAlt   != reqAlt)   return false;
    if (io.KeySuper != reqSuper) return false;

    if (ImGui::GetActiveID() != 0) {
        return false;
    }

    return true;
}


// =============================================================================
// Active Focus / State
// =============================================================================

DEFINE_FUNCTION(ImIsItemActive, bool, (), (),
                     "Returns true if the last item is currently active (e.g., being dragged, slider adjusting, input typed into).\n") {
    return ImGui::IsItemActive();
}

DEFINE_FUNCTION(ImIsItemFocused, bool, (), (),
                     "Returns true if the last item has keyboard focus.\n") {
    return ImGui::IsItemFocused();
}

// =============================================================================
// Window DrawList API
// =============================================================================
DEFINE_FUNCTION(ImDrawLine, void, (F32 p1_x, F32 p1_y, F32 p2_x, F32 p2_y, ImVec4 color, F32 thickness), (1.0f),
                     "Draws a line using raw coordinates and a native ImVec4 struct.\n") {
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    // Direct translation using your inline helper and ImGui's internal packing
    ImU32 packedColor = ImGui::ColorConvertFloat4ToU32(color);

    drawList->AddLine(ImVec2(p1_x, p1_y), ImVec2(p2_x, p2_y), packedColor, thickness);
}

DEFINE_FUNCTION(ImDrawRect, void, (F32 min_x, F32 min_y, F32 max_x, F32 max_y, ImVec4 color, F32 rounding, S32 flags, F32 thickness), (0.0f, 0, 1.0f),
                     "Draws an unfilled rectangle using flat coordinates.\n") {
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImU32 packedColor = ImGui::ColorConvertFloat4ToU32(color);

    drawList->AddRect(ImVec2(min_x, min_y), ImVec2(max_x, max_y), packedColor, rounding, flags, thickness);
}

DEFINE_FUNCTION(ImDrawRectFilled, void, (F32 min_x, F32 min_y, F32 max_x, F32 max_y, ImVec4 color, F32 rounding, S32 flags), (0.0f, 0),
                     "Draws a filled rectangle using flat coordinates.\n") {
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImU32 packedColor = ImGui::ColorConvertFloat4ToU32(color);

    drawList->AddRectFilled(ImVec2(min_x, min_y), ImVec2(max_x, max_y), packedColor, rounding, flags);
}

DEFINE_FUNCTION(ImDrawCircle, void, (F32 center_x, F32 center_y, F32 radius, ImVec4 color, S32 segments, F32 thickness), (0, 1.0f),
                     "Draws an unfilled circle using flat coordinates.\n") {
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImU32 packedColor = ImGui::ColorConvertFloat4ToU32(color);

    drawList->AddCircle(ImVec2(center_x, center_y), radius, packedColor, segments, thickness);
}

DEFINE_FUNCTION(ImDrawCircleFilled, void, (F32 center_x, F32 center_y, F32 radius, ImVec4 color, S32 segments), (0),
                     "Draws a filled circle using flat coordinates.\n") {
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImU32 packedColor = ImGui::ColorConvertFloat4ToU32(color);

    drawList->AddCircleFilled(ImVec2(center_x, center_y), radius, packedColor, segments);
}

DEFINE_FUNCTION(ImDrawText, void, (F32 pos_x, F32 pos_y, ImVec4 color, const char* text),() ,
    "Draws a text string directly onto the current window draw list using flat coordinates.\n"
    "@param pos_x X position on screen.\n"
    "@param pos_y Y position on screen.\n"
    "@param color Native ImVec4 struct.\n"
    "@param text The string message to draw.\n") {
    if (!text || text[0] == '\0') {
        return;
    }

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImU32 packedColor = ImGui::ColorConvertFloat4ToU32(color);

    // Renders using the default active font and font size
    drawList->AddText(ImVec2(pos_x, pos_y), packedColor, text);
}


// =============================================================================
//  ImGui Tables
// =============================================================================
DEFINE_FUNCTION(ImBeginTable, bool, (const char* str_id, S32 column, S32 flags, F32 outer_size_x, F32 outer_size_y, F32 inner_width), (0, 0.0f, 0.0f, 0.0f),
            "Begins a ImGui table framework.\n"
            "Only call ImEndTable() if this returns true.\n"
            "@param flags Combination of ImGuiTableFlags enums.\n") {
    return ImGui::BeginTable(str_id, column, flags, ImVec2(outer_size_x, outer_size_y), inner_width);
}

DEFINE_FUNCTION(ImEndTable, void, (), (),
        "Only call if ImBeginTable() returned true.\n") {
    ImGui::EndTable();
}

DEFINE_FUNCTION(ImTableSetupColumn, void, (const char* label, S32 flags, F32 init_width_or_weight, S32 user_id), (0, 0.0f, 0),
        "Submits configuration properties for a single column. Must be called before ImTableHeadersRow().\n"
        "@param flags Combination of ImGuiTableColumnFlags enums.\n") {
    ImGui::TableSetupColumn(label, flags, init_width_or_weight, static_cast<ImGuiID>(user_id));
}

DEFINE_FUNCTION(ImTableHeadersRow, void, (), (),
        "Submits a header row layout automatically based on your ImTableSetupColumn definitions.\n") {
    ImGui::TableHeadersRow();
}

DEFINE_FUNCTION(ImTableNextRow, void, (S32 row_flags, F32 min_row_height), (0, 0.0f),
        "Appends a new row to the table grid layout.\n") {
    ImGui::TableNextRow(row_flags, min_row_height);
}

DEFINE_FUNCTION(ImTableSetColumnIndex, bool, (S32 column_index), (),
        "Moves the cell cursor to the specific column index within the current row.\n"
        "Returns true if the column is visible and should be rendered.\n") {
    return ImGui::TableSetColumnIndex(column_index);
}

DEFINE_FUNCTION(ImTableSetupScrollFreeze, void, (S32 cols, S32 rows),() ,
        "Freezes specific top rows or left columns so they stay visible when scrolling.\n") {
    ImGui::TableSetupScrollFreeze(cols, rows);
}

// =============================================================================
//  ImGui TreeNode / CollapsingHeader
// =============================================================================

DEFINE_FUNCTION(ImCollapsingHeader, bool, (const char* label, S32 treeNodeFlags), (0),
        "Creates a banner that toggles the visibility of the elements inside it.\n"
        "@param label The text displayed on the header.\n"
        "@param treeNodeFlags Example: ImGuiTreeNodeFlags_DefaultOpen, the header starts opened.\n") {

    return ImGui::CollapsingHeader(label, treeNodeFlags);
}

DEFINE_FUNCTION(ImTreeNode, bool, (const char* label,  S32 treeNodeFlags), (0),
        "Creates a tree node with an arrow that can be expanded or collapsed.\n"
        "Must be paired with ImGuiTreePop if it returns true.\n"
        "@param label The text displayed on the node.\n"
        "@param treeNodeFlags Example: ImGuiTreeNodeFlags_DefaultOpen, the node starts expanded.\n") {

    // default ?! ImGuiTreeNodeFlags_DefaultOpen;

    return ImGui::TreeNodeEx(label, treeNodeFlags);
}

DEFINE_FUNCTION(ImTreePop, void, (),() ,
        "Closes a previously opened ImGuiTreeNode. Must be called if ImGuiTreeNode returned true.\n") {
    ImGui::TreePop();
}
// ============================================================================
// Parameters stacks (shared)
// ============================================================================

DEFINE_FUNCTION(ImPushStyleColor, void, (S32 idx, ImVec4 col),() ,
        "Modifies a style color using an ImVec4.\n"
        "@param idx The ImGuiCol_ constant.\n"
        "@param col The color vector (RGBA) as ImVec4.\n") {
    ImGui::PushStyleColor((ImGuiCol)idx, col);
}

DEFINE_FUNCTION(ImPopStyleColor, void, (S32 count), (1),
        "Pops one or multiple colors from the style color stack.\n"
        "@param count Optional. Number of colors to pop from the stack.\n") {
    ImGui::PopStyleColor(count);
}

DEFINE_FUNCTION(ImPushStyleVar, void, (S32 idx, F32 val), (),
        "Modifies a style F32 variable.\n"
        "@param idx The ImGuiStyleVar_ constant.\n"
        "@param val The F32 value to set.\n") {
    ImGui::PushStyleVar((ImGuiStyleVar)idx, val);
}

DEFINE_FUNCTION(ImPushStyleVarVec, void, (S32 idx, ImVec2 val), (),
        "Modifies a style ImVec2 variable.\n"
        "@param idx The ImGuiStyleVar_ constant.\n"
        "@param val The ImVec2 vector value to set.\n") {
    ImGui::PushStyleVar((ImGuiStyleVar)idx, val);
}

DEFINE_FUNCTION(ImPushStyleVarX, void, (S32 idx, F32 val_x), (),
        "Modifies the X component of a style ImVec2 variable.\n"
        "@param idx The ImGuiStyleVar_ constant.\n"
        "@param val_x The F32 value for the X component.\n") {
    ImGui::PushStyleVarX((ImGuiStyleVar)idx, val_x);
}

DEFINE_FUNCTION(ImPushStyleVarY, void, (S32 idx, F32 val_y),() ,
        "Modifies the Y component of a style ImVec2 variable.\n"
        "@param idx The ImGuiStyleVar_ constant.\n"
        "@param val_y The F32 value for the Y component.\n") {
    ImGui::PushStyleVarY((ImGuiStyleVar)idx, val_y);
}

DEFINE_FUNCTION(ImPopStyleVar, void, (S32 count), (1),
        "Pops one or multiple variables from the style variable stack.\n"
        "@param count Optional. Number of variables to pop from the stack.\n") {
    ImGui::PopStyleVar(count);
}

DEFINE_FUNCTION(ImPushItemFlag, void, (S32 option, bool enabled),( ),
        "Modifies a specified shared item flag (internal/advanced ImGui features).\n"
        "@param option The ImGuiItemFlags_ constant.\n"
        "@param enabled Whether the flag should be active or inactive.\n") {
    ImGui::PushItemFlag((ImGuiItemFlags)option, enabled);
}

DEFINE_FUNCTION(ImPopItemFlag, void, (),() ,
        "Pops an item flag from the item flags stack.\n") {
    ImGui::PopItemFlag();
}

// ============================================================================
// Parameters stacks (current window)
// ============================================================================

DEFINE_FUNCTION(ImPushItemWidth, void, (F32 item_width),() ,
        "Pushes the width of items for common large widgets. >0.0f: pixels, <0.0f: align to right.\n"
        "@param item_width The width configuration.\n") {
    ImGui::PushItemWidth(item_width);
}

DEFINE_FUNCTION(ImPopItemWidth, void, (),() ,
        "Pops an item width from the item width stack.\n") {
    ImGui::PopItemWidth();
}

DEFINE_FUNCTION(ImSetNextItemWidth, void, (F32 item_width),() ,
        "Sets the width of the NEXT common large widget only.\n"
        "@param item_width The width configuration.\n") {
    ImGui::SetNextItemWidth(item_width);
}

DEFINE_FUNCTION(ImCalcItemWidth, F32, (),() ,
        "Calculates the width of the item given pushed settings and current cursor position.\n") {
    return ImGui::CalcItemWidth();
}

DEFINE_FUNCTION(ImPushTextWrapPos, void, (F32 wrap_local_pos_x), (0.0f),
        "Pushes word-wrapping position for text commands. <0.0f: no wrap, 0.0f: wrap to window end.\n"
        "@param wrap_local_pos_x Optional. Position in window local space.\n") {
    ImGui::PushTextWrapPos(wrap_local_pos_x);
}

DEFINE_FUNCTION(ImPopTextWrapPos, void, (),() ,
        "Pops a text wrap position from the stack.\n") {
    ImGui::PopTextWrapPos();
}

// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImPushFontSize, void, (F32 sizeInPixels),()
    , "Push a dynamic pixel size for the current font context.\n"
      " - replacement for SetWindowFontScale, dont forget to call ImPopFontSize")
{
    ImGui::PushFont(nullptr, sizeInPixels);
}
// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImPopFontSize, void, (),() , "Pop the current dynamic font size context.")
{
    ImGui::PopFont();
}
// -----------------------------------------------------------------------------
// Text Utilities
// IMGUI_API ImVec2        CalcTextSize(const char* text, const char* text_end = NULL, bool hide_text_after_double_hash = false, float wrap_width = -1.0f);
// -----------------------------------------------------------------------------
DEFINE_FUNCTION(ImCalcTextSize, ImVec2, (const char* text, bool hideTextAfterDoubleHash, F32 wrapWidth), (false, -1.0f),
                     "Calculate the bounding size of a text string in pixels based on the current font and scale configuration.")
{
    if (!text || text[0] == '\0') {
        return ImVec2(0.0f, 0.0f);
    }

    return ImGui::CalcTextSize(text, nullptr, hideTextAfterDoubleHash, wrapWidth);
}


// ============================================================================
// Cursor
// ============================================================================
// IMGUI_API ImVec2        GetCursorScreenPos();                                           // cursor position, absolute coordinates. THIS IS YOUR BEST FRIEND (prefer using this rather than GetCursorPos(), also more useful to work with ImDrawList API).
DEFINE_FUNCTION(ImGetCursorScreenPos, ImVec2, (),() , "Get absolute cursor position in screen coordinates.")
{
    return ImGui::GetCursorScreenPos();
}

// -----------------------------------------------------------------------------
// IMGUI_API void          SetCursorScreenPos(const ImVec2& pos);                          // cursor position, absolute coordinates. THIS IS YOUR BEST FRIEND.
DEFINE_FUNCTION(ImSetCursorScreenPos, void, (ImVec2 pos),() , "Set absolute cursor position in screen coordinates.")
{
    ImGui::SetCursorScreenPos(pos);
}
DEFINE_FUNCTION(ImSetCursorScreenPosXY, void, (F32 x, F32 y), (), "Set absolute cursor position in screen coordinates.")
{
    ImGui::SetCursorScreenPos({x,y});
}
// -----------------------------------------------------------------------------
// IMGUI_API ImVec2        GetContentRegionAvail();                                        // available space from current position. THIS IS YOUR BEST FRIEND.
DEFINE_FUNCTION(ImGetContentRegionAvail, ImVec2, (),() , "Get available space from the current layout position.")
{
    return ImGui::GetContentRegionAvail();
}

// -----------------------------------------------------------------------------
// IMGUI_API ImVec2        GetCursorStartPos();                                            // [window-local] initial cursor position, in window-local coordinates. Call GetCursorScreenPos() after Begin() to get the absolute coordinates version.
DEFINE_FUNCTION(ImGetCursorStartPos, ImVec2, (),() , "Get initial cursor placement in window-local coordinates.")
{
    return ImGui::GetCursorStartPos();
}
// -----------------------------------------------------------------------------
// IMGUI_API ImVec2        GetCursorPos();                                                 // [window-local] cursor position in window-local coordinates. This is not your best friend.
DEFINE_FUNCTION(ImGetCursorPos, ImVec2, (),() , "Get window-local cursor position.")
{
    return ImGui::GetCursorPos();
}
// -----------------------------------------------------------------------------
// IMGUI_API void          SetCursorPos(const ImVec2& local_pos);                          // [window-local] "
DEFINE_FUNCTION(ImSetCursorPos, void, (ImVec2 local_pos),() , "Set window-local cursor position.")
{
    ImGui::SetCursorPos(local_pos);
}
// -----------------------------------------------------------------------------
// IMGUI_API float         GetCursorPosX();                                                // [window-local] "
DEFINE_FUNCTION(ImGetCursorPosX, F32, (),() , "Get window-local cursor X position.")
{
    return ImGui::GetCursorPosX();
}

// -----------------------------------------------------------------------------
// IMGUI_API void          SetCursorPosX(float local_x);                                   // [window-local] "
DEFINE_FUNCTION(ImSetCursorPosX, void, (F32 local_x),() , "Set window-local cursor X position.")
{
    ImGui::SetCursorPosX(local_x);
}

// -----------------------------------------------------------------------------
// IMGUI_API float         GetCursorPosY();                                                // [window-local] "
DEFINE_FUNCTION(ImGetCursorPosY, F32, (),() , "Get window-local cursor Y position.")
{
    return ImGui::GetCursorPosY();
}

// -----------------------------------------------------------------------------
// IMGUI_API void          SetCursorPosY(float local_y);                                   // [window-local] "
DEFINE_FUNCTION(ImSetCursorPosY, void, (F32 local_y),() , "Set window-local cursor Y position.")
{
    ImGui::SetCursorPosY(local_y);
}


// -----------------------------------------------------------------------------
// -----------------------------------------------------------------------------
} // namespace DreiZehn
