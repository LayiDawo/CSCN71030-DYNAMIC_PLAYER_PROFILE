# Sports Profiles Generator

## Overview

This project reads player data from a CSV file, generates individual HTML profile pages for each player, and optionally opens them in a browser. It demonstrates integration between:

- **CSV Parser:** Reads and validates player records.
- **HTML Generator:** Creates well-formatted HTML pages for each player.
- **Browser Launcher:** Opens HTML pages in the default system browser.
- **Controller (**``**):** Coordinates the workflow and handles command-line arguments.

---

## Features

- Parses CSV files containing player information.
- Generates individual HTML files per player.
- Generates an `index.html` page linking all player profiles.
- Handles errors gracefully (missing or malformed CSV files, missing images).
- Supports integration testing for CSV parsing, HTML generation, and controller flow.

---

## Prerequisites

- **C++17** or later
- **GCC** or **Visual Studio 2022**
- Optional: Ensure `images/` folder contains player images if used in CSV.

---

## Project Structure

```
project-root/
│
├─ playerprofile/
│   ├─ csv_parser.h / csv_parser.cpp
│   ├─ html_generator.h / html_generator.cpp
│   ├─ browser_launcher.h / browser_launcher.cpp
│   └─ main.cpp
│
├─ tests/
│   └─ UnitTests.cpp
│
├─ images/               # Player images used in CSV
├─ output/               # Generated HTML files
├─ README.md
└─ controller_test.csv   # Sample CSV for testing
```

---

## Compiling and Running

### Using GCC (Linux / WSL / MinGW)

1. Open terminal in project root.
2. Compile the project:

```bash
g++ -std=c++17 playerprofile/*.cpp -o SportsProfiles
```

3. Run the program with a CSV file:

```bash
./SportsProfiles controller_test.csv
```

> Output HTML files will be generated in `output/`.

---

### Using Visual Studio 2022

1. Open the solution `.sln` in Visual Studio.
2. Make sure all `*.cpp` files are included in the solution.
3. Set the **C++ Language Standard** to C++17 (Project Properties → C/C++ → Language → C++ Language Standard).
4. Build the solution (`Ctrl + Shift + B`).
5. Run the program via **Debug → Start Without Debugging** or from the terminal:

```
Debug\SportsProfiles.exe controller_test.csv
```

---

## Running Tests

Unit tests are implemented using **Microsoft Unit Testing Framework**:

1. Open `UnitTests.cpp` in Visual Studio.
2. Build the test project.
3. Run all tests from **Test Explorer**.
   - Tests cover CSV parsing, HTML generation, browser launching, and controller logic.
4. Ensure `controller_test.csv` and `images/` are present for integration tests to pass.

---

## Sample CSV

Example `controller_test.csv`:

```csv
John Doe,25,Football,50000,images/john.jpg
Jane Smith,30,Basketball,60000,images/jane.jpg
Ronaldo Messi,28,Football,55000,images/messi.jpg
```

- **Format:** `Name,Age,Sport,Wages,ImagePath`
- Ensure images exist in the referenced folder.

---

## Expected HTML Output

- Each player gets a file named after their name with spaces replaced by underscores:
  - `John_Doe.html`
  - `Jane_Smith.html`
  - `Ronaldo_Messi.html`
- An `index.html` file links to all individual profiles.
- Each profile displays:
  - Name
  - Age
  - Sport
  - Wages
  - Player image (or a default placeholder if missing)

> Example snippet inside `John_Doe.html`:

```html
<h1>John Doe</h1>
<p>Age: 25</p>
<p>Sport: Football</p>
<p>Wages: $50000</p>
<img src="images/john.jpg" alt="John Doe">
```

---

## Notes

- Ensure that the `images/` folder exists with the images referenced in your CSV.
- Output directory is `output/`. Existing contents may be overwritten.
- HTML files are named using the player's name (spaces replaced by underscores), e.g., `John_Doe.html`.

