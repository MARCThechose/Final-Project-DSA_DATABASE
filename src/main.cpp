#include "imgui.h"
#include "InventoryManager.h"

// Buffers for Input Text Fields
static char barcodeBuf[128] = "";
static char originBuf[128] = "";
static char contentBuf[128] = "";
static char searchBuf[128] = "";

extern InventoryManager manager; 

void RenderGUI() {
    
    ImGui::Begin("Container Inventory System");

    // --- LEFT PANEL: INPUTS ---
    ImGui::Text("New Container Registry");
    ImGui::InputText("Barcode", barcodeBuf, IM_ARRAYSIZE(barcodeBuf));
    ImGui::InputText("Origin", originBuf, IM_ARRAYSIZE(originBuf));
    ImGui::InputText("Contents", contentBuf, IM_ARRAYSIZE(contentBuf));

    if (ImGui::Button("Add Container")) {
        Container newC;
        newC.barcode = string(barcodeBuf);
        newC.origin = string(originBuf);
        newC.contents = string(contentBuf);
        
        // Call Logic Layer
        manager.addContainer(newC);
        
        // Clear inputs
        barcodeBuf[0] = '\0'; 
    }

    ImGui::SameLine();
    
    // --- STACK FUNCTIONALITY ---
    if (ImGui::Button("Undo Last Action")) {
        manager.undoLastAction();
    }

    ImGui::Separator();

    // --- SEARCH FUNCTIONALITY ---
    ImGui::Text("Search Database (Tree Search)");
    ImGui::InputText("Search Barcode", searchBuf, IM_ARRAYSIZE(searchBuf));
    
    if (ImGui::Button("Search")) {
        Container* res = manager.searchContainer(string(searchBuf));
        if (res) {
            ImGui::OpenPopup("FoundResult");
        }
    }

    // Popup for search result
    if (ImGui::BeginPopup("FoundResult")) {
        ImGui::Text("Item Found!");
        ImGui::Separator();
        // We find it again to display (or store the pointer in a static var)
        Container* res = manager.searchContainer(string(searchBuf)); 
        if(res) ImGui::Text("Origin: %s", res->origin.c_str());
        ImGui::EndPopup();
    }

    ImGui::Separator();

    // --- RIGHT PANEL: DISPLAY DATA ---
    ImGui::Text("Current Inventory (From Tree)");
    
    // We get the list from the tree to display in a table
    vector<Container> allItems = manager.getAllContainers();
    
    if (ImGui::BeginTable("table1", 3, ImGuiTableFlags_Borders)) {
        ImGui::TableSetupColumn("Barcode");
        ImGui::TableSetupColumn("Origin");
        ImGui::TableSetupColumn("Contents");
        ImGui::TableHeadersRow();

        for (const auto& item : allItems) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%s", item.barcode.c_str());
            ImGui::TableSetColumnIndex(1);
            ImGui::Text("%s", item.origin.c_str());
            ImGui::TableSetColumnIndex(2);
            ImGui::Text("%s", item.contents.c_str());
        }
        ImGui::EndTable();
    }

    ImGui::End();
}