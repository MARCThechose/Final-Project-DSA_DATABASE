#include "UserGUI.h"

using namespace ImGui;

void UserGUI::Render(UserManager& userManager, const char* currentLoggedInUser) 
{
    Text("User Management");

    static char newUserUsernameBuf[128] = ""; // Keep static for ImGui persistence
    static char newUserPasswordBuf[128] = ""; // Keep static for ImGui persistence
    static bool showUserError = false; // Keep static for ImGui persistence
    static std::string userErrorMessage = ""; // Keep static for ImGui persistence


    InputText("New Username", newUserUsernameBuf, IM_ARRAYSIZE(newUserUsernameBuf));
    InputText("New Password", newUserPasswordBuf, IM_ARRAYSIZE(newUserPasswordBuf), ImGuiInputTextFlags_Password);

    if (Button("Add User")) {
        if (strlen(newUserUsernameBuf) > 0 && strlen(newUserPasswordBuf) > 0) {
            if (userManager.addUser(std::string(newUserUsernameBuf), std::string(newUserPasswordBuf))) {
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
        TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "%s", userErrorMessage.c_str());
    }

    Separator();
    Text("Existing Users");

    std::vector<User> allUsers = userManager.getAllUsers();
    if (BeginTable("usersTable", 3, ImGuiTableFlags_Borders)) {
        TableSetupColumn("Username");
        TableSetupColumn("Password (Hidden)");
        TableSetupColumn("Action");
        TableHeadersRow();

        for (const auto& user : allUsers) {
            TableNextRow();
            TableSetColumnIndex(0);
            Text("%s", user.username.c_str());
            TableSetColumnIndex(1);
            Text("********");
            TableSetColumnIndex(2);
            PushID(user.username.c_str());
            if (Button("Delete")) {
                userToDelete = user.username;
                showDeleteUserConfirmPopup = true;
            }
            PopID();
        }
        EndTable();
    }

    if (showDeleteUserConfirmPopup) {
        OpenPopup("Confirm Delete User");
        showDeleteUserConfirmPopup = false;
    }

    if (BeginPopupModal("Confirm Delete User", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        Text("Are you sure you want to delete user: %s?", userToDelete.c_str());
        Separator();

        if (Button("Yes, Delete", ImVec2(120, 0))) {
            lastDeleteResult = userManager.deleteUser(userToDelete, currentLoggedInUser);
            if (lastDeleteResult == DeleteSuccess) {
                CloseCurrentPopup();
                OpenPopup("Delete User Success");
            } else {
                CloseCurrentPopup();
                OpenPopup("Delete User Error");
            }
        }
        SetItemDefaultFocus();
        SameLine();
        if (Button("Cancel", ImVec2(120, 0))) {
            CloseCurrentPopup();
        }
        EndPopup();
    }

    if (BeginPopupModal("Delete User Success", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "User '%s' deleted successfully!", userToDelete.c_str());
        Separator();
        if (Button("OK", ImVec2(120, 0))) {
            CloseCurrentPopup();
        }
        EndPopup();
    }

    if (BeginPopupModal("Delete User Error", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Error deleting user '%s':", userToDelete.c_str());
        TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "");
        switch (lastDeleteResult) {
            case DeleteCannotDeleteAdmin:
                TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Cannot delete the 'admin' user.");
                break;
            case DeleteCannotDeleteSelf:
                TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Cannot delete your own account while logged in.");
                break;
            case DeleteUserNotFound:
                TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "User not found (this should not happen in the GUI).");
                break;
            default:
                TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "An unknown error occurred.");
                break;
        }
        Separator();
        if (Button("OK", ImVec2(120, 0))) {
            CloseCurrentPopup();
        }
        EndPopup();
    }
}