#pragma once
#include "imgui.h"
#include "UserManager.h"
#include <string>
#include <vector>

class UserGUI {
private:
    char newUserUsernameBuf[128] = "";
    char newUserPasswordBuf[128] = "";
    bool showUserError = false;
    std::string userErrorMessage = "";
    
    std::string userToDelete = "";
    bool showDeleteUserConfirmPopup = false;
    DeleteUserStatus lastDeleteResult = DeleteSuccess;

public:
    void Render(UserManager& userManager, const char* currentLoggedInUser);
};