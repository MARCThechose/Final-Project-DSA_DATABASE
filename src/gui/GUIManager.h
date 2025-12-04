#pragma once
#include "imgui.h"
#include "InventoryManager.h"
#include "UserManager.h"
#include "InventoryGUI.h"
#include "UserGUI.h"
#include <GLFW/glfw3.h>
#include <string> // Added
#include <vector> // Added

enum Section { INVENTORY, USERS, SETTINGS };

class GUIManager 
{
private:
    InventoryManager* invManager;
    UserManager* userManager;

    InventoryGUI inventoryGUI;
    UserGUI userGUI;

    Section currentSection = INVENTORY;
    
    
    bool isAuthenticated = false;
    char usernameBuf[128] = "";
    char passwordBuf[128] = "";
    
    
    bool showExitConfirm = false;
    bool showError = false; // For login error
    bool showLoginModal = true; // New: to control visibility of the Login modal
    std::string userToDelete = ""; // For user deletion (moved from global static)
    DeleteUserStatus lastDeleteResult = DeleteSuccess; // For user deletion feedback (moved from global static)


    void RenderLogin();
    void RenderMenuBar();
    void RenderSettings();
    void RenderAboutPopup(); // Added for About menu item
    void RenderConfirmExitPopup(); // Added for Exit confirmation

public:

    GUIManager(InventoryManager* invMgr, UserManager* userMgr);
    void Render(ImGuiIO& io);
};