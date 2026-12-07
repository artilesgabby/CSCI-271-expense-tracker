import "./styles.css";

export const metadata = {
  title: "PennyPilot",
  description: "A sample income and expense ledger",
};

export default function Layout({ children }) {
  return (
    <html lang="en">
      <body>{children}</body>
    </html>
  );
}
