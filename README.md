# ClearLedger

This is our CSCI 271 expense tracker. We built it in C++ to record income and expenses, see how much we’ve spent by category, and check what our balance would be after a purchase.

## How to run it

If you already cloned the repo, pull the latest changes with `git pull`. Otherwise, clone it and open the folder.

```sh
git clone https://github.com/artilesgabby/CSCI-271-expense-tracker.git
cd CSCI-271-expense-tracker
```

From the repo folder, build and start the demo.

```sh
g++ -std=c++11 src/*.cpp -o pennypilot
./pennypilot --demo
```

The demo loads six sample transactions with a starting balance of **$1,857.85**. Try `2` to list them, `7` then `Food` to see **$101.15** in spending, and `8` then `50` to preview a balance of **$1,807.85**. Enter `0` to exit. Demo changes reset each time you start it.

If you want to save your own transactions, run `./pennypilot` and choose `0` to save and exit.

On Windows with MinGW and PowerShell, build with `g++ -std=c++11 src/main.cpp src/input.cpp src/records.cpp src/reports.cpp -o pennypilot.exe` and run `.\pennypilot.exe --demo`.

## Who’s covering what

I’ll run the live demo and explain the reports. For your section, focus on how your functions work and why we wrote them that way.

| Person | Code | What to cover |
| --- | --- | --- |
| Laury | [main.cpp](src/main.cpp) | How the program starts, routes menu choices, and loads and saves records |
| Gabby | [input.cpp](src/input.cpp) | How we read and check input before adding or updating a transaction |
| Angelo | [records.cpp](src/records.cpp) | How we list, find, update, and delete transactions |
| Omar (me) | [reports.cpp](src/reports.cpp) | How we sort records, calculate totals, and preview purchases |

[PennyPilot.h](src/PennyPilot.h) is the header we all share. It declares the four transaction arrays and the functions we use across files.

- [Code guide with a walkthrough for each person](https://docs.google.com/document/d/18qAavmdCNjTfoxgVNgra_n6L33mrv3BadA0v94-u83M/edit)
- [Google Slides](https://docs.google.com/presentation/d/1Wjj7JWY2FBxtJPCUah-XF_uLKj9-UNABiy1ZK6I4DTw/edit) or [PowerPoint copy](ClearLedger-Presentation.pptx)

## Optional browser showcase

I can show the browser version if we have time. It uses the same sample transactions and saves its own entries in the browser.

With Node.js 20.9 or newer, run this from the repo folder and open the URL Terminal prints.

```sh
npm --prefix pennypilot-showcase ci
npm --prefix pennypilot-showcase run dev
```
