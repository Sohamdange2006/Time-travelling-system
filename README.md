# **Time-Travelling File System**

## Features
*Create, read, and update files.*
*Append content to existing files.*
*Save a version of a file as a **snapshot** with a commit message.*
*View the history of snapshots for any file.*
*Rollback to any previous version of a file.*
*List recently modified files.*
*List the files with the most versions*

## How to Compile and Run

You will need a C++ compiler that supports the C++17 standard, such as `g++`.

### On Windows


*Open a command prompt (like `cmd` or PowerShell), navigate to the project directory, and run the following command:* `g++ -std=c++17 -Wall filesys.cpp -o program.exe`
*And to run the compiled program, simply type:* `program.exe`
Orelse Type .\program.bat

### On macOS and Linux


Open your terminal, navigate to the project directory, and run the following command to compile: 
    `g++ -std=c++17 -Wall filesys.cpp -o program`
To run the compiled program, use: 
    `./program`
Orelse Type 
    `.\program.sh`


## Commands And Usage

**NOTE : Give Line by Line Inputs, i.e. the commands should be on seperate lines, and given one by one.
---

**CREATE**
Creates a new, empty file. Every new file starts at Version 0, which is an automatic initial snapshot.

* **Syntax:** `CREATE <filename>`
* **Example Input:**
    ```
    CREATE the_file.txt
    ```
* **Success Output:**
    ```
    File : the_file.txt, created.
    ```
* **Error Handling:** If a file with the same name already exists, the command will fail with the following message:
    ```
    Error: File exists
    ```

---

**INSERT**
Appends new text to the end of the file's current content.

* **Syntax:** `INSERT <filename> "<content>"` (Note: Quotes are recommended so that even content with spaces will be handled corrcetly).
* **Example Input:**
    ```
    > INSERT the_file.txt "Once upon a time..."
    ```
* **Success Output:**
    ```
    Inserted into : the_file.txt.
    ```
* **Error Handling:** If the specified file does not exist, it will print:
    ```
    Error: File not found
    ```

---

**UPDATE**
Completely overwrites the file's current content with new text.

* **Syntax:** `UPDATE <filename> "<content>"`
* **Example Input:**
    ```
    UPDATE the_file.txt "It was a dark and stormy night."
    ```
* **Success Output:**
    ```
    Updated : the_file.txt.
    ```
* **Error Handling:** If the specified file does not exist, it will print:
    ```
    Error: File not found
    ```
---
**READ**
Displays the current content of the active version of a file.

* **Syntax:** `READ <filename>`
* **Example Input:**
    ```
    READ the_file.txt
    ```
* **Success Output:**
    ```
    It was a dark and stormy night.
    ```
* **Error Handling:** If the specified file does not exist, it will print:
    ```
    Error: File not found
    ```

---

**SNAPSHOT**
Saves the current state of the file as a permanent, numbered version with a descriptive message. You cannot modify a snapshot; any further `INSERT` or `UPDATE` will create a new child version.

* **Syntax:** `SNAPSHOT <filename> "<message>"`
* **Example Input:**
    ```
    SNAPSHOT the_file.txt "Added the first sentence"
    ```
* **Success Output:**
    ```
    Snapshot for : the_file.txt, saved.
    ```
* **Error Handling:**
    * If the file does not exist: `Error: File not found`
    * If the current version is already a snapshot: `Error: Version <id> is already a snapshot.`

---

**HISTORY**
Displays the chain of all snapshots for a given file, from the most recent back to the initial version.

* **Syntax:** `HISTORY <filename>`
* **Example Input:**
    ```
    HISTORY the_file.txt
    ```
* **Success Output:**
    ```
    History for the_file.txt:
    Version 1 | 2025-09-11 18:15:30 | Added the first sentence
    Version 0 | 2025-09-11 18:12:45 | Initial Message
    ```
* **Error Handling:**
    * If the file does not exist: `Error: File not found`
    * If the file has no snapshots (which is rare, as Version 0 is automatic): `No snapshots.`

---

**ROLLBACK**
Changes the file's active version. It can be used in two ways:
1.  **Rollback to Parent:** Without a version ID, it reverts to the immediate parent of the current version.
2.  **Rollback to Specific ID:** With a version ID, it jumps directly to that specific snapshot.

* **Syntax:** `ROLLBACK <filename> [versionID]`
* **Example Input (to parent):**
    ```
    ROLLBACK the_file.txt
    ```
* **Example Input (to specific version):**
    ```
    ROLLBACK the_file.txt 0
    ```
* **Success Output:**
    ```
    Rollback done. Active = 0
    ```
* **Error Handling:**
    * If the file does not exist: `Error: File not found`
    * If rolling back to parent when at the root (Version 0): `Error: Parent version to roll back to doesn't exist.`
    * If the specified `versionID` does not exist: `Error: Version ID <id> not found.`

---

* **RECENT_FILES**
    * **Syntax:** `RECENT_FILES [N]`
    * **Description:** Shows the `N` most recently modified files. `N` is optional and defaults to 5.
    * **Example Output:**
        ```
        Recent files:
        the_file.txt - 2025-09-11 18:15:30
        another_file.log - 2025-09-11 18:14:05
        ```
---
* **BIGGEST_TREES**
    * **Syntax:** `BIGGEST_TREES [N]`
    * **Description:** Shows the `N` files with the most snapshots (versions). `N` is optional and defaults to 5.
    * **Example Output:**
        ```
        Files with most versions :
        the_file.txt - 2 versions
        another_file.log - 1 versions
        ```
---
* **EXIT / STOP**
    * **Syntax:** `EXIT` or `STOP`
    * **Description:** Exits the application, showing a message.
---