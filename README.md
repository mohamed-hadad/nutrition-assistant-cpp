# Nutrition Assistant

A lightweight, offline C++20 console application that generates a personalized daily nutrition plan from your body metrics and fitness goal. It calculates **BMI**, **BMR**, **TDEE**, target daily calories, and macronutrient targets (protein, fat, and carbohydrates) using established equations (**Mifflin-St Jeor** and **Katch-McArdle**), paired with built-in physiological safety limits.

![Nutrition Plan](screenshots/NutritionPlanScreen.png)

## Overview

I built and use this tool to plan my own daily nutrition. Its outputs align closely with trusted online calculators while keeping every formula transparent, readable, and completely offline—no internet connection, external database, or cloud account required.

## Key Features

- **Account & Profile Management:** Create a local account, log in (up to 3 attempts), view your saved metrics, and update individual fields or your entire profile at any time.
- **Flexible Body Fat Input:** Enter an exact body fat percentage (most accurate), pick from 6 visual body fat categories, or skip it entirely to fall back on BMI-based estimation.
- **Dual BMR Formulas:** Automatically uses **Katch-McArdle** when an exact body fat percentage is provided, and **Mifflin-St Jeor** otherwise.
- **Built-in Safety Guardrails:**
  - Caps calorie deficits at **12%** for teens (`< 18`) and seniors (`≥ 65`).
  - Enforces minimum daily calorie floors (**1,500 kcal** for men, **1,200 kcal** for women, and never below **90% of BMR**).
  - Adjusts reference weight for high body fat profiles so protein and fat targets stay realistic.
  - Protects minimum daily fat, carbohydrate, and senior protein thresholds.
- **Clean Console UI:** Displays macro splits in grams, percentages, and calories alongside color-coded progress bars using UTF-8 box-drawing characters.
- **100% Local Data:** All profiles are stored in a plain-text file (`Users.txt`) next to the executable.

## Scope & Non-Goals

To keep the codebase focused and dependency-free, this application intentionally does **not** include:

- Meal planning, recipes, or a food database
- Workout logging or exercise tracking
- Cloud synchronization or multi-device support
- A graphical user interface (console-only)
- Medical or clinical nutrition advice (all outputs are research-based estimates)

## Screenshots

| Welcome Screen | Profile Info Screen |
| :---: | :---: |
| ![Welcome Screen](screenshots/WelcomeScreen.png) | ![Profile Info Screen](screenshots/ProfileInfoScreen.png) |

## Architecture & How It Works

The project is structured into three decoupled layers:

1. **Data (`clsFitnessProfile`, `clsUser`):** Encapsulates user credentials and body metrics, enforcing valid physiological ranges inside setters.
2. **Logic (`clsNutritionCalculator`):** A stateless calculation engine that accepts a `clsFitnessProfile` and returns a `stNutritionPlan` struct with zero console I/O.
3. **Presentation (`cls*Screen`, `clsProfileReader`, `clsConsoleUI`, `clsInputValidator`):** Handles terminal rendering, ANSI colors, menu navigation, and input validation.

### Data Persistence (`Users.txt`)

When you register your first account, the app generates a `Users.txt` file in the same directory as the executable (ignored by Git via `.gitignore`). Each user is stored on a single line with **12 fields** separated by `||`:

```text
username||password||firstName||lastName||age||weight||height||bodyfat||bodyfatLevel||gender||activityLevel||goal
```

* **New accounts** are appended directly to the file.
* **Profile updates** modify the in-memory map and rewrite the file cleanly.

## Project Structure

| File | Responsibility |
| --- | --- |
| `NutritionAssistantCPP.cpp` | Entry point; initializes UTF-8/ANSI console support and launches the welcome screen. |
| `clsConsoleUI.h` | ANSI color helpers, screen clearing, tab spacing, and console initialization. |
| `clsInputValidator.h` | Safe numeric and string input reading with range and type validation. |
| `clsFitnessProfile.h` | Stores body metrics, enums, activity multipliers, and validation rules. |
| `clsNutritionCalculator.h` | Core nutrition formulas, deficit/surplus rules, macro rebalancing, and safety limits. |
| `clsUser.h` | Manages user credentials, in-memory user map, and `Users.txt` serialization. |
| `clsProfileReader.h` | Shared interactive prompts and tables reused by registration and profile updates. |
| `clsWelcomeScreen.h` | Initial menu (Login, Create New Account, Exit). |
| `clsLoginScreen.h` | Handles authentication with a 3-attempt limit. |
| `clsRegisterScreen.h` | Guides new users through account and profile setup. |
| `clsMainMenuScreen.h` | Post-login dashboard routing to plan, profile, and update screens. |
| `clsNutritionPlanScreen.h` | Renders daily calories, metabolic estimates, macro progress bars, and accuracy notes. |
| `clsProfileInfoScreen.h` | Displays the user's saved profile in a formatted table. |
| `clsUpdateProfileInfoScreen.h` | Allows updating a single profile attribute or all attributes at once. |

## Getting Started

### Quick Run (No Visual Studio Required)

If you just want to try the app without building the source code:

1. Go to the **Releases** section on the right side of this repository and download the latest `.zip` file.
2. Extract the archive and run `NutritionAssistantCPP.exe` from **Windows Terminal**, **PowerShell**, or `cmd`.

> **Note:** Windows SmartScreen may show a warning on first launch because the executable is unsigned. Click **More info** → **Run anyway** to proceed.

### Requirements

* **OS:** Windows
* **IDE / Compiler:** Visual Studio 2022 (v17.13 or newer) with MSVC
* **Language Standard:** **C++20** (required for `<format>`)
* **Compiler Flag:** `/utf-8` (required for Unicode box-drawing characters and progress bars)

### Build & Run

1. Clone or download this repository.
2. Open `NutritionAssistantCPP.slnx` in Visual Studio.
3. Build and run the project (`Ctrl + F5`).

*(Both C++20 and `/utf-8` are already configured in the project settings. If a manual build fails, verify **Project Properties → C/C++ → Language → ISO C++20** and **Command Line → Additional Options → `/utf-8`**.)*

### Troubleshooting

* **The window closes immediately when double-clicking the `.exe`:** Launch the executable from a terminal (`Windows Terminal`, `PowerShell`, or `cmd`) so the console remains open after exit.
* **Garbled borders or symbols:** Use **Windows Terminal** or a console font that supports UTF-8 box-drawing glyphs.

## Verification & Testing

The calculation engine was cross-checked against published nutrition references and tested across a matrix of profiles:

* Male and female profiles across ages **15 to 80** (including teen and senior safety caps)
* Low, moderate, and high body fat percentages as well as visual categories and BMI-only fallbacks
* All three goals (**Cut**, **Maintain**, **Bulk**) across all five activity levels

## Known Limitations

* **Windows-only:** Uses Win32 console APIs (`SetConsoleOutputCP`, Virtual Terminal processing) for UTF-8 and ANSI color initialization.
* **Plain-text credentials:** Passwords in `Users.txt` are not hashed—do not reuse real-world passwords.
* **Visual body fat estimates:** Category midpoints are practical approximations, not clinical body-composition measurements.

## AI Assistance & Responsibility

As a computer science student rather than a licensed nutritionist, I used an AI assistant to help draft the initial nutrition equations and safety thresholds in `clsNutritionCalculator.h`, as well as selected validation and console helper utilities in `clsInputValidator.h` and `clsConsoleUI.h` (noted at the top of those files). Every formula and helper function was subsequently verified against published references, adjusted, and tested line by line. I take full responsibility for all code in this repository.

## Contributing

Suggestions, bug reports, and formula improvements are welcome. Feel free to open an issue or submit a pull request.

## License

Licensed under the [MIT License](https://www.google.com/search?q=LICENSE).

## Author

Mohamed Haddad — Computer Science Student