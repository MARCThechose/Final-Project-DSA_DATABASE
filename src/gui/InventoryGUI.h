#pragma once
#include "imgui.h"
#include "InventoryManager.h"
#include <string>
#include <vector>

class InventoryGUI
{
    private:
        char barcodeBuf[128] = ""; // Adjusted size
        char originBuf[128] = ""; // Adjusted size
        char contentBuf[128] = ""; // Adjusted size
        int arrivalMonth = 1;
        int arrivalYear = 2023;

        char searchInputBuf[128] = ""; // Renamed and adjusted size

        std::vector <Container> currentSearchedList;

        char editBarcodeBuf[128] = ""; // Adjusted size
        char editOriginBuf[128] = ""; // Adjusted size
        char editContentBuf[128] = ""; // Adjusted size
        int editArrivalMonth = 1;
        int editArrivalYear = 2023;

        bool showAddError = false;
        std::string addErrorMessage = "";
        bool showEditError = false;
        std::string editErrorMessage = "";

        std::string barcodeToDelete = "";

        bool openAddContainerPopup = false; // Added
        bool openDeletePopup = false;      // Added
        bool openEditContainerPopup = false; // Added

    public:
        void RenderMe(InventoryManager* manager); 

};