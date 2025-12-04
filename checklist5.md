# Checklist 5: MySQL Integration and Advanced Features

## MySQL Database Implementation
- [ ] Install and configure MySQL connector for C++
- NOTE: you dont need to login, just use `mysql` in the terminal to run and implement it


- [ ] Create database schema with tables for users (username, password) and containers (barcode, origin, contents, arrival_month, arrival_year)
- [ ] Set up database connection class/utility functions
- [ ] Migrate user authentication to use database queries instead of file I/O
- [ ] Replace file-based container storage (data.cvm) with database CRUD operations
- [ ] Update addContainer() to insert into database
- [ ] Modify search and display to query database
- [ ] Implement container edit using database UPDATE queries
- [ ] Change deleteContainer() to delete from database
- [ ] Update user management to use database
- [ ] Add database error handling and connection management
- [ ] Implement data validation and sanitization for database inputs

## Additional Missing Features
- [ ] Integrate authentication into GUI flow (login before main interface)
- [ ] Add user session management (current logged-in user)
- [ ] Implement proper data structures for arrival date (struct with month/year)
- [ ] Add input validation (e.g., unique barcode, required fields)
- [ ] Improve search to show full container details in GUI
- [ ] Add sorting/filtering options for inventory table
- [ ] Implement bulk operations (import/export containers)
- [ ] Add logging system for user actions
- [ ] Improve UI styling and theming
- [ ] Add keyboard shortcuts and navigation
- [ ] Implement data backup/restore functionality

## Integration and Testing
- [ ] Combine GUI and database changes into cohesive application
- [ ] Test all CRUD operations through GUI interface
- [ ] Verify user authentication works with database
- [ ] Ensure proper error messages display in GUI for database failures
- [ ] Test application on different screen resolutions
- [ ] Add logging for database operations and GUI events
- [ ] Performance testing for database queries and GUI responsiveness
- [ ] Cross-platform testing (Linux, Windows, macOS)