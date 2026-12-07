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
  const [activeIndex, setActiveIndex] = useState(null);
  const selected = transactions[activeIndex];

  useEffect(() => {
    try {
      const saved = JSON.parse(localStorage.getItem(storageKey));
      if (Array.isArray(saved)) setTransactions(saved);
    } catch {
      // The sample ledger is still available if storage cannot be read.
    }
  }, []);

  function saveTransaction(event) {
    event.preventDefault();
    const form = new FormData(event.currentTarget);
    const name = form.get("name").trim();
    const category = form.get("category").trim();
    const type = form.get("type");
    const amount = Number(form.get("amount"));
    if (!name || !category || !Number.isFinite(amount) || amount <= 0) return;

    const entry = { name, category, type, amount };
    const updated = activeIndex === -1
      ? [...transactions, entry]
      : transactions.map((item, index) => index === activeIndex ? entry : item);
    saveLedger(updated);
    setActiveIndex(null);
  }

  function removeTransaction(index) {
    saveLedger(transactions.filter((item, position) => position !== index));
    setActiveIndex(null);
  }

  // The browser showcase keeps its own copy of the ledger.
  function saveLedger(nextTransactions) {
    setTransactions(nextTransactions);
    try {
      localStorage.setItem(storageKey, JSON.stringify(nextTransactions));
    } catch {
      // Keep the entry in the current session if storage is unavailable.
    }
  }

  let income = 0;
  let expenses = 0;

  for (const transaction of transactions) {
    if (transaction.type === "Income") {
      income += transaction.amount;
    } else {
      expenses += transaction.amount;
    }
  }

  const search = query.trim().toLowerCase();
  const visible = transactions
    .map((item, index) => ({ ...item, index }))
    .filter(({ name }) => name.toLowerCase().includes(search));
  if (sortOrder === "low") visible.sort((a, b) => a.amount - b.amount);
  if (sortOrder === "high") visible.sort((a, b) => b.amount - a.amount);

  return (
    <main className="mx-auto max-w-5xl px-4 py-8 sm:px-8 sm:py-14">
      <header className="mb-6 flex flex-wrap items-end justify-between gap-4">
        <div>
          <p className="eyebrow">CSCI 271 / ClearLedger</p>
          <h1>Financial Expense Tracker</h1>
          <p className="text-sm text-slate-600">Browser showcase. Changes are saved on this device.</p>
        </div>
        <button
          className="primary-button"
          type="button"
          aria-expanded={activeIndex !== null}
          onClick={() => setActiveIndex(activeIndex === null ? -1 : null)}
        >
          {activeIndex === null ? "Add transaction" : "Close form"}
        </button>
      </header>

      {activeIndex !== null && (
        <form key={activeIndex} className="panel mb-5 grid gap-4 sm:grid-cols-2" onSubmit={saveTransaction}>
          <h2 className="sm:col-span-2">{selected ? "Edit transaction" : "New transaction"}</h2>
          <label>Name<input name="name" defaultValue={selected?.name} required pattern=".*\S.*" /></label>
          <label>Category<input name="category" defaultValue={selected?.category} required pattern=".*\S.*" /></label>
          <label>Type<select name="type" defaultValue={selected?.type ?? "Expense"}><option>Expense</option><option>Income</option></select></label>
          <label>Amount<input name="amount" type="number" min="0.01" step="0.01" defaultValue={selected?.amount} required /></label>
          <button className="primary-button justify-self-start" type="submit">Save transaction</button>
        </form>
      )}

      <dl className="summary grid grid-cols-2 gap-5 sm:grid-cols-4">
        <div className="col-span-2 sm:col-span-1"><dt>Current balance</dt><dd>{dollars.format(income - expenses)}</dd></div>
        <div><dt>Income</dt><dd>{dollars.format(income)}</dd></div>
        <div><dt>Expenses</dt><dd>{dollars.format(expenses)}</dd></div>
        <div><dt>Transactions</dt><dd>{transactions.length}</dd></div>
      </dl>

      <div className="mt-5">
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
          <div className="overflow-x-auto" tabIndex={0} role="region" aria-label="Transaction table">
            <table className="w-full text-left text-sm">
              <thead>
                <tr><th scope="col">Name</th><th scope="col">Category</th><th scope="col" className="text-right">Amount</th><th scope="col" className="text-right">Actions</th></tr>
              </thead>
              <tbody>
                {visible.map((item) => (
                  <tr key={item.index}>
                    <td>{item.name}</td>
                    <td>{item.category}</td>
                    <td className="whitespace-nowrap text-right tabular-nums">
                      {item.type === "Income" ? "+" : "−"}{dollars.format(item.amount)}
                    </td>
                    <td className="whitespace-nowrap text-right">
                      <button className="text-action" type="button" aria-label={`Edit ${item.name}`} onClick={() => { setActiveIndex(item.index); window.scrollTo(0, 0); }}>Edit</button>
                      <button className="text-action" type="button" aria-label={`Delete ${item.name}`} onClick={() => removeTransaction(item.index)}>Delete</button>
                    </td>
                  </tr>
                ))}
              </tbody>
            </table>
          </div>
          {visible.length === 0 && <p className="py-3 text-sm text-slate-600">No matching transactions.</p>}
        </section>

      </div>
    </main>
  );
}
