# STANDARD BANK - MULTI-BRANCH BANKING MANAGEMENT SYSTEM

## About
A C++ command-line banking management system developed as part of Programming 621
at Richfield Graduate Institute of Technology. The system simulates a multi-branch
banking environment with teller and customer functionality across three branches
(Pretoria, Johannesburg, and Cape Town).

**Author:** Mokgethwa Malehodi
**Module:** Programming 621  
**Language:** C++

---

## How to Compile and Run

### Requirements
- A C++ compiler (g++ is recommended)
- Windows

### Compile
```
g++ -o banking banking.cpp
```

### Run
```
banking.exe
```

On first run, the system will automatically create:
- `tellers.dat` — default teller accounts
- `branches.dat` — default branch data
- `system_config.txt` — system settings

If any of these files are missing or corrupted, delete them and restart the
program to regenerate.

---

## Default Teller Login Credentials

| Teller ID | Password     | Name                      | Branch               |
|-----------|--------------|---------------------------|----------------------|
| T001      | Teller@001   | Mooki Atomix              | PTA001 (Pretoria)    |
| T002      | Teller@002   | Jordan Carter             | JHB002 (Johannesburg)|
| T003      | Teller@003   | Jacques Bermon Webster II | CPT003 (Cape Town)   |

> Note: Login is locked after 3 failed attempts.

> Security Note: Default credentials are for demonstration purposes only.
> In a production environment, credentials would never be stored or displayed
> in plain text.

---

## How to Create a Customer Account

1. From the main menu, choose **1 (Teller Login)**
2. Enter your Teller ID and Password
3. From the teller menu, choose **1 (Register new customer)**
4. Fill in the following details when prompted:
   - Full Name (first and surname)
   - SA ID Number (must be exactly 13 digits)
   - Contact Number (must be exactly 10 digits)
   - Email Address (must contain @ and a domain)
   - Physical Address
   - Date of Birth (format: DD/MM/YYYY)
   - Account Type:
     - 1 = Savings (minimum deposit R100, interest 3.5%)
     - 2 = Cheque (minimum deposit R500, interest 1.5%)
     - 3 = Fixed Deposit (minimum deposit R1000, interest 7.5%)
     - 4 = Student (minimum deposit R50, interest 2.0%)
   - Initial Deposit Amount

5. On successful registration, the system will display:
   - The generated Account Number (e.g. ACC-PTA001-00001)
   - The generated 5-digit PIN

> **IMPORTANT:** The PIN is displayed only once. Write it down immediately
> and give it to the customer.

---

## How Customers Log In

1. From the main menu, choose **2 (Customer Login)**
2. Enter your Account Number (e.g. ACC-PTA001-00001)
3. Enter your 5-digit PIN

> Note: Account is locked after 3 failed login attempts.
> A teller cannot unlock a locked account in this version.

---

## How Customers Perform Transactions

After logging in, the customer menu offers:

**1. View Account Balance**
- Displays account type, balance, and projected yearly interest

**2. Perform a Transaction**
- 1 = Cash Deposit: Enter amount to deposit
- 2 = Cash Withdrawal: Enter amount to withdraw
  - Fixed Deposit accounts cannot withdraw during lock period
  - Cheque accounts have a R1000 overdraft limit
- 3 = Fund Transfer: Enter destination account number and amount

**3. View Account Statement**
- Shows full transaction history for the account

**4. Change PIN**
- Enter current PIN, then new 5-digit PIN, then confirm

**5. Logout**

---

## Teller-Assisted Transactions

1. Login as a teller
2. Choose **3 (Process a transaction)**
3. Enter the customer's account number
4. Ask the customer to enter their PIN
5. Choose the transaction type:
   - 1 = Cash Deposit
   - 2 = Cash Withdrawal
   - 3 = Fund Transfer
   - 4 = Account Statement

> Note: Tellers can only process transactions for customers registered
> at their own branch.

---

## File Structure

| File                     | Purpose                              |
|--------------------------|--------------------------------------|
| banking.cpp              | Full source code                     |
| tellers.dat              | Teller credential data (binary)      |
| branches.dat             | Branch information (binary)          |
| customers.dat            | Registered customer accounts (binary)|
| transactions.dat         | Transaction history (binary)         |
| system_config.txt        | System configuration settings        |
| README.md                | This file                            |

---

## Additional Notes

- All passwords and PINs are stored encrypted
- Interest can be applied from the teller menu (option 5)
- Reports are available from the teller menu (option 4)
- Data can be backed up and exported from the main menu (option 4 - File Management)
- The system supports a maximum of 100 customers and 10 tellers across 3 branches

---

*End of README*
