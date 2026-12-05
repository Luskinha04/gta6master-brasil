#include "vi_theme.hpp"
#include "i18n.hpp"
#include <cassert>
#include <cstdio>
#include <string_view>
struct Entry { const char* en; const char* zh; const char* pt; };
constexpr Entry entries[] = {
#define MESSAGE(key,en,zh,pt) {en,zh,pt},
#include "translations.inc"
#undef MESSAGE
};
int main(){
    static_assert(sizeof(entries)/sizeof(entries[0])==495);
    ImGui::CreateContext();
    auto& io=ImGui::GetIO();
    io.DisplaySize=ImVec2(860,640);
    io.DeltaTime=1.0f/60;
    unsigned char* pixels; int w,h;
    io.Fonts->GetTexDataAsRGBA32(&pixels,&w,&h);
    vi_theme::apply(ImGui::GetStyle());
    io.IniFilename=nullptr;
    bool value=false, disabled=false, enabled=true;
    ImVec2 toggle_pos;
    for (int frame=0;frame<5;++frame){
        if(frame==2){io.AddMousePosEvent(toggle_pos.x,toggle_pos.y);io.AddMouseButtonEvent(0,true);}
        if(frame==3)io.AddMouseButtonEvent(0,false);
        ImGui::NewFrame();
        ImGui::SetNextWindowSize(ImVec2(860,640));
        ImGui::SetNextWindowPos(ImVec2(0,0));
        ImGui::Begin("Test",nullptr,ImGuiWindowFlags_NoDecoration);
        vi_theme::gradient(ImGui::GetWindowDrawList(),ImVec2(0,0),ImVec2(860,3));
        ImGui::BeginChild("sidebar",ImVec2(168,520),ImGuiChildFlags_Borders);
        const char* pages[]={"Jogador","Veículos","Armas","Mapa","Mundo","Atributos","Sessão","Registros","Scripts","Ajustes"};
        for(int i=0;i<10;++i)vi_theme::navigation(pages[i],i,i==0,false,1);
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("content",ImVec2(0,520),ImGuiChildFlags_Borders);
        vi_theme::toggle("Corrida rápida###fast_run",&value);
        auto a=ImGui::GetItemRectMin(); auto b=ImGui::GetItemRectMax();
        toggle_pos=ImVec2((a.x+b.x)*.5f,(a.y+b.y)*.5f);
        ImGui::BeginDisabled(); vi_theme::toggle("Indisponível",&disabled); ImGui::EndDisabled();
        vi_theme::toggle("Proteção",&enabled);
        ImGui::EndChild();
        ImGui::End();
        ImGui::Render();
        assert(ImGui::GetDrawData()->TotalVtxCount>0);
    }
    assert(value);
    assert(!disabled && enabled);
    ImGui::DestroyContext();
    std::puts("OK: 495 catalog entries, all 10 vector icons, gradient, switch click and ImGui draw data");
}
