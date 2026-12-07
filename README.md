# ClearLedger

This is our CSCI 271 Financial Expense Tracker. We used the C++ draft from Gabriela and Angelo as our base. We kept the original menu and added input checks, loading saved transactions, and a practice mode.

## Run the C++ tracker

Run these from the repo folder.

```sh
g++ -std=c++11 ClearLedger.cpp -o pennypilot
./pennypilot
```

Enter `y` at the first prompt for demo mode. It loads six sample transactions from `examples.txt`. Use `1` for the **$1,857.85** dashboard balance, `3` for the list, `7` to sort, and `9` to exit. Demo changes reset each time.

Enter `n` at the first prompt for your own ledger. Use `8` to save and `9` to exit. The app opens your saved records the next time you start in normal mode.

On Windows with MinGW, compile with `-o pennypilot.exe` and run `.\pennypilot.exe` in PowerShell.

## Who’s covering what

I’ll run the live C++ demo and explain sorting and the dashboard. Focus on what your functions do, how they work, and why the code is set up that way.

| Person | File | What to cover |
| --- | --- | --- |
| Laury | [main.cpp](src/main.cpp) | Menu, demo mode, and loading and saving |
| Gabriela | [input.cpp](src/input.cpp) | Reading and validating input before adding or updating |
| Angelo | [records.cpp](src/records.cpp) | Listing, finding, updating, and deleting transactions |
| Omar (me) | [reports.cpp](src/reports.cpp) | Bubble sort, swapping all four fields, and calculating the balance |

[ClearLedger.cpp](ClearLedger.cpp) is the full program. The files in `src/` are study excerpts with the same presenter labels. If we edit a section, let's keep its excerpt in sync.

- [Code guide](https://docs.google.com/document/d/18qAavmdCNjTfoxgVNgra_n6L33mrv3BadA0v94-u83M/edit)
- [Google Slides](https://docs.google.com/presentation/d/1Wjj7JWY2FBxtJPCUah-XF_uLKj9-UNABiy1ZK6I4DTw/edit) or [PowerPoint copy](ClearLedger-Presentation.pptx)

## Browser showcase

I’ll show this briefly after the C++ demo. It uses the same six sample transactions and saves its own entries in the browser. The React page handles the interactions. Tailwind handles layout and the CSS file sets the colors, type, and form styles.

To run it locally with Node.js 20.9 or newer, open the URL printed by these commands.

```sh
npm --prefix pennypilot-showcase ci
npm --prefix pennypilot-showcase run dev
```
