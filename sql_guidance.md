# SQL Schema Guidance

This project uses **MySQL**.

## Identifying the Database for This Project

Based on the `src/Application.cpp` file, the database connection details are explicitly defined. You can find lines similar to these within the `Application::Run()` method:

```cpp
    const std::string db_host = "tcp://127.0.0.1:3306";
    const std::string db_user = "machina_joel";
    const std::string db_password = ""; 
    const std::string db_name = "container_inventory"; // Or "inventory_db"
```

The `db_name` variable (`"container_inventory"` or `"inventory_db"`) indicates the specific database being used by the application. Always refer to `src/Application.cpp` for the most accurate database name in use.

## How to Check Your MySQL Schema

You can check your MySQL schema using various SQL commands. Here are some common methods:

### 1. List Databases

To see all available databases, connect to your MySQL server and run:

```sql
SHOW DATABASES;
```

### 2. Select a Database

Before checking tables or schema, you need to select the database you are interested in. Replace `your_database_name` with the actual database name (e.g., `container_inventory` or `inventory_db` as seen in `src/Application.cpp`).

```sql
USE your_database_name;
```

### 3. List Tables in the Current Database

To see all tables within the currently selected database:

```sql
SHOW TABLES;
```

### 4. Describe Table Schema

To view the schema (columns, data types, constraints) of a specific table, replace `your_table_name` with the actual table name.

```sql
DESCRIBE your_table_name;
```
or
```sql
SHOW CREATE TABLE your_table_name;
```

The `SHOW CREATE TABLE` command provides the full `CREATE TABLE` statement, which includes more details like indexes and foreign key constraints.

## How to Store Schema Information in a Markdown File

You can execute these commands from the MySQL command-line client and redirect their output to a file, then convert that file to Markdown or manually format it.

### Method 1: Using MySQL Client with Output Redirection (Basic)

1.  **Open your terminal or command prompt.**
2.  **Connect to MySQL:**
    ```bash
    mysql -u your_username -p
    ```
    (You will be prompted for your password.)
3.  **Execute commands and copy output:**
    Run the desired `SHOW` or `DESCRIBE` commands. Copy the output directly from the terminal.
4.  **Paste into a Markdown file:**
    Open a new file (e.g., `schema_output.md`) in a text editor and paste the copied output. Format it using Markdown code blocks (three backticks ``` before and after the output) for readability.

### Method 2: Scripting for Automated Output (More Advanced)

You can write a shell script to automate the process of getting schema information into a file.

1.  **Create a script file** (e.g., `get_schema.sh`):
    ```bash
    #!/bin/bash

    DB_USER="your_username"
    DB_PASSWORD="your_password" # Be careful with storing passwords directly in scripts
    DB_NAME="your_database_name"

    echo "# MySQL Schema for $DB_NAME" > schema_output.md
    echo "" >> schema_output.md

    echo "## Tables" >> schema_output.md
    echo "```" >> schema_output.md
    mysql -u$DB_USER -p$DB_PASSWORD -e "USE $DB_NAME; SHOW TABLES;" >> schema_output.md
    echo "```" >> schema_output.md
    echo "" >> schema_output.md

    # Loop through tables to get their schema
    TABLES=$(mysql -u$DB_USER -p$DB_PASSWORD -N -e "USE $DB_NAME; SHOW TABLES;")

    for TABLE in $TABLES; do
        echo "## Schema for table: $TABLE" >> schema_output.md
        echo "```sql"
        mysql -u$DB_USER -p$DB_PASSWORD -e "USE $DB_NAME; SHOW CREATE TABLE $TABLE;" >> schema_output.md
        echo "```"
        echo ""
    done

    echo "Schema saved to schema_output.md"
    ```

2.  **Make the script executable:**
    ```bash
    chmod +x get_schema.sh
    ```

3.  **Run the script:**
    ```bash
    ./get_schema.sh
    ```

This will create a `schema_output.md` file in your current directory containing the schema information for all tables in the specified database. Remember to replace `your_username`, `your_password`, and `your_database_name` with your actual credentials and database.
