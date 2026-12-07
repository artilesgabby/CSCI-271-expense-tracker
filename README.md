# ClearLedger

This is our CSCI 271 Financial Expense Tracker. We used the C++ draft from Gabriela and Angelo as our base. We kept the original menu and added input checks, loading saved transactions, and a practice mode.

## Run the C++ tracker

From the repo folder, compile either version and start the practice session.

```sh
# Four presenter files
g++ -std=c++11 src/main.cpp src/input.cpp src/records.cpp src/reports.cpp -o pennypilot

# Or the complete single-file version
g++ -std=c++11 ClearLedger.cpp -o pennypilot

./pennypilot --demo
```

The demo starts with six transactions. Enter `1` to see the **$1,857.85** balance, `3` to see the list, `7` to sort by amount, and `9` to exit. Demo changes reset each time you run it.

For your own ledger, run `./pennypilot` without `--demo`. Use `8` to save before exiting with `9`. The app loads your saved records the next time it starts.

On Windows with MinGW, use `-o pennypilot.exe` and run `.\pennypilot.exe --demo` in PowerShell.

## Who’s covering what

I’ll run the live C++ demo and explain sorting and the dashboard. Focus on what your functions do, how they work, and why the code is set up that way.

| Person | File | What to cover |
| --- | --- | --- |
| Laury | [main.cpp](src/main.cpp) | Menu, demo mode, and loading and saving |
| Gabriela | [input.cpp](src/input.cpp) | Reading and validating input before adding or updating |
| Angelo | [records.cpp](src/records.cpp) | Listing, finding, updating, and deleting transactions |
| Omar (me) | [reports.cpp](src/reports.cpp) | Bubble sort, swapping all four fields, and calculating the balance |

The four files use [PennyPilot.h](src/PennyPilot.h) to share the same arrays. [ClearLedger.cpp](ClearLedger.cpp) puts the full program in one file. After changing the presenter files, run `sh scripts/build-standalone.sh` to refresh it.

- [Code guide](https://docs.google.com/document/d/18qAavmdCNjTfoxgVNgra_n6L33mrv3BadA0v94-u83M/edit)
- [Google Slides](https://docs.google.com/presentation/d/1Wjj7JWY2FBxtJPCUah-XF_uLKj9-UNABiy1ZK6I4DTw/edit) or [PowerPoint copy](ClearLedger-Presentation.pptx)

## Browser showcase

I’ll show this briefly after the C++ demo. It uses the same six sample transactions and saves its own entries in the browser. The React page handles the interactions. Tailwind handles layout and the CSS file sets the colors, type, and form styles.

To run it locally with Node.js 20.9 or newer, open the URL printed by these commands.

```sh
npm --prefix pennypilot-showcase ci
npm --prefix pennypilot-showcase run dev
```
