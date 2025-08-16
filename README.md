# 💳 ATM System (C++)

This project is a **console-based ATM simulation system** built in **C++**, providing core ATM functionalities such as deposits, withdrawals, balance checks, PIN code management, and transaction history logging.  

The system reads and writes client data to text files, ensuring persistence of accounts and transaction history across sessions.

---

## ✨ Features

- 🔐 **Login System**
  - Secure login using **Account Number** and **PIN Code**
  - Client data is stored in `Clients.txt`

- 💸 **Transactions**
  - **Quick Withdraw** (predefined amounts: 20, 50, 100, 200, 400, 600, 800, 1000)
  - **Normal Withdraw** (user-defined amount, multiple of 5)
  - **Deposit** money into account
  - **Check Balance**

- 👤 **Client Services**
  - Change **PIN Code**
  - View **Client Details**
  - View **Transaction History** (saved per client in `AccountNumber_History.txt`)

- 📜 **Logging System**
  - Every transaction (deposit, withdraw, PIN change, logout) is logged with **timestamp** and **date**.
