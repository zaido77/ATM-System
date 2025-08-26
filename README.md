# 💳 ATM System (C++)

This project is a **console-based ATM simulation system** built in
**C++**, providing a realistic ATM experience with features such as
deposits, withdrawals, balance checks, PIN management, **color
customization**, and **personalized transaction history logging**.

The system ensures data persistence by storing client accounts, action
history, and color settings in text files.

------------------------------------------------------------------------

## ✨ Features

-   🔐 **Login System**
    -   Secure login using **Account Number** and **PIN Code**
    -   Client data is stored in `Clients.txt`
-   💸 **Transactions**
    -   **Quick Withdraw** (predefined amounts: 20, 50, 100, 200, 400,
        600, 800, 1000)\
    -   **Normal Withdraw** (user-defined amount, must be multiple of
        5)\
    -   **Deposit** money into account\
    -   **Check Balance**
-   👤 **Client Services**
    -   Change **PIN Code**\
    -   View **Client Details**\
    -   View **Transaction History** (saved in
        `AccountNumber_History.txt`)
-   🖌️ **Color Settings**
    -   Customize interface colors for:
        -   Login Header\
        -   Main Menu Header\
        -   Menu Options\
        -   Error Messages\
    -   Reset all colors back to default\
    -   Each client's preferences are stored in
        `AccountNumber_Colors.txt`
-   📜 **Logging System**
    -   Every action (deposit, withdraw, PIN change, logout, etc.) is
        logged with **timestamp** and **date**\
    -   Clients have a dedicated **History File**
        (`AccountNumber_History.txt`)

------------------------------------------------------------------------

## 📂 File Structure

-   `Clients.txt` → Stores all registered client information\
-   `AccountNumber_History.txt` → Stores action logs for each client\
-   `AccountNumber_Colors.txt` → Stores personalized color settings per
    client

------------------------------------------------------------------------

## 🛠️ Tech & Libraries Used

-   **C++ Standard Library** (`iostream`, `fstream`, `vector`,
    `iomanip`, `cctype`, `cmath`)\
-   **Custom Utility Headers**
    -   `Inputs.h` → Safe input handling\
    -   `Utils.h` → Color handling & screen formatting\
    -   `String.h` → String manipulation utilities\
    -   `Time.h` → System date & time utilities
