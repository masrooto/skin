#pragma once
#include "../../ext/ImGui 1.90/imgui.h"

namespace ImGuiTheme {
    void SetModernDarkTheme() {
        ImGuiStyle& style = ImGui::GetStyle();
        ImVec4* colors = style.Colors;

        // Modern Dark Theme with Yellow/Orange accents
        colors[ImGuiCol_WindowBg] = ImVec4(0.09f, 0.09f, 0.10f, 0.95f);
        colors[ImGuiCol_ChildBg] = ImVec4(0.12f, 0.12f, 0.13f, 1.0f);
        colors[ImGuiCol_PopupBg] = ImVec4(0.09f, 0.09f, 0.10f, 0.95f);
        colors[ImGuiCol_Border] = ImVec4(0.20f, 0.20f, 0.22f, 0.5f);
        colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.0f);
        colors[ImGuiCol_FrameBg] = ImVec4(0.15f, 0.15f, 0.16f, 1.0f);
        colors[ImGuiCol_FrameBgHovered] = ImVec4(0.20f, 0.20f, 0.22f, 1.0f);
        colors[ImGuiCol_FrameBgActive] = ImVec4(0.25f, 0.25f, 0.27f, 1.0f);
        colors[ImGuiCol_TitleBg] = ImVec4(0.08f, 0.08f, 0.09f, 1.0f);
        colors[ImGuiCol_TitleBgActive] = ImVec4(0.15f, 0.15f, 0.16f, 1.0f);
        colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.08f, 0.08f, 0.09f, 0.7f);
        colors[ImGuiCol_MenuBarBg] = ImVec4(0.12f, 0.12f, 0.13f, 1.0f);
        colors[ImGuiCol_ScrollbarBg] = ImVec4(0.12f, 0.12f, 0.13f, 1.0f);
        colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.30f, 0.30f, 0.32f, 1.0f);
        colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.35f, 0.35f, 0.37f, 1.0f);
        colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.40f, 0.40f, 0.42f, 1.0f);
        colors[ImGuiCol_CheckMark] = ImVec4(1.0f, 0.84f, 0.0f, 1.0f); // Yellow
        colors[ImGuiCol_SliderGrab] = ImVec4(1.0f, 0.84f, 0.0f, 1.0f); // Yellow
        colors[ImGuiCol_SliderGrabActive] = ImVec4(1.0f, 0.90f, 0.0f, 1.0f); // Bright Yellow
        colors[ImGuiCol_Button] = ImVec4(1.0f, 0.84f, 0.0f, 0.8f); // Yellow
        colors[ImGuiCol_ButtonHovered] = ImVec4(1.0f, 0.90f, 0.0f, 1.0f); // Bright Yellow
        colors[ImGuiCol_ButtonActive] = ImVec4(0.95f, 0.78f, 0.0f, 1.0f); // Dark Yellow
        colors[ImGuiCol_Header] = ImVec4(1.0f, 0.84f, 0.0f, 0.7f); // Yellow
        colors[ImGuiCol_HeaderHovered] = ImVec4(1.0f, 0.90f, 0.0f, 0.9f); // Bright Yellow
        colors[ImGuiCol_HeaderActive] = ImVec4(1.0f, 0.84f, 0.0f, 1.0f); // Yellow
        colors[ImGuiCol_Separator] = ImVec4(0.20f, 0.20f, 0.22f, 0.5f);
        colors[ImGuiCol_SeparatorHovered] = ImVec4(1.0f, 0.84f, 0.0f, 0.7f);
        colors[ImGuiCol_SeparatorActive] = ImVec4(1.0f, 0.84f, 0.0f, 1.0f);
        colors[ImGuiCol_ResizeGrip] = ImVec4(1.0f, 0.84f, 0.0f, 0.5f);
        colors[ImGuiCol_ResizeGripHovered] = ImVec4(1.0f, 0.84f, 0.0f, 0.7f);
        colors[ImGuiCol_ResizeGripActive] = ImVec4(1.0f, 0.84f, 0.0f, 1.0f);
        colors[ImGuiCol_Tab] = ImVec4(0.15f, 0.15f, 0.16f, 1.0f);
        colors[ImGuiCol_TabHovered] = ImVec4(1.0f, 0.84f, 0.0f, 0.7f);
        colors[ImGuiCol_TabActive] = ImVec4(1.0f, 0.84f, 0.0f, 1.0f);
        colors[ImGuiCol_TabUnfocused] = ImVec4(0.12f, 0.12f, 0.13f, 1.0f);
        colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.18f, 0.18f, 0.19f, 1.0f);
        colors[ImGuiCol_PlotLines] = ImVec4(1.0f, 0.84f, 0.0f, 1.0f);
        colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.0f, 0.90f, 0.0f, 1.0f);
        colors[ImGuiCol_PlotHistogram] = ImVec4(1.0f, 0.84f, 0.0f, 1.0f);
        colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.0f, 0.90f, 0.0f, 1.0f);
        colors[ImGuiCol_TextSelectedBg] = ImVec4(1.0f, 0.84f, 0.0f, 0.3f);
        colors[ImGuiCol_DragDropTarget] = ImVec4(1.0f, 0.84f, 0.0f, 0.9f);
        colors[ImGuiCol_NavHighlight] = ImVec4(1.0f, 0.84f, 0.0f, 1.0f);
        colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.0f, 1.0f, 1.0f, 0.7f);
        colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.2f);
        colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.5f);
        colors[ImGuiCol_Text] = ImVec4(0.95f, 0.95f, 0.95f, 1.0f);
        colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.0f);

        // Style improvements
        style.WindowPadding = ImVec2(12.0f, 12.0f);
        style.FramePadding = ImVec2(8.0f, 6.0f);
        style.ItemSpacing = ImVec2(10.0f, 6.0f);
        style.ItemInnerSpacing = ImVec2(8.0f, 6.0f);
        style.IndentSpacing = 20.0f;
        style.FrameRounding = 5.0f;
        style.GrabRounding = 4.0f;
        style.WindowBorderSize = 1.0f;
        style.FrameBorderSize = 0.0f;
        style.PopupBorderSize = 1.0f;
    }
}
