#include "imgui.h"
#include "InventoryManager.h"
#include "UserManager.h" // New include
#include <GLFW/glfw3.h> // Required for glfwSetWindowShouldClose
#include <iostream> // Added for debug output

// Global buffers for input fields
static char barcodeBuf[128] = "";
static char originBuf[128] = "";
static char contentBuf[128] = ""; // This is now unused for new container, but used for edit
static char searchBuf[128] = "";

// External declarations for manager and userManager
extern InventoryManager* manager;
extern UserManager userManager;
extern bool isAuthenticated; // From Application.cpp
extern char usernameBuf[128]; // From Application.cpp
extern char passwordBuf[128]; // From Application.cpp

// Enums and global state
enum Section { INVENTORY, USERS, SETTINGS };
Section currentSection = INVENTORY;
static bool showExitConfirmPopup = false;

void RenderGUI(ImGuiIO& io) {
    // State variables for popups and other UI elements
    static bool openAddContainerPopup = false;
    static bool showAddError = false;
    static string addErrorMessage = "";
    static int arrivalMonth = 1; // Default to January
    static int arrivalYear = 2023; // Default to current year or reasonable start

    static bool openEditContainerPopup = false;
    static char editBarcodeBuf[128] = "";
    static char editOriginBuf[128] = "";
    static char editContentBuf[128] = "";
    static int editArrivalMonth = 1;
    static int editArrivalYear = 2023;
    static bool showEditError = false;
    static string editErrorMessage = "";
    
    static string barcodeToDelete = "";
    static bool openDeletePopup = false;
    ImGui::SetNextWindowPos(ImVec2(0,0));
    ImGui::SetNextWindowSize(io.DisplaySize);
    ImGui::Begin("Container Inventory System", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_MenuBar);

    // Login Window (as a modal popup)
    if (!isAuthenticated) {
        ImGui::SetNextWindowSize(ImVec2(400, 200)); // Hotfix 1: Login Popup Sizing
        ImGui::OpenPopup("Login"); // Open the login popup when not authenticated
        if (ImGui::BeginPopupModal("Login", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize)) {

            ImGui::Text("Login to Container Inventory System");
            ImGui::InputText("Username", usernameBuf, IM_ARRAYSIZE(usernameBuf));
            ImGui::InputText("Password", passwordBuf, IM_ARRAYSIZE(passwordBuf), ImGuiInputTextFlags_Password);

            static bool showError = false; // Moved inside the popup scope
            static bool showCreateUserPrompt = false; // Hotfix 2: User Creation

            if (ImGui::Button("Login")) {
                if (userManager.authenticateUser(usernameBuf, passwordBuf)) {
                    isAuthenticated = true;
                    showError = false;
                    ImGui::CloseCurrentPopup(); // Close login popup on success
                } else {
                    showError = true;
                }
            }

            ImGui::SameLine();
            if (ImGui::Button("Create Account")) { // Hotfix 2: User Creation
                showCreateUserPrompt = true;
            }

            if (showError) {
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Invalid username or password.");
            }

            if (showCreateUserPrompt) {
                ImGui::OpenPopup("CreateNewUser");
                showCreateUserPrompt = false; // Open once
            }

            // Create New User Popup (modal)
            if (ImGui::BeginPopupModal("CreateNewUser", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
                static char newUsername[128] = "";
                static char newPassword[128] = "";
                static bool createError = false;
                static string createErrorMessage = "";

                ImGui::Text("Create New User Account");
                ImGui::InputText("New Username", newUsername, IM_ARRAYSIZE(newUsername));
                ImGui::InputText("New Password", newPassword, IM_ARRAYSIZE(newPassword), ImGuiInputTextFlags_Password);

                if (ImGui::Button("Create")) {
                    if (strlen(newUsername) > 0 && strlen(newPassword) > 0) {
                        if (userManager.addUser(string(newUsername), string(newPassword))) {
                            newUsername[0] = '\0';
                            newPassword[0] = '\0';
                            createError = false;
                            ImGui::CloseCurrentPopup(); // Close creation popup on success
                        } else {
                            createError = true;
                            createErrorMessage = "Username already exists.";
                        }
                    } else {
                        createError = true;
                        createErrorMessage = "Username and password cannot be empty.";
                    }
                }
                ImGui::SameLine();
                if (ImGui::Button("Cancel")) {
                    createError = false;
                    ImGui::CloseCurrentPopup();
                }

                if (createError) {
                    ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "%s", createErrorMessage.c_str());
                }

                ImGui::EndPopup();
            }

            ImGui::EndPopup();
        }
    } else { // Authenticated, display main application GUI
        // Menu Bar
        if (ImGui::BeginMenuBar()) {
            // File Menu
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Logout")) { // New Logout item (Hotfix 3)
                    isAuthenticated = false; // Reset authentication status
                    // Clear username and password buffers
                    usernameBuf[0] = '\0';
                    passwordBuf[0] = '\0';
                }
                if (ImGui::MenuItem("Exit")) {
                    showExitConfirmPopup = true;
                    ImGui::OpenPopup("ConfirmExit");
                }
                ImGui::EndMenu();
            }
            // Sections Menu
            if (ImGui::BeginMenu("Sections")) {
                if (ImGui::MenuItem("Inventory")) {
                    currentSection = INVENTORY;
                }
                if (ImGui::MenuItem("Users")) {
                    currentSection = USERS;
                }
                if (ImGui::MenuItem("Settings")) {
                    currentSection = SETTINGS;
                }
                ImGui::EndMenu();
            }
            // Help Menu
            if (ImGui::BeginMenu("Help")) {
                if (ImGui::MenuItem("About")) {
                    ImGui::OpenPopup("AboutApp");
                }
                ImGui::EndMenu();
            }
            ImGui::EndMenuBar();
        }

        // About App Popup
        if (ImGui::BeginPopupModal("AboutApp", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::Text("Container Inventory System");
            ImGui::Text("Version: 1.0");
            ImGui::Text("");
            ImGui::Separator();
            if (ImGui::Button("OK", ImVec2(120, 0))) {
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // Confirm Exit Popup
        if (ImGui::BeginPopupModal("ConfirmExit", &showExitConfirmPopup, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::Text("Are you sure you want to exit the application?");
            ImGui::Separator();

            if (ImGui::Button("Yes", ImVec2(120, 0))) {
                showExitConfirmPopup = false;
                glfwSetWindowShouldClose(glfwGetCurrentContext(), GLFW_TRUE);
                ImGui::CloseCurrentPopup();
            }
            ImGui::SetItemDefaultFocus();
            ImGui::SameLine();
            if (ImGui::Button("No", ImVec2(120, 0))) {
                showExitConfirmPopup = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // Render Sections
        if (currentSection == INVENTORY) {
            ImGui::Separator();
            ImGui::Text("Current Inventory (From Tree)");

            // Add Container Button
            if (ImGui::Button("Add New Container")) {
                barcodeBuf[0] = '\0'; // Clear buffers for new input
                originBuf[0] = '\0';
                contentBuf[0] = '\0';
                arrivalMonth = 1;
                arrivalYear = 2023;
                showAddError = false; // Clear any previous error
                openAddContainerPopup = true;
            }
            ImGui::SameLine(); // Keep buttons on the same line if desired

            // Undo Button
            if (ImGui::Button("Undo Last Action")) {
                manager->undoLastAction();
            }

            // Get data
            vector<Container> allItems = manager->getAllContainers();

            // 1. RENDER THE TABLE
            if (ImGui::BeginTable("table1", 5, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
                ImGui::TableSetupColumn("Barcode");
                ImGui::TableSetupColumn("Origin");
                ImGui::TableSetupColumn("Contents");
                ImGui::TableSetupColumn("Arrival Date");
                ImGui::TableSetupColumn("Actions"); // Combined Edit/Delete column
                ImGui::TableHeadersRow();

                for (const auto& item : allItems) {
                    ImGui::TableNextRow();
                    
                    // Columns 0-3: Data
                    ImGui::TableSetColumnIndex(0); ImGui::Text("%s", item.barcode.c_str());
                    ImGui::TableSetColumnIndex(1); ImGui::Text("%s", item.origin.c_str());
                    ImGui::TableSetColumnIndex(2); ImGui::Text("%s", item.contents.c_str());
                    ImGui::TableSetColumnIndex(3); ImGui::Text("%02d/%d", item.arrivalMonth, item.arrivalYear);
                    
                    // Column 4: Actions
                    ImGui::TableSetColumnIndex(4);
                    
                    // Use PushID so buttons don't conflict
                    ImGui::PushID(item.barcode.c_str()); 
                    
                    if (ImGui::Button("Delete")) {
                        barcodeToDelete = item.barcode;
                        openDeletePopup = true; // Set flag to open popup later
                    }
                    
                    ImGui::SameLine(); // Put Edit button next to Delete
                    
                    if (ImGui::Button("Edit")) {
                        // Pre-fill edit buffers with current item data
                        strncpy(editBarcodeBuf, item.barcode.c_str(), IM_ARRAYSIZE(editBarcodeBuf) - 1);
                        editBarcodeBuf[IM_ARRAYSIZE(editBarcodeBuf) - 1] = '\0'; // Ensure null-termination
                        strncpy(editOriginBuf, item.origin.c_str(), IM_ARRAYSIZE(editOriginBuf) - 1);
                        editOriginBuf[IM_ARRAYSIZE(editOriginBuf) - 1] = '\0';
                        strncpy(editContentBuf, item.contents.c_str(), IM_ARRAYSIZE(editContentBuf) - 1);
                        editContentBuf[IM_ARRAYSIZE(editContentBuf) - 1] = '\0';
                        editArrivalMonth = item.arrivalMonth;
                        editArrivalYear = item.arrivalYear;
                        showEditError = false; // Clear any previous error
                        
                        openEditContainerPopup = true; // Set flag to open popup
                        ImGui::OpenPopup("Edit Container"); // Open the popup immediately
                    }
                    
                    ImGui::PopID(); // Always pop ID
                }
                ImGui::EndTable();
            }

            // 2. HANDLE DELETE POPUP (OUTSIDE THE TABLE)
            if (openDeletePopup) {
                ImGui::OpenPopup("Confirm Delete");
                openDeletePopup = false; // Reset flag so we don't spam OpenPopup
            }

            // Define the Modal logic here, completely independent of the Table
            if (ImGui::BeginPopupModal("Confirm Delete", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
                ImGui::Text("Are you sure you want to delete container: %s?", barcodeToDelete.c_str());
                ImGui::Separator();

                // YES BUTTON
                if (ImGui::Button("Yes, Delete", ImVec2(120, 0))) {
                    manager->deleteContainer(barcodeToDelete);
                    ImGui::CloseCurrentPopup();
                }

                ImGui::SetItemDefaultFocus();
                ImGui::SameLine();

                // NO BUTTON
                if (ImGui::Button("Cancel", ImVec2(120, 0))) {
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }

            // HANDLE ADD POPUP
            if (openAddContainerPopup) {
                ImGui::OpenPopup("Add New Container");
                openAddContainerPopup = false; // Reset flag so we don't spam OpenPopup
            }

            if (ImGui::BeginPopupModal("Add New Container", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
                ImGui::Text("Add New Container");
                ImGui::Separator();

                ImGui::InputText("Barcode", barcodeBuf, IM_ARRAYSIZE(barcodeBuf));
                ImGui::InputText("Origin", originBuf, IM_ARRAYSIZE(originBuf));
                ImGui::InputText("Contents", contentBuf, IM_ARRAYSIZE(contentBuf));
                ImGui::InputInt("Arrival Month", &arrivalMonth);
                ImGui::InputInt("Arrival Year", &arrivalYear);

                if (showAddError) {
                    ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "%s", addErrorMessage.c_str());
                }

                // ADD BUTTON
                if (ImGui::Button("Add", ImVec2(120, 0))) {
                    if (strlen(barcodeBuf) > 0 && strlen(originBuf) > 0 && strlen(contentBuf) > 0) {
                        if (manager->searchContainer(barcodeBuf) == nullptr) { // Check for duplicate barcode
                            Container newContainer = {string(barcodeBuf), string(originBuf), string(contentBuf), arrivalMonth, arrivalYear};
                            manager->addContainer(newContainer);
                            barcodeBuf[0] = '\0';
                            originBuf[0] = '\0';
                            contentBuf[0] = '\0';
                            arrivalMonth = 1;
                            arrivalYear = 2023;
                            showAddError = false;
                            ImGui::CloseCurrentPopup();
                        } else {
                            showAddError = true;
                            addErrorMessage = "Error: Container with this barcode already exists.";
                        }
                    } else {
                        showAddError = true;
                        addErrorMessage = "Error: All fields must be filled.";
                    }
                }
                ImGui::SetItemDefaultFocus();
                ImGui::SameLine();

                // CANCEL BUTTON
                if (ImGui::Button("Cancel", ImVec2(120, 0))) {
                    showAddError = false; // Clear error on cancel
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }

            // HANDLE EDIT POPUP
            if (openEditContainerPopup) {
                ImGui::OpenPopup("Edit Container");
                openEditContainerPopup = false; // Reset flag
            }

            if (ImGui::BeginPopupModal("Edit Container", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
                ImGui::Text("Edit Container: %s", editBarcodeBuf);
                ImGui::Separator();

                ImGui::InputText("Barcode (Read-only)", editBarcodeBuf, IM_ARRAYSIZE(editBarcodeBuf), ImGuiInputTextFlags_ReadOnly);
                ImGui::InputText("Origin", editOriginBuf, IM_ARRAYSIZE(editOriginBuf));
                ImGui::InputText("Contents", editContentBuf, IM_ARRAYSIZE(editContentBuf));
                ImGui::InputInt("Arrival Month", &editArrivalMonth);
                ImGui::InputInt("Arrival Year", &editArrivalYear);

                if (showEditError) {
                    ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "%s", editErrorMessage.c_str());
                }

                // SAVE BUTTON
                if (ImGui::Button("Save", ImVec2(120, 0))) {
                    if (strlen(editOriginBuf) > 0 && strlen(editContentBuf) > 0) {
                        manager->updateContainer(string(editBarcodeBuf), string(editOriginBuf), string(editContentBuf), editArrivalMonth, editArrivalYear);
                        showEditError = false;
                        ImGui::CloseCurrentPopup();
                    } else {
                        showEditError = true;
                        editErrorMessage = "Error: Origin and Contents cannot be empty.";
                    }
                }
                ImGui::SetItemDefaultFocus();
                ImGui::SameLine();

                // CANCEL BUTTON
                if (ImGui::Button("Cancel", ImVec2(120, 0))) {
                    showEditError = false; // Clear error on cancel
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }
        } else if (currentSection == USERS) {
            ImGui::Text("User Management");

            static char newUserUsernameBuf[128] = "";
            static char newUserPasswordBuf[128] = "";
            static bool showUserError = false;
            static string userErrorMessage = "";

            ImGui::InputText("New Username", newUserUsernameBuf, IM_ARRAYSIZE(newUserUsernameBuf));
            ImGui::InputText("New Password", newUserPasswordBuf, IM_ARRAYSIZE(newUserPasswordBuf), ImGuiInputTextFlags_Password);

            if (ImGui::Button("Add User")) {
                if (strlen(newUserUsernameBuf) > 0 && strlen(newUserPasswordBuf) > 0) {
                    if (userManager.addUser(string(newUserUsernameBuf), string(newUserPasswordBuf))) {
                        newUserUsernameBuf[0] = '\0';
                        newUserPasswordBuf[0] = '\0';
                        showUserError = false;
                    } else {
                        showUserError = true;
                        userErrorMessage = "User already exists.";
                    }
                } else {
                    showUserError = true;
                    userErrorMessage = "Username and password cannot be empty.";
                }
            }

            if (showUserError) {
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "%s", userErrorMessage.c_str());
            }

            ImGui::Separator();
            ImGui::Text("Existing Users");

            vector<User> allUsers = userManager.getAllUsers();
            if (ImGui::BeginTable("usersTable", 3, ImGuiTableFlags_Borders)) {
                ImGui::TableSetupColumn("Username");
                ImGui::TableSetupColumn("Password (Hidden)");
                ImGui::TableSetupColumn("Action");
                ImGui::TableHeadersRow();

                static string userToDeleteConfirmed = "";
                static bool showDeleteUserConfirmPopup = false; // Reintroduce the boolean

                for (const auto& user : allUsers) {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::Text("%s", user.username.c_str());
                    ImGui::TableSetColumnIndex(1);
                    ImGui::Text("********");
                    ImGui::TableSetColumnIndex(2);
                    if (ImGui::Button(("Delete##" + user.username).c_str())) {
                        userToDeleteConfirmed = user.username;
                        showDeleteUserConfirmPopup = true; // Set to true when opening
                        ImGui::OpenPopup("ConfirmDeleteUser");
                    }
                }
                ImGui::EndTable();

                if (ImGui::BeginPopupModal("ConfirmDeleteUser", &showDeleteUserConfirmPopup, ImGuiWindowFlags_AlwaysAutoResize)) { // Use the boolean pointer
                    ImGui::Text("Are you sure you want to delete user %s?", userToDeleteConfirmed.c_str());
                    ImGui::Separator();

                    if (ImGui::Button("Yes", ImVec2(120, 0))) {
                        userManager.deleteUser(userToDeleteConfirmed);
                        showDeleteUserConfirmPopup = false; // Set to false on close
                        ImGui::CloseCurrentPopup();
                    }
                    ImGui::SetItemDefaultFocus();
                    ImGui::SameLine();
                    if (ImGui::Button("No", ImVec2(120, 0))) {
                        showDeleteUserConfirmPopup = false; // Set to false on close
                        ImGui::CloseCurrentPopup();
                    }
                    ImGui::EndPopup();
                }
            }
        } else if (currentSection == SETTINGS) {
            ImGui::Text("Settings");
            ImGui::Text("Placeholder for settings configuration.");
        }
    }

    ImGui::End();
}