
# Hotfix.md: Current Issues and Fixes

## GUI and Functionality Issues

1. Login Popup Sizing: Popup doesn't auto-resize properly; add ImGui::SetNextWindowSize(ImVec2(400, 200)); before BeginPopupModal for better fit.
2. User Creation on Login: No option to create user in login popup; consider adding "Create Account" button linking to user management.
3. No User Switching/Logout: Missing logout functionality; add "Logout" in File menu to reset authentication.
4. user.txt Not Updating: File may not save on user add/delete; verify saveUsersToFile() calls and file permissions.
5. Delete Confirmation Not Appearing: Popup code exists but may not trigger; ensure ImGui::OpenPopup("ConfirmDeleteUser") is called on button press.
6. Shared Inventory Data: New users see same data; implement per-user isolation if needed (database in checklist5).
7. Authentication Flow: Login window blocks main GUI; convert to modal popup as planned for better UX.

## Code Structure Issues

• Integrate login popup into RenderGUI for consistency.
• Add error handling for file I/O in UserManager.
• Test all popups and confirmations manually.

## Next Steps
Address these before checklist5 (MySQL). Run tests after fixes. If issues persist, check ImGui version and GLFW integration.

#peek at checklist5.md to know weather you are going in the right direction