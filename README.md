# Smart Student Performance System - Mentor Dashboard

## Overview
This DA2 C++ mini project helps a mentor manage student performance records for `CAT1`, `CAT2`, and `FAT`. The project now uses a safe two-page structure for GitHub Pages:

- `index.html` is the hosted landing page used for presentation.
- `app.html` is the actual Emscripten-generated runnable C++ WebAssembly app.

This keeps the project polished for DA2 while still preserving the working browser version of the original C++ program.

## Project Structure
The important files for hosting are:

- `main.cpp`
- `README.md`
- `students.txt`
- `index.html`
- `app.html`
- `app_ui.js`
- `app.js`
- `app.wasm`

## Features
- Add a new student record
- Prevent duplicate `RegNo` entries
- Validate marks in the range `0` to `100`
- Search a student by registration number
- Update marks for an existing student
- Delete a student record with `Y/N` confirmation
- Display all student records in table format
- Show topper(s) based on total marks
- Show class statistics: highest, lowest, and average total
- Show grade distribution: `A`, `B`, `C`, and `Fail`
- Sort students by `RegNo`, `Name`, or `Total`
- Filter students by grade
- Show pass/fail summary with pass percentage
- Show students above a chosen average threshold
- Export a summary report to `summary_report.txt`
- Use file handling and OOP concepts in a viva-friendly structure

## OOP Concepts Used
- `Student` class for student data and result calculation
- `StudentManager` class for menu operations, reports, and file management
- Encapsulation using private data members
- Public member functions for controlled access
- Constructors for initialization

## STL Used
- `vector`
- `string`
- `sstream`
- `iomanip`
- `limits`
- `algorithm`

## File Handling
- Main data file: `students.txt`
- Record format: `regNo,name,cat1,cat2,fat`
- Records are loaded on startup
- Records are saved after add, update, and delete operations
- If `students.txt` does not exist, it is created automatically
- In browser mode, file access works inside the WebAssembly virtual file system during the current session

## Native C++ Build
Compile with `g++`:

```bash
g++ main.cpp -o app
```

Run on Windows:

```bash
app
```

Run on Linux/macOS:

```bash
./app
```

## WebAssembly Build
Build the runnable browser app with the default Emscripten output:

```bash
em++ main.cpp -o app.html
```

This command produces:

- `app.html`
- `app.js`
- `app.wasm`

The custom browser dashboard is loaded from:

- `app_ui.js`

## Local Usage
1. Open `index.html` first for the polished project landing page.
2. Click `Launch Mentor Dashboard` to open `app.html`.
3. Use `app.html` whenever you want to run the actual C++ WebAssembly program.

## GitHub Pages Hosting Steps
1. Build the WebAssembly app:

```bash
em++ main.cpp -o app.html
```

2. Make sure these files are present in the project folder:
   - `index.html`
   - `app.html`
   - `app_ui.js`
   - `app.js`
   - `app.wasm`
   - `main.cpp`
   - `README.md`
   - `students.txt`
3. Push the project to your GitHub repository.
4. Open the repository on GitHub.
5. Go to `Settings > Pages`.
6. Under `Build and deployment`, choose `Deploy from a branch`.
7. Select your main branch and the `/ (root)` folder.
8. Save the settings and wait for GitHub Pages to publish.
9. Open the GitHub Pages URL.
10. The hosted site will open `index.html` as the landing page, and the button on that page will open `app.html`.

## Notes
- `main.cpp` remains the core application logic.
- `index.html` is now a static presentation page only.
- `app.html` is the actual generated Emscripten app page.
- No custom `shell.html` is required anymore.
- This structure is simple, clean, and safer for GitHub Pages hosting.
