#include "app.hpp"
#include <imgui.h>

int main() {

    rgl8::App app{"Regul8 Desktop", 1280, 800};

    for (auto frame : app.Loop()) {
        ImGui::Begin("Regul8 Connection");
        ImGui::Text("Not connected!");
        ImGui::End();
    }

    return 0;
}
