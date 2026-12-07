"use client";

import { useEffect, useState } from "react";

const sampleTransactions = [
  { name: "Paycheck", category: "Work", type: "Income", amount: 1800 },
  { name: "Groceries", category: "Food", type: "Expense", amount: 86.40 },
  { name: "Bus pass", category: "Transport", type: "Expense", amount: 33 },
  { name: "Phone bill", category: "Bills", type: "Expense", amount: 58 },
  { name: "Freelance", category: "Work", type: "Income", amount: 250 },
  { name: "Lunch", category: "Food", type: "Expense", amount: 14.75 },
];

const storageKey = "pennypilot-preview";
const dollars = new Intl.NumberFormat("en-US", {
  style: "currency",
  currency: "USD",
});

export default function ClearLedger() {
  const [transactions, setTransactions] = useState(sampleTransactions);
  const [query, setQuery] = useState("");
  const [sortOrder, setSortOrder] = useState("");
  const [showForm, setShowForm] = useState(false);

  useEffect(() => {
    try {
      const saved = JSON.parse(localStorage.getItem(storageKey));
      if (Array.isArray(saved)) setTransactions(saved);
    } catch {
      // The sample ledger is still available if storage cannot be read.
    }
  }, []);

  function addTransaction(event) {
    event.preventDefault();
    const form = new FormData(event.currentTarget);
    const name = form.get("name").trim();
    const category = form.get("category").trim();
    const type = form.get("type");
    const amount = Number(form.get("amount"));
    if (!name || !category || !Number.isFinite(amount) || amount <= 0) return;

    const nextTransactions = [{ name, category, type, amount }, ...transactions];
    setTransactions(nextTransactions);
    try {
      localStorage.setItem(storageKey, JSON.stringify(nextTransactions));
    } catch {
      // Keep the entry in the current session if storage is unavailable.
    }
    setShowForm(false);
  }

  let income = 0;
  let expenses = 0;
  const categoryTotals = new Map();

  for (const transaction of transactions) {
    if (transaction.type === "Income") {
      income += transaction.amount;
    } else {
      expenses += transaction.amount;
      const spent = categoryTotals.get(transaction.category) ?? 0;
      categoryTotals.set(transaction.category, spent + transaction.amount);
    }
  }

  const search = query.trim().toLowerCase();
  const visible = transactions.filter(({ name }) => name.toLowerCase().includes(search));
  if (sortOrder === "low") visible.sort((a, b) => a.amount - b.amount);
  if (sortOrder === "high") visible.sort((a, b) => b.amount - a.amount);

  return (
    <main className="mx-auto max-w-5xl px-4 py-8 sm:px-8 sm:py-14">
      <header className="mb-6 flex flex-wrap items-end justify-between gap-4">
        <div>
          <h1>ClearLedger</h1>
          <p className="text-sm text-slate-600">Sample ledger · Changes are saved in this browser.</p>
        </div>
        <button
          className="primary-button"
          type="button"
          aria-expanded={showForm}
          onClick={() => setShowForm(!showForm)}
        >
          {showForm ? "Close form" : "Add transaction"}
        </button>
      </header>

      {showForm && (
        <form className="panel mb-5 grid gap-4 sm:grid-cols-2" onSubmit={addTransaction}>
          <label>Name<input name="name" required pattern=".*\S.*" /></label>
          <label>Category<input name="category" required pattern=".*\S.*" /></label>
          <label>Type<select name="type"><option>Expense</option><option>Income</option></select></label>
          <label>Amount<input name="amount" type="number" min="0.01" step="0.01" required /></label>
          <button className="primary-button justify-self-start" type="submit">Save transaction</button>
        </form>
      )}

      <dl className="summary grid grid-cols-2 gap-5 sm:grid-cols-3">
        <div className="col-span-2 sm:col-span-1"><dt>Balance</dt><dd>{dollars.format(income - expenses)}</dd></div>
        <div><dt>Income</dt><dd>{dollars.format(income)}</dd></div>
        <div><dt>Expenses</dt><dd>{dollars.format(expenses)}</dd></div>
      </dl>

      <div className="mt-5 grid items-start gap-5 lg:grid-cols-[2fr_1fr]">
        <section className="panel">
          <h2>Transactions</h2>
          <div className="my-4 grid gap-3 sm:grid-cols-2">
            <label>Search by name<input value={query} onChange={(event) => setQuery(event.target.value)} /></label>
            <label>
              Sort by amount
              <select value={sortOrder} onChange={(event) => setSortOrder(event.target.value)}>
                <option value="">Entry order</option>
                <option value="low">Low to high</option>
                <option value="high">High to low</option>
              </select>
            </label>
          </div>
          <div className="overflow-x-auto">
            <table className="w-full text-left text-sm">
              <thead>
                <tr><th scope="col">Name</th><th scope="col">Category</th><th scope="col" className="text-right">Amount</th></tr>
              </thead>
              <tbody>
                {visible.map((item, index) => (
                  <tr key={index}>
                    <td>{item.name}</td>
                    <td>{item.category}</td>
                    <td className="whitespace-nowrap text-right tabular-nums">
                      {item.type === "Income" ? "+" : "−"}{dollars.format(item.amount)}
                    </td>
                  </tr>
                ))}
              </tbody>
            </table>
          </div>
          {visible.length === 0 && <p className="py-3 text-sm text-slate-600">No matching transactions.</p>}
        </section>

        <section className="panel">
          <h2>Spending by category</h2>
          <ul className="mt-4 space-y-4">
            {[...categoryTotals].map(([category, total]) => (
              <li key={category}>
                <div className="mb-1 flex justify-between gap-3 text-sm">
                  <span>{category}</span><span className="tabular-nums">{dollars.format(total)}</span>
                </div>
                <progress aria-label={category + " share of expenses"} value={total} max={expenses} />
              </li>
            ))}
          </ul>
        </section>
      </div>
    </main>
  );
}
