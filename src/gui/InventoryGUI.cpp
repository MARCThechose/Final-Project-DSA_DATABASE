#include "InventoryGUI.h"
#include <algorithm> // For std::transform
#include <cctype>    // For ::tolower

using namespace ImGui;

void InventoryGUI::RenderMe(InventoryManager* manager)
{
    Separator();
    Text("Current Inventory (From Tree)");

    if (Button("Add New Container")) {
        barcodeBuf[0] = '\0';
        originBuf[0] = '\0';
        contentBuf[0] = '\0';
        arrivalMonth = 1;
        arrivalYear = 2023;
        showAddError = false;
        openAddContainerPopup = true;
    }
    SameLine();
    if (Button("Undo Last Action")) {
        manager->undoLastAction();
    }
    SameLine();
    if (Button("Redo Last Action")) {
        manager->redoLastAction();
    }
    
    Separator();
    Text("Search Inventory");
    if (InputText("##Search", searchInputBuf, IM_ARRAYSIZE(searchInputBuf))) {
        if (strlen(searchInputBuf) > 0) {
            currentSearchedList = manager->bfsSearch(std::string(searchInputBuf));
        } else {
            currentSearchedList = manager->getAllContainers();
        }
    }

    std::vector<Container> itemsToDisplay = (strlen(searchInputBuf) > 0) ? currentSearchedList : manager->getAllContainers();

    if (BeginTable("table1", 5, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
        TableSetupColumn("Barcode");
        TableSetupColumn("Origin");
        TableSetupColumn("Contents");
        TableSetupColumn("Arrival Date");
        TableSetupColumn("Actions");
        TableHeadersRow();

        for (const auto& item : itemsToDisplay) {
            TableNextRow();
            
            TableSetColumnIndex(0); Text("%s", item.barcode.c_str());
            TableSetColumnIndex(1); Text("%s", item.origin.c_str());
            TableSetColumnIndex(2); Text("%s", item.contents.c_str());
            TableSetColumnIndex(3); Text("%02d/%d", item.arrivalMonth, item.arrivalYear);
            
            TableSetColumnIndex(4);
            
            PushID(item.barcode.c_str()); 
            
            if (Button("Delete")) {
                barcodeToDelete = item.barcode;
                openDeletePopup = true;
            }
            
            SameLine();
            
            if (Button("Edit")) {
                strncpy(editBarcodeBuf, item.barcode.c_str(), IM_ARRAYSIZE(editBarcodeBuf) - 1);
                editBarcodeBuf[IM_ARRAYSIZE(editBarcodeBuf) - 1] = '\0';
                strncpy(editOriginBuf, item.origin.c_str(), IM_ARRAYSIZE(editOriginBuf) - 1);
                editOriginBuf[IM_ARRAYSIZE(editOriginBuf) - 1] = '\0';
                strncpy(editContentBuf, item.contents.c_str(), IM_ARRAYSIZE(editContentBuf) - 1);
                editContentBuf[IM_ARRAYSIZE(editContentBuf) - 1] = '\0';
                editArrivalMonth = item.arrivalMonth;
                editArrivalYear = item.arrivalYear;
                showEditError = false;
                
                openEditContainerPopup = true;
            }
            
            PopID();
        }
        EndTable();
    }

    // Popups
    if (openDeletePopup) {
        OpenPopup("Confirm Delete");
        openDeletePopup = false;
    }

    if (BeginPopupModal("Confirm Delete", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        Text("Are you sure you want to delete container: %s?", barcodeToDelete.c_str());
        Separator();

        if (Button("Yes, Delete", ImVec2(120, 0))) {
            manager->deleteContainer(barcodeToDelete);
            CloseCurrentPopup();
        }

        SetItemDefaultFocus();
        SameLine();

        if (Button("Cancel", ImVec2(120, 0))) {
            CloseCurrentPopup();
        }
        EndPopup();
    }

    if (openAddContainerPopup) {
        OpenPopup("Add New Container");
        openAddContainerPopup = false;
    }

    if (BeginPopupModal("Add New Container", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        Text("Add New Container");
        Separator();

        InputText("Barcode", barcodeBuf, IM_ARRAYSIZE(barcodeBuf));
        InputText("Origin", originBuf, IM_ARRAYSIZE(originBuf));
        InputText("Contents", contentBuf, IM_ARRAYSIZE(contentBuf));
        InputInt("Arrival Month", &arrivalMonth);
        InputInt("Arrival Year", &arrivalYear);

        if (showAddError) {
            TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "%s", addErrorMessage.c_str());
        }

        if (Button("Add", ImVec2(120, 0))) {
            if (strlen(barcodeBuf) > 0 && strlen(originBuf) > 0 && strlen(contentBuf) > 0) {
                if (manager->searchContainer(std::string(barcodeBuf)).barcode == "") {
                    Container newContainer = {std::string(barcodeBuf), std::string(originBuf), std::string(contentBuf), arrivalMonth, arrivalYear};
                    manager->addContainer(newContainer);
                    barcodeBuf[0] = '\0';
                    originBuf[0] = '\0';
                    contentBuf[0] = '\0';
                    arrivalMonth = 1;
                    arrivalYear = 2023;
                    showAddError = false;
                    CloseCurrentPopup();
                } else {
                    showAddError = true;
                    addErrorMessage = "Error: Container with this barcode already exists.";
                }
            } else {
                showAddError = true;
                addErrorMessage = "Error: All fields must be filled.";
            }
        }
        SetItemDefaultFocus();
        SameLine();

        if (Button("Cancel", ImVec2(120, 0))) {
            showAddError = false;
            CloseCurrentPopup();
        }
        EndPopup();
    }

    if (openEditContainerPopup) {
        OpenPopup("Edit Container");
        openEditContainerPopup = false;
    }

    if (BeginPopupModal("Edit Container", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        Text("Edit Container: %s", editBarcodeBuf);
        Separator();

        InputText("Barcode (Read-only)", editBarcodeBuf, IM_ARRAYSIZE(editBarcodeBuf), ImGuiInputTextFlags_ReadOnly);
        InputText("Origin", editOriginBuf, IM_ARRAYSIZE(editOriginBuf));
        InputText("Contents", editContentBuf, IM_ARRAYSIZE(editContentBuf));
        InputInt("Arrival Month", &editArrivalMonth);
        InputInt("Arrival Year", &editArrivalYear);

        if (showEditError) {
            TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "%s", editErrorMessage.c_str());
        }

        if (Button("Save", ImVec2(120, 0))) {
            if (strlen(editOriginBuf) > 0 && strlen(editContentBuf) > 0) {
                manager->updateContainer(std::string(editBarcodeBuf), std::string(editOriginBuf), std::string(editContentBuf), editArrivalMonth, editArrivalYear);
                showEditError = false;
                CloseCurrentPopup();
            } else {
                showEditError = true;
                editErrorMessage = "Error: Origin and Contents cannot be empty.";
            }
        }
        SetItemDefaultFocus();
        SameLine();

        if (Button("Cancel", ImVec2(120, 0))) {
            showEditError = false;
            CloseCurrentPopup();
        }
        EndPopup();
    }
}