#include "GUIManager.h"

using namespace ImGui;
GUIManager::GUIManager(InventoryManager* invMgr, UserManager* userMgr) 
    : invManager(invMgr), userManager(userMgr) {}

void GUIManager::Render(ImGuiIO& io) 
{
    SetNextWindowPos(ImVec2(0,0));
    SetNextWindowSize(io.DisplaySize);
    Begin("Container Inventory System", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_MenuBar);

    if (!isAuthenticated) {
        if (showLoginModal) { // Only render login modal if showLoginModal is true
            ImGui::OpenPopup("Login"); // Ensure Login modal is always marked to open
            RenderLogin();
        }
    }
    else {
        RenderMenuBar();

        if (currentSection == INVENTORY) inventoryGUI.RenderMe(invManager);
        else if (currentSection == USERS) userGUI.Render(*userManager, usernameBuf);
        else if (currentSection == SETTINGS) RenderSettings();

    }
    End();
}

void GUIManager::RenderLogin() 
{
    SetNextWindowSize(ImVec2(400, 200));
    // Pass nullptr to BeginPopupModal so it only closes programmatically
    if (BeginPopupModal("Login", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize)) 
    {
        Text("Login to Container Inventory System");
        InputText("Username", usernameBuf, IM_ARRAYSIZE(usernameBuf));
        InputText("Password", passwordBuf, IM_ARRAYSIZE(passwordBuf), ImGuiInputTextFlags_Password);

        if (Button("Login")) {
            if (userManager->authenticateUser(usernameBuf, passwordBuf)) {
                isAuthenticated = true;
                showError = false; // Clear any previous error
                CloseCurrentPopup(); // Close the Login modal on success
                showLoginModal = false; // Also hide it
            } else {
                showError = true;
            }
        }

        if (showError) {
            TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Invalid username or password.");
        }

        EndPopup();
    }
}

void GUIManager::RenderMenuBar() 
{
    if (BeginMenuBar()) 
    {
        if (BeginMenu("File")) 
        {
            if (MenuItem("Logout")) { isAuthenticated = false; usernameBuf[0] = '\0'; passwordBuf[0] = '\0'; }
            if (MenuItem("Exit")) { showExitConfirm = true; ImGui::OpenPopup("ConfirmExit"); } // Open popup here
            EndMenu();
        }
        if (BeginMenu("Sections")) {
            if (MenuItem("Inventory")) currentSection = INVENTORY;
            if (MenuItem("Users")) currentSection = USERS;
            if (MenuItem("Settings")) currentSection = SETTINGS;
            EndMenu();
        }
        if (BeginMenu("Help")) { // Add Help menu
            if (MenuItem("About")) { ImGui::OpenPopup("AboutApp"); }
            EndMenu();
        }
        EndMenuBar();
    }

    // Render popups that are triggered by menu bar
    RenderAboutPopup();
    RenderConfirmExitPopup();
}

void GUIManager::RenderSettings() 
{
    Text("Set");
}

void GUIManager::RenderAboutPopup() 
{
    if (ImGui::BeginPopupModal("AboutApp", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Container Inventory System");
        ImGui::Text("Version: 1.0");
        ImGui::Spacing();
        ImGui::Separator();
        if (ImGui::Button("OK", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}

void GUIManager::RenderConfirmExitPopup() 
{
    if (ImGui::BeginPopupModal("ConfirmExit", &showExitConfirm, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Are you sure you want to exit the application?");
        ImGui::Separator();

        if (ImGui::Button("Yes", ImVec2(120, 0))) {
            showExitConfirm = false;
            glfwSetWindowShouldClose(glfwGetCurrentContext(), GLFW_TRUE);
            ImGui::CloseCurrentPopup();
        }
        ImGui::SetItemDefaultFocus();
        ImGui::SameLine();
        if (ImGui::Button("No", ImVec2(120, 0))) {
            showExitConfirm = false;
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}