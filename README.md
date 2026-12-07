# ClearLedger | CSCI 271 Expense Tracker

ClearLedger records income and expenses in a C++ console menu. It shows your balance, groups expenses by category, and previews how a purchase would affect your balance.

## Run the C++ program

Open Terminal and run these commands. If you already have the repo, skip the first command and open your existing copy.

```sh
git clone https://github.com/artilesgabby/CSCI-271-expense-tracker.git
cd CSCI-271-expense-tracker
g++ -std=c++11 -Wall -Wextra -pedantic src/*.cpp -o pennypilot
./pennypilot --demo
```

The demo starts with six transactions from `examples.txt`. Run it from the repo folder so the program can find that file. Enter one menu choice at a time.

| Enter | What you should see |
| --- | --- |
| `2` | Six transactions and a starting balance of $1,857.85 |
| `7`, then `Food` | Groceries and Lunch with a total of $101.15 |
| `8`, then `50` | A projected balance of $1,807.85 |
| `0` | The program exits and discards demo changes |

To start a ledger you can reopen later, run `./pennypilot`. Add a transaction with `1` and select `0` to save and exit. Run `./pennypilot` again to see your entries. The ledger is stored in `pennypilot_data.txt`. On Windows with MinGW, compile with `g++ -std=c++11 src/main.cpp src/input.cpp src/records.cpp src/reports.cpp -o pennypilot.exe` and launch it with `.\pennypilot.exe --demo` in PowerShell.

## Four-person presentation split

Each presenter has one C++ source file in `src/`. All four use [PennyPilot.h](src/PennyPilot.h), which declares the shared arrays and the functions called across files.

[Open the Google Slides deck](https://docs.google.com/presentation/d/1Wjj7JWY2FBxtJPCUah-XF_uLKj9-UNABiy1ZK6I4DTw/edit) or [download the PowerPoint copy](ClearLedger-Presentation.pptx). Use the speaker notes to rehearse your section.

Omar operates the terminal for the entire live demo. Each presenter explains the code for their section while Omar enters the commands. Aim for about 10 minutes within the 5–15 minute presentation window. Each presenter should be able to point to their functions, trace one example, and answer the practice question.

| Speaker | Functions and code to learn | Live demo and practice question |
| --- | --- | --- |
| 1. Laury — [main.cpp](src/main.cpp) | `main`, `showMenu`, `loadFromFile`, `saveToFile`. Trace startup, the menu loop, and exit. Explain the four-line file format and how `--demo` selects the sample file. | Start with `./pennypilot --demo`. What file does each mode load, and which mode writes to disk? |
| 2. Gabby — [input.cpp](src/input.cpp) | `readText`, `readAmount`, `enterDetails`, `addTransaction`. Explain how the four arrays share one index per record, what `countUsed` means, and how the 100-entry limit is checked. | Choose `1` and add `Practice snack` under `Food` as an expense. Enter `-5` first, then `5`. When does `countUsed` increase? |
| 3. Angelo — [records.cpp](src/records.cpp) | `printRow`, `displayTransactions`, `searchByName`, `deleteTransaction`. Trace options `3` through `5` in `main`. Updating reuses `enterDetails`. | List with `2`, find `Practice snack` with `3`, update it with `4` by re-entering the same name, category, and type with an amount of `6`, then delete it with `5`. What happens when two records have the same name? |
| 4. Omar Abdelrazek — [reports.cpp](src/reports.cpp) | `swapTransactions`, `sortByAmount`, `totalFor`, `showDashboard`, `categorySpotlight`, `previewPurchase`. Trace one swap and explain income minus expenses. | Sort with `6`, show `Food` with `7`, preview `50` with `8`, then exit with `0`. Why must a swap move all four fields? |

Names and categories in the console use exact spelling and capitalization. Name-based commands use the first match.

## Optional browser showcase

Omar can show the browser showcase after the console demo. It starts with the same sample values and stores added entries in that browser. The group presentation can focus on the C++ program.

Run from the repo root with Node.js 20.9 or newer.

```sh
npm --prefix pennypilot-showcase ci
npm --prefix pennypilot-showcase run dev
```

Open the local URL printed in Terminal, usually <http://localhost:3000>. Press Control+C in Terminal when finished.

- `app/page.jsx` holds the sample transactions, totals, search, sorting, and form. React redraws the page when the transaction list changes.
- `app/styles.css` imports Tailwind and sets the colors, text, and spacing used across the page.
- `app/layout.jsx` loads the stylesheet and sets the browser tab title.
