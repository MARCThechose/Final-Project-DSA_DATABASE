#include "imgui.h"
#include "InventoryManager.h"
#include "UserManager.h"
#include <GLFW/glfw3.h>

static char barcodeBuf[128] = "";
static char originBuf[128] = "";
static char contentBuf[128] = "";
static char searchBuf[128] = "";

extern InventoryManager* manager;
extern UserManager userManager;
extern bool isAuthenticated;
extern char usernameBuf[128];
extern char passwordBuf[128];

enum Section { INVENTORY, USERS, SETTINGS };
Section currentSection = INVENTORY;
static bool showExitConfirmPopup = false;

static string userToDelete = "";
static bool showDeleteUserConfirmPopup = false;
static DeleteUserStatus lastDeleteResult = DeleteSuccess;

void RenderGUI(ImGuiIO& io) {
    static bool openAddContainerPopup = false;
    static bool showAddError = false;
    static string addErrorMessage = "";
    static int arrivalMonth = 1;
    static int arrivalYear = 2023;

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

    if (!isAuthenticated) {
        ImGui::SetNextWindowSize(ImVec2(400, 200));
        ImGui::OpenPopup("Login");
        if (ImGui::BeginPopupModal("Login", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize)) {

            ImGui::Text("Login to Container Inventory System");
            ImGui::InputText("Username", usernameBuf, IM_ARRAYSIZE(usernameBuf));
            ImGui::InputText("Password", passwordBuf, IM_ARRAYSIZE(passwordBuf), ImGuiInputTextFlags_Password);

            static bool showError = false;
            static bool showCreateUserPrompt = false;

            if (ImGui::Button("Login")) {
                if (userManager.authenticateUser(usernameBuf, passwordBuf)) {
                    isAuthenticated = true;
                    showError = false;
                    ImGui::CloseCurrentPopup();
                } else {
                    showError = true;
                }
            }

            ImGui::SameLine();
            if (ImGui::Button("Create Account")) {
                showCreateUserPrompt = true;
            }

            if (showError) {
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Invalid username or password.");
            }

            if (showCreateUserPrompt) {
                ImGui::OpenPopup("CreateNewUser");
                showCreateUserPrompt = false;
            }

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
                            ImGui::CloseCurrentPopup();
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
        } else {
            if (ImGui::BeginMenuBar()) {
                if (ImGui::BeginMenu("File")) {
                    if (ImGui::MenuItem("Logout")) {
                        isAuthenticated = false;
                        usernameBuf[0] = '\0';
                        passwordBuf[0] = '\0';
                    }
                    if (ImGui::MenuItem("Exit")) {
                        showExitConfirmPopup = true;
                        ImGui::OpenPopup("ConfirmExit");
                    }
                    ImGui::EndMenu();
                }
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
                if (ImGui::BeginMenu("Help")) {
                    if (ImGui::MenuItem("About")) {
                        ImGui::OpenPopup("AboutApp");
                    }
                    ImGui::EndMenu();
                }
                ImGui::EndMenuBar();
            }
    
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

        if (currentSection == INVENTORY) {
            ImGui::Separator();
            ImGui::Text("Current Inventory (From Tree)");

            if (ImGui::Button("Add New Container")) {
                barcodeBuf[0] = '\0';
                originBuf[0] = '\0';
                contentBuf[0] = '\0';
                arrivalMonth = 1;
                arrivalYear = 2023;
                showAddError = false;
                openAddContainerPopup = true;
            }
            ImGui::SameLine();
            if (ImGui::Button("Undo Last Action")) {
                manager->undoLastAction();
            }
            ImGui::SameLine();
            if (ImGui::Button("Redo Last Action")) {
                manager->redoLastAction();
            }
            ImGui::SameLine();

            static char searchInputBuf[128] = "";
            static vector<Container> currentSearchedList;

            ImGui::Separator();
            ImGui::Text("Search Inventory");
            if (ImGui::InputText("##Search", searchInputBuf, IM_ARRAYSIZE(searchInputBuf))) {
                if (strlen(searchInputBuf) > 0) {
                    currentSearchedList = manager->bfsSearch(string(searchInputBuf));
                } else {
                    currentSearchedList = manager->getAllContainers();
                }
            }

            vector<Container> itemsToDisplay = (strlen(searchInputBuf) > 0) ? currentSearchedList : manager->getAllContainers();

            if (ImGui::BeginTable("table1", 5, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
                ImGui::TableSetupColumn("Barcode");
                ImGui::TableSetupColumn("Origin");
                ImGui::TableSetupColumn("Contents");
                ImGui::TableSetupColumn("Arrival Date");
                ImGui::TableSetupColumn("Actions");
                ImGui::TableHeadersRow();

                for (const auto& item : itemsToDisplay) {
                    ImGui::TableNextRow();
                    
                    ImGui::TableSetColumnIndex(0); ImGui::Text("%s", item.barcode.c_str());
                    ImGui::TableSetColumnIndex(1); ImGui::Text("%s", item.origin.c_str());
                    ImGui::TableSetColumnIndex(2); ImGui::Text("%s", item.contents.c_str());
                    ImGui::TableSetColumnIndex(3); ImGui::Text("%02d/%d", item.arrivalMonth, item.arrivalYear);
                    
                    ImGui::TableSetColumnIndex(4);
                    
                    ImGui::PushID(item.barcode.c_str()); 
                    
                    if (ImGui::Button("Delete")) {
                        barcodeToDelete = item.barcode;
                        openDeletePopup = true;
                    }
                    
                    ImGui::SameLine();
                    
                    if (ImGui::Button("Edit")) {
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
                    
                    ImGui::PopID();
                }
                ImGui::EndTable();
            }

            if (openDeletePopup) {
                ImGui::OpenPopup("Confirm Delete");
                openDeletePopup = false;
            }

            if (ImGui::BeginPopupModal("Confirm Delete", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
                ImGui::Text("Are you sure you want to delete container: %s?", barcodeToDelete.c_str());
                ImGui::Separator();

                if (ImGui::Button("Yes, Delete", ImVec2(120, 0))) {
                    manager->deleteContainer(barcodeToDelete);
                    ImGui::CloseCurrentPopup();
                }

                ImGui::SetItemDefaultFocus();
                ImGui::SameLine();

                if (ImGui::Button("Cancel", ImVec2(120, 0))) {
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }

            if (openAddContainerPopup) {
                ImGui::OpenPopup("Add New Container");
                openAddContainerPopup = false;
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

                if (ImGui::Button("Add", ImVec2(120, 0))) {
                    if (strlen(barcodeBuf) > 0 && strlen(originBuf) > 0 && strlen(contentBuf) > 0) {
                        if (manager->searchContainer(barcodeBuf).barcode == "") {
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

                if (ImGui::Button("Cancel", ImVec2(120, 0))) {
                    showAddError = false;
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }

            if (openEditContainerPopup) {
                ImGui::OpenPopup("Edit Container");
                openEditContainerPopup = false;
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

                if (ImGui::Button("Cancel", ImVec2(120, 0))) {
                    showEditError = false;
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

                for (const auto& user : allUsers) {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::Text("%s", user.username.c_str());
                    ImGui::TableSetColumnIndex(1);
                    ImGui::Text("********");
                    ImGui::TableSetColumnIndex(2);
                    ImGui::PushID(user.username.c_str());
                    if (ImGui::Button("Delete")) {
                        userToDelete = user.username;
                        showDeleteUserConfirmPopup = true;
                    }
                    ImGui::PopID();
                }
                ImGui::EndTable();
            }

            if (showDeleteUserConfirmPopup) {
                ImGui::OpenPopup("Confirm Delete User");
                showDeleteUserConfirmPopup = false;
            }

            if (ImGui::BeginPopupModal("Confirm Delete User", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
                ImGui::Text("Are you sure you want to delete user: %s?", userToDelete.c_str());
                ImGui::Separator();

                if (ImGui::Button("Yes, Delete", ImVec2(120, 0))) {
                    lastDeleteResult = userManager.deleteUser(userToDelete, usernameBuf);
                    if (lastDeleteResult == DeleteSuccess) {
                        ImGui::CloseCurrentPopup();
                        ImGui::OpenPopup("Delete User Success");
                    } else {
                        ImGui::CloseCurrentPopup();
                        ImGui::OpenPopup("Delete User Error");
                    }
                }
                ImGui::SetItemDefaultFocus();
                ImGui::SameLine();
                if (ImGui::Button("Cancel", ImVec2(120, 0))) {
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }

            if (ImGui::BeginPopupModal("Delete User Success", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
                ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "User '%s' deleted successfully!", userToDelete.c_str());
                ImGui::Separator();
                if (ImGui::Button("OK", ImVec2(120, 0))) {
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }

            if (ImGui::BeginPopupModal("Delete User Error", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Error deleting user '%s':", userToDelete.c_str());
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "");
                switch (lastDeleteResult) {
                    case DeleteCannotDeleteAdmin:
                        ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Cannot delete the 'admin' user.");
                        break;
                    case DeleteCannotDeleteSelf:
                        ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Cannot delete your own account while logged in.");
                        break;
                    case DeleteUserNotFound:
                        ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "User not found (this should not happen in the GUI).");
                        break;
                    default:
                        ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "An unknown error occurred.");
                        break;
                }
                ImGui::Separator();
                if (ImGui::Button("OK", ImVec2(120, 0))) {
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }
        } else if (currentSection == SETTINGS) {
            ImGui::Text("Settings");
            ImGui::Text("Placeholder for settings configuration.");
        }


        
    }

    ImGui::End();
}