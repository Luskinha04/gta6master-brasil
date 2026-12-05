#pragma once

// Original trainer layout and actions are preserved; this file is presentation only.
#include <imgui.h>
#include <imgui_internal.h>
#include <cstring>

namespace vi_theme {
inline constexpr ImU32 pink = IM_COL32(255, 72, 158, 255);
inline constexpr ImU32 cyan = IM_COL32(91, 221, 255, 255);
inline constexpr ImU32 muted = IM_COL32(170, 163, 192, 255);

inline void gradient(ImDrawList* draw, ImVec2 a, ImVec2 b, float radius = 0.0f) {
    const int first = draw->VtxBuffer.Size;
    draw->AddRectFilled(a, b, ImGui::GetColorU32(ImVec4(1, 1, 1, 1)), radius);
    ImGui::ShadeVertsLinearColorGradientKeepAlpha(draw, first, draw->VtxBuffer.Size,
        a, ImVec2(b.x, a.y), pink, cyan);
}

inline void apply(ImGuiStyle& s) {
    s.WindowPadding = ImVec2(16, 14);
    s.ItemSpacing = ImVec2(9, 9);
    s.FramePadding = ImVec2(10, 6);
    s.FrameRounding = 7;
    s.ChildRounding = 10;
    s.PopupRounding = 8;
    s.ScrollbarRounding = 7;
    s.GrabRounding = 5;
    s.WindowRounding = 0;
    s.WindowBorderSize = 0;
    s.ChildBorderSize = 1;
    s.Colors[ImGuiCol_Text] = ImVec4(.93f,.91f,.97f,1);
    s.Colors[ImGuiCol_TextDisabled] = ImVec4(.65f,.61f,.74f,1);
    s.Colors[ImGuiCol_WindowBg] = ImVec4(.055f,.05f,.10f,1);
    s.Colors[ImGuiCol_ChildBg] = ImVec4(.094f,.075f,.143f,1);
    s.Colors[ImGuiCol_PopupBg] = ImVec4(.105f,.085f,.155f,1);
    s.Colors[ImGuiCol_Border] = ImVec4(.22f,.17f,.30f,1);
    s.Colors[ImGuiCol_Separator] = s.Colors[ImGuiCol_Border];
    s.Colors[ImGuiCol_FrameBg] = ImVec4(.16f,.13f,.23f,1);
    s.Colors[ImGuiCol_FrameBgHovered] = ImVec4(.27f,.17f,.32f,1);
    s.Colors[ImGuiCol_FrameBgActive] = ImVec4(.32f,.18f,.37f,1);
    s.Colors[ImGuiCol_Button] = ImVec4(.25f,.14f,.28f,1);
    s.Colors[ImGuiCol_ButtonHovered] = ImVec4(.39f,.18f,.36f,1);
    s.Colors[ImGuiCol_ButtonActive] = ImVec4(.50f,.19f,.40f,1);
    s.Colors[ImGuiCol_Header] = ImVec4(.23f,.14f,.30f,1);
    s.Colors[ImGuiCol_HeaderHovered] = ImVec4(.38f,.18f,.33f,1);
    s.Colors[ImGuiCol_HeaderActive] = ImVec4(.44f,.18f,.37f,1);
    s.Colors[ImGuiCol_CheckMark] = ImGui::ColorConvertU32ToFloat4(cyan);
    s.Colors[ImGuiCol_SliderGrab] = ImGui::ColorConvertU32ToFloat4(pink);
    s.Colors[ImGuiCol_SliderGrabActive] = ImGui::ColorConvertU32ToFloat4(cyan);
    s.Colors[ImGuiCol_ScrollbarBg] = ImVec4(.09f,.07f,.13f,1);
    s.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(.34f,.25f,.46f,1);
    s.Colors[ImGuiCol_NavCursor] = ImGui::ColorConvertU32ToFloat4(cyan);
}

inline const char* visible_end(const char* label) {
    const char* id = std::strstr(label, "##");
    return id ? id : label + std::strlen(label);
}

// Vector line icons drawn in ImGui, no image or font dependencies.
inline void icon(ImDrawList* dl, int index, ImVec2 center, float scale, ImU32 color) {
    auto p = [&](float x,float y){return ImVec2(center.x+x*scale,center.y+y*scale);};
    auto line = [&](float x,float y,float a,float b){dl->AddLine(p(x,y),p(a,b),color,1.45f*scale);};
    auto circle = [&](float x,float y,float r){dl->AddCircle(p(x,y),r*scale,color,16,1.45f*scale);};
    auto rect = [&](float x,float y,float a,float b){dl->AddRect(p(x,y),p(a,b),color,2*scale,0,1.45f*scale);};
    switch(index) {
      case 0: circle(0,-4.8f,3); dl->AddBezierQuadratic(p(-6,7),p(0,-3),p(6,7),color,1.45f*scale); break;
      case 1: // vehicles
        rect(-8,-2,8,5); line(-6,-2,-4,-6); line(-4,-6,4,-6); line(4,-6,6,-2); circle(-5,5,2); circle(5,5,2); break;
      case 2: circle(0,0,7); circle(0,0,2); line(-9,0,-4,0); line(4,0,9,0); line(0,-9,0,-4); line(0,4,0,9); break;
      case 3: line(-8,-6,-3,-8); line(-3,-8,3,-5);line(3,-5,8,-7);line(8,-7,8,6);line(8,6,3,8);line(3,8,-3,5);line(-3,5,-8,7);line(-8,7,-8,-6);line(-3,-8,-3,5);line(3,-5,3,8);break;
      case 4: circle(0,0,8); dl->AddEllipse(p(0,0),ImVec2(3.5f*scale,8*scale),color,0,20,1.45f*scale); line(-7,0,7,0);break;
      case 5: line(-8,-5,8,-5);line(-8,0,8,0);line(-8,5,8,5);rect(-5,-7,-2,-3);rect(2,-2,5,2);rect(-1,3,2,7);break;
      case 6: rect(-8,-6,8,4);line(-3,7,3,7);line(0,4,0,7);break;
      case 7: rect(-6,-8,6,8);line(-3,-3,3,-3);line(-3,0,3,0);line(-3,3,3,3);break;
      case 8: line(-3,-5,-8,0);line(-8,0,-3,5);line(3,-5,8,0);line(8,0,3,5);line(2,-7,-2,7);break;
      default: circle(0,0,6);circle(0,0,2.5f);line(0,-9,0,-6);line(0,6,0,9);line(-9,0,-6,0);line(6,0,9,0);line(-6,-6,-4,-4);line(4,4,6,6);line(6,-6,4,-4);line(-4,4,-6,6);break;
    }
}

inline bool navigation(const char* label,int index,bool selected,bool compact,float dpi) {
    const float h = 36*dpi;
    const ImVec2 size(ImGui::GetContentRegionAvail().x,h);
    const bool pressed = ImGui::InvisibleButton(label,size,ImGuiButtonFlags_EnableNav);
    const auto a=ImGui::GetItemRectMin(), b=ImGui::GetItemRectMax();
    auto* dl=ImGui::GetWindowDrawList();
    if(selected) gradient(dl,a,b,7*dpi);
    else if(ImGui::IsItemHovered() || ImGui::IsItemFocused()) dl->AddRectFilled(a,b,IM_COL32(61,42,75,255),7*dpi);
    const ImU32 fg = ImGui::GetColorU32(selected ? ImVec4(.07f,.05f,.12f,1) : ImVec4(.79f,.75f,.85f,1));
    icon(dl,index,ImVec2(compact ? (a.x+b.x)*.5f : a.x+19*dpi,(a.y+b.y)*.5f),dpi,fg);
    if(!compact) dl->AddText(ImVec2(a.x+35*dpi,a.y+(h-ImGui::GetTextLineHeight())*.5f),fg,label,visible_end(label));
    else if(ImGui::IsItemHovered()) ImGui::SetTooltip("%.*s",int(visible_end(label)-label),label);
    if(ImGui::IsItemFocused()) dl->AddRect(a,b,ImGui::GetColorU32(ImGuiCol_NavCursor),7*dpi,0,1.5f*dpi);
    return pressed;
}

inline bool toggle(const char* label,bool* value) {
    const float h=ImGui::GetFrameHeight(), w=h*1.65f;
    const auto end=visible_end(label);
    const float total=w+ImGui::GetStyle().ItemInnerSpacing.x+ImGui::CalcTextSize(label,end).x;
    const bool pressed=ImGui::InvisibleButton(label,ImVec2(total,h),ImGuiButtonFlags_EnableNav);
    if(pressed) *value=!*value;
    const auto a=ImGui::GetItemRectMin();
    auto* dl=ImGui::GetWindowDrawList();
    const ImVec2 b(a.x+w,a.y+h);
    if(*value) gradient(dl,a,b,h*.5f);
    else dl->AddRectFilled(a,b,ImGui::GetColorU32(ImVec4(.28f,.24f,.35f,1)),h*.5f);
    dl->AddCircleFilled(ImVec2(*value?b.x-h*.5f:a.x+h*.5f,a.y+h*.5f),h*.35f,
        ImGui::GetColorU32(ImVec4(.95f,.94f,1,1)),16);
    dl->AddText(ImVec2(b.x+ImGui::GetStyle().ItemInnerSpacing.x,a.y+(h-ImGui::GetTextLineHeight())*.5f),
        ImGui::GetColorU32(ImGuiCol_Text),label,end);
    if(ImGui::IsItemFocused()) dl->AddRect(a,ImGui::GetItemRectMax(),ImGui::GetColorU32(ImGuiCol_NavCursor),h*.25f);
    return pressed;
}
} // namespace vi_theme
