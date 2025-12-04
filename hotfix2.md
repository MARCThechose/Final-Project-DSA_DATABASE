# Hotfix2.md: Current Issues

## GUI Button Issues
- Delete and edit buttons for containers do not work properly (e.g., delete doesn't remove from data.cvm, edit doesn't save changes).
- Confirmation popups for delete operations may not be triggering or closing correctly.

## User Management Issues
- No logout or user switching functionality; once logged in, cannot switch users without restarting the app.
- All users interact with the same shared data.cvm file, leading to data conflicts or lack of isolation.

## Data Persistence Issues
- Users share the same data.cvm; suggest creating per-user .cvm files (e.g., username.cvm) for isolation.
- Ensure InventoryManager loads/saves to user-specific files based on current user.

## Suggested Fixes
- Implement logout: Add "Logout" menu item to reset authentication and reload data.
- Fix buttons: Verify event handlers in RenderGUI, ensure manager methods are called correctly.
- Per-user data: Modify InventoryManager to use dynamic file paths (e.g., currentUser + ".cvm").
- Test all CRUD operations and user flows.