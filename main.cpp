#include <iostream>
#include <fstream>   // for file handling
#include <string>
#include <cstring>   // for strcpy
#include <cstdlib>   // for rand()
#include <ctime>     // for time()
#include <stdexcept> // needed for try-catch exceptions
using namespace std;

// ENCRYPTION FUNCTION
string encrypt_password(string password) {
    for (int i = 0; i < password.length(); i++) {
        password[i] = password[i] + 3;
    }
    return password;
}

/*
1.2.2 - ACCOUNT TYPES USING INHERITANCE
Base class: Account
Derived classes: Savings, Cheque, FixedDeposit, Student
*/

class Account {
public:
    double balance;
    double minimum_deposit;
    double interest_rate;
    string account_type;

    Account() {
        balance         = 0.0;
        minimum_deposit = 0.0;
        interest_rate   = 0.0;
        account_type    = "Unknown";
    }

    virtual void display_account_info() {
        cout << "Account Type    : " << account_type     << endl;
        cout << "Minimum Deposit : R" << minimum_deposit << endl;
        cout << "Interest Rate   : " << interest_rate << "%" << endl;
        cout << "Balance         : R" << balance         << endl;
    }

    virtual double calculate_interest() {
        return balance * (interest_rate / 100);
    }
};

// SAVINGS ACCOUNT
class SavingsAccount : public Account {
public:
    SavingsAccount() {
        account_type    = "Savings";
        minimum_deposit = 100.00;
        interest_rate   = 3.5;
    }

    void display_account_info() {
        cout << "\n--- SAVINGS ACCOUNT ---" << endl;
        Account::display_account_info();
        cout << "Benefit: Earns interest on balance" << endl;
    }

    double calculate_interest() {
        return balance * (interest_rate / 100);
    }
};

// CHEQUE ACCOUNT
class ChequeAccount : public Account {
public:
    double overdraft_limit;

    ChequeAccount() {
        account_type    = "Cheque";
        minimum_deposit = 500.00;
        interest_rate   = 1.5;
        overdraft_limit = 1000.00;
    }

    void display_account_info() {
        cout << "\n--- CHEQUE ACCOUNT ---" << endl;
        Account::display_account_info();
        cout << "Overdraft Limit : R" << overdraft_limit << endl;
        cout << "Benefit: Has overdraft facility" << endl;
    }

    double calculate_interest() {
        return balance * (interest_rate / 100);
    }
};

// FIXED DEPOSIT ACCOUNT
class FixedDepositAccount : public Account {
public:
    int lock_period_months;

    FixedDepositAccount() {
        account_type       = "Fixed Deposit";
        minimum_deposit    = 1000.00;
        interest_rate      = 7.5;
        lock_period_months = 12;
    }

    void display_account_info() {
        cout << "\n--- FIXED DEPOSIT ACCOUNT ---" << endl;
        Account::display_account_info();
        cout << "Lock Period     : " << lock_period_months << " months" << endl;
        cout << "Benefit: Highest interest rate" << endl;
    }

    double calculate_interest() {
        return balance * (interest_rate / 100);
    }
};

// STUDENT ACCOUNT
class StudentAccount : public Account {
public:
    StudentAccount() {
        account_type    = "Student";
        minimum_deposit = 50.00;
        interest_rate   = 2.0;
    }

    void display_account_info() {
        cout << "\n--- STUDENT ACCOUNT ---" << endl;
        Account::display_account_info();
        cout << "Benefit: Low minimum deposit for students" << endl;
    }

    double calculate_interest() {
        return balance * (interest_rate / 100);
    }
};

Account* create_account(string account_type) {

    if (account_type == "Savings") {
        return new SavingsAccount();
    } else if (account_type == "Cheque") {
        return new ChequeAccount();
    } else if (account_type == "Fixed Deposit") {
        return new FixedDepositAccount();
    } else if (account_type == "Student") {
        return new StudentAccount();
    }

    return new Account();
}

// 1.3.2 - TRANSACTION CLASS
class Transaction {
public:
    char account_number[25];
    char type[20];
    double amount;
    double balance_after;
    char date_time[30];
    char description[100];
};

void save_transaction_to_file(Transaction t) {

    ofstream file("transactions.dat", ios::binary | ios::app);

    if (file.is_open()) {
        file.write((char*)&t, sizeof(Transaction));
        file.close();
    } else {
        cout << "Error: Could not save transaction." << endl;
    }
}

string get_current_datetime() {

    time_t now = time(0);
    tm* local  = localtime(&now);

    string year  = to_string(1900 + local->tm_year);
    string month = to_string(1 + local->tm_mon);
    string day   = to_string(local->tm_mday);
    string hour  = to_string(local->tm_hour);
    string min   = to_string(local->tm_min);
    string sec   = to_string(local->tm_sec);

    if (month.length() == 1) month = "0" + month;
    if (day.length()   == 1) day   = "0" + day;
    if (hour.length()  == 1) hour  = "0" + hour;
    if (min.length()   == 1) min   = "0" + min;
    if (sec.length()   == 1) sec   = "0" + sec;

    return year + "/" + month + "/" + day + " " + hour + ":" + min + ":" + sec;
}

string get_today_date() {

    time_t now = time(0);
    tm* local  = localtime(&now);

    string year  = to_string(1900 + local->tm_year);
    string month = to_string(1 + local->tm_mon);
    string day   = to_string(local->tm_mday);

    if (month.length() == 1) month = "0" + month;
    if (day.length()   == 1) day   = "0" + day;

    return year + "/" + month + "/" + day;
}

// 1.4.1 - BRANCH STRUCT
struct Branch {
    char branch_code[10];
    char branch_name[50];
    char city[30];
    char address[100];
    char phone[15];
    char manager_name[50];
    int  total_customers;
    double total_balance;
};

// BRANCH FILE FUNCTIONS

void save_branches_to_file(Branch branches[], int count) {

    ofstream file("branches.dat", ios::binary);

    if (file.is_open()) {
        for (int i = 0; i < count; i++) {
            file.write((char*)&branches[i], sizeof(Branch));
        }
        file.close();
    } else {
        cout << "Error: Could not open branches.dat for writing." << endl;
    }
}

int load_branches_from_file(Branch branches[], int max_count) {

    ifstream file("branches.dat", ios::binary);
    int count = 0;

    if (file.is_open()) {
        while (file.read((char*)&branches[count], sizeof(Branch))) {
            count++;
            if (count >= max_count) {
                break;
            }
        }
        file.close();
    } else {
        cout << "Note: branches.dat not found." << endl;
    }

    return count;
}

void setup_default_branches() {

    ifstream check("branches.dat", ios::binary);
    if (check.is_open()) {
        check.close();
        return;
    }

    Branch default_branches[3];

    strcpy(default_branches[0].branch_code,  "PTA001");
    strcpy(default_branches[0].branch_name,  "Pretoria Main Branch");
    strcpy(default_branches[0].city,         "Pretoria");
    strcpy(default_branches[0].address,      "123 Church Street, Pretoria CBD");
    strcpy(default_branches[0].phone,        "0123456789");
    strcpy(default_branches[0].manager_name, "Mooki Atomix");
    default_branches[0].total_customers = 0;
    default_branches[0].total_balance   = 0.0;

    strcpy(default_branches[1].branch_code,  "JHB002");
    strcpy(default_branches[1].branch_name,  "Johannesburg Central Branch");
    strcpy(default_branches[1].city,         "Johannesburg");
    strcpy(default_branches[1].address,      "456 Commissioner Street, JHB CBD");
    strcpy(default_branches[1].phone,        "0119876543");
    strcpy(default_branches[1].manager_name, "Jordan Carter");
    default_branches[1].total_customers = 0;
    default_branches[1].total_balance   = 0.0;

    strcpy(default_branches[2].branch_code,  "CPT003");
    strcpy(default_branches[2].branch_name,  "Cape Town Waterfront Branch");
    strcpy(default_branches[2].city,         "Cape Town");
    strcpy(default_branches[2].address,      "789 Adderley Street, Cape Town CBD");
    strcpy(default_branches[2].phone,        "0211234567");
    strcpy(default_branches[2].manager_name, "Jacques Bermon Webster II");
    default_branches[2].total_customers = 0;
    default_branches[2].total_balance   = 0.0;

    save_branches_to_file(default_branches, 3);
    cout << "Default branches created." << endl;
}

int find_branch(Branch branches[], int branch_count, string branch_code) {

    for (int i = 0; i < branch_count; i++) {
        if (branch_code == branches[i].branch_code) {
            return i;
        }
    }

    return -1;
}

void update_branch_stats(Branch branches[], int branch_count, string branch_code, double new_balance) {

    int index = find_branch(branches, branch_count, branch_code);

    if (index != -1) {
        branches[index].total_customers++;
        branches[index].total_balance += new_balance;
        save_branches_to_file(branches, branch_count);
    }
}

// TELLER AND CUSTOMER CLASSES

class Teller {
public:
    char teller_ID[10];
    char full_name[50];
    char encrypted_password[50];
    char branch_code[10];
};

class Customer {
public:
    char account_number[25];
    char full_name[50];
    char id_number[15];
    char contact_number[15];
    char email[50];
    char physical_address[100];
    char date_of_birth[15];
    char account_type[20];
    char branch_code[10];
    char encrypted_pin[10];
    double balance;
    bool is_locked;
};

// TELLER FILE FUNCTIONS

void save_tellers_to_file(Teller tellers[], int count) {

    ofstream file("tellers.dat", ios::binary);

    if (file.is_open()) {
        for (int i = 0; i < count; i++) {
            file.write((char*)&tellers[i], sizeof(Teller));
        }
        file.close();
    } else {
        cout << "Error: Could not open tellers.dat for writing." << endl;
    }
}

int load_tellers_from_file(Teller tellers[], int max_count) {

    ifstream file("tellers.dat", ios::binary);
    int count = 0;

    if (file.is_open()) {
        while (file.read((char*)&tellers[count], sizeof(Teller))) {
            count++;
            if (count >= max_count) {
                break;
            }
        }
        file.close();
    } else {
        cout << "Note: tellers.dat not found." << endl;
    }

    return count;
}

void setup_default_tellers() {

    ifstream check("tellers.dat", ios::binary);
    if (check.is_open()) {
        check.close();
        return;
    }

    Teller default_tellers[3];

    strcpy(default_tellers[0].teller_ID, "T001");
    strcpy(default_tellers[0].full_name, "Mooki Atomix");
    string pass1 = encrypt_password("Teller@001");
    strcpy(default_tellers[0].encrypted_password, pass1.c_str());
    strcpy(default_tellers[0].branch_code, "PTA001");

    strcpy(default_tellers[1].teller_ID, "T002");
    strcpy(default_tellers[1].full_name, "Jordan Carter");
    string pass2 = encrypt_password("Teller@002");
    strcpy(default_tellers[1].encrypted_password, pass2.c_str());
    strcpy(default_tellers[1].branch_code, "JHB002");

    strcpy(default_tellers[2].teller_ID, "T003");
    strcpy(default_tellers[2].full_name, "Jacques Bermon Webster II");
    string pass3 = encrypt_password("Teller@003");
    strcpy(default_tellers[2].encrypted_password, pass3.c_str());
    strcpy(default_tellers[2].branch_code, "CPT003");

    save_tellers_to_file(default_tellers, 3);
    cout << "Default tellers created." << endl;
}

// CUSTOMER FILE FUNCTIONS

void save_customer_to_file(Customer customer) {

    ofstream file("customers.dat", ios::binary | ios::app);

    if (file.is_open()) {
        file.write((char*)&customer, sizeof(Customer));
        file.close();
    } else {
        cout << "Error: Could not open customers.dat for writing." << endl;
    }
}

int load_customers_from_file(Customer customers[], int max_count) {

    ifstream file("customers.dat", ios::binary);
    int count = 0;

    if (file.is_open()) {
        while (file.read((char*)&customers[count], sizeof(Customer))) {
            count++;
            if (count >= max_count) {
                break;
            }
        }
        file.close();
    } else {
        cout << "Note: customers.dat not found." << endl;
    }

    return count;
}

void update_customers_in_file(Customer customers[], int count) {

    ofstream file("customers.dat", ios::binary | ios::trunc);

    if (file.is_open()) {
        for (int i = 0; i < count; i++) {
            file.write((char*)&customers[i], sizeof(Customer));
        }
        file.close();
    } else {
        cout << "Error: Could not update customers.dat." << endl;
    }
}

// HELPER FUNCTIONS

string generate_pin() {

    srand(time(0));
    string pin = "";

    for (int i = 0; i < 5; i++) {
        int digit = rand() % 10;
        pin += to_string(digit);
    }

    return pin;
}

string generate_account_number(string branch_code, int customer_count) {

    string number = to_string(customer_count + 1);

    while (number.length() < 5) {
        number = "0" + number;
    }

    return "ACC-" + branch_code + "-" + number;
}

bool validate_id_number(string id) {

    if (id.length() != 13) {
        return false;
    }

    for (int i = 0; i < id.length(); i++) {
        if (id[i] < '0' || id[i] > '9') {
            return false;
        }
    }

    return true;
}

bool validate_contact_number(string contact) {

    if (contact.length() != 10) {
        return false;
    }

    for (int i = 0; i < contact.length(); i++) {
        if (contact[i] < '0' || contact[i] > '9') {
            return false;
        }
    }

    return true;
}

bool validate_email(string email) {

    int at_position = -1;
    for (int i = 0; i < email.length(); i++) {
        if (email[i] == '@') {
            at_position = i;
            break;
        }
    }

    if (at_position == -1) {
        return false;
    }

    bool has_dot_after_at = false;
    for (int i = at_position; i < email.length(); i++) {
        if (email[i] == '.') {
            has_dot_after_at = true;
            break;
        }
    }

    return has_dot_after_at;
}

bool validate_date(string date) {

    if (date.length() != 10) {
        return false;
    }

    if (date[2] != '/' || date[5] != '/') {
        return false;
    }

    for (int i = 0; i < date.length(); i++) {
        if (i == 2 || i == 5) {
            continue;
        }
        if (date[i] < '0' || date[i] > '9') {
            return false;
        }
    }

    return true;
}

// 1.3.1 - TRANSACTION AUTHENTICATION

bool verify_customer_pin(Customer customers[], int count, int customer_index) {

    string input_pin;
    int tries    = 0;
    bool correct = false;

    cout << "\n--- PIN VERIFICATION ---" << endl;
    cout << "Customer: " << customers[customer_index].full_name << endl;
    cout << "Ask the customer to enter their PIN." << endl;

    while (tries < 3) {

        cout << "Enter customer PIN: ";
        cin >> input_pin;

        if (encrypt_password(input_pin) == customers[customer_index].encrypted_pin) {
            correct = true;
            break;
        }

        tries++;
        cout << "Incorrect PIN!" << endl;
        cout << "Attempts remaining: " << (3 - tries) << endl;
    }

    if (correct == false) {
        cout << "\nToo many incorrect PIN attempts." << endl;
        customers[customer_index].is_locked = true;
        update_customers_in_file(customers, count);
        cout << "Account " << customers[customer_index].account_number;
        cout << " has been temporarily locked." << endl;
        return false;
    }

    cout << "PIN verified successfully." << endl;
    return true;
}

int find_customer_by_account(Customer customers[], int count, string account_number) {

    for (int i = 0; i < count; i++) {
        if (account_number == customers[i].account_number) {
            return i;
        }
    }

    return -1;
}

// 1.3.3 - TRANSACTION VALIDATION FUNCTIONS

void validate_amount(double amount) {

    try {

        if (amount <= 0) {
            throw invalid_argument("Amount must be greater than zero.");
        }

        if (amount > 1000000) {
            throw invalid_argument("Amount exceeds maximum transaction limit of R1,000,000.");
        }

    } catch (invalid_argument& e) {
        cout << "Invalid amount: " << e.what() << endl;
        throw;
    }
}

void validate_withdrawal(double amount, double balance, string account_type) {

    try {

        validate_amount(amount);

        if (account_type == "Cheque") {
            if (amount > balance + 1000.00) {
                throw runtime_error("Insufficient funds. Exceeds overdraft limit of R1000.");
            }
        } else if (account_type == "Fixed Deposit") {
            throw runtime_error("Withdrawals not allowed on Fixed Deposit accounts during lock period.");
        } else {
            if (amount > balance) {
                throw runtime_error("Insufficient funds. Available balance: R" + to_string(balance));
            }
        }

    } catch (runtime_error& e) {
        cout << "Withdrawal error: " << e.what() << endl;
        throw;
    }
}

void validate_transfer(double amount, double balance, string from_account, string to_account) {

    try {

        validate_amount(amount);

        if (from_account == to_account) {
            throw invalid_argument("Cannot transfer to your own account.");
        }

        if (amount > balance) {
            throw runtime_error("Insufficient funds for transfer. Available: R" + to_string(balance));
        }

    } catch (exception& e) {
        cout << "Transfer error: " << e.what() << endl;
        throw;
    }
}

void validate_pin_format(string pin) {

    try {

        if (pin.length() != 5) {
            throw invalid_argument("PIN must be exactly 5 digits.");
        }

        for (int i = 0; i < pin.length(); i++) {
            if (pin[i] < '0' || pin[i] > '9') {
                throw invalid_argument("PIN must contain numbers only.");
            }
        }

    } catch (invalid_argument& e) {
        cout << "PIN format error: " << e.what() << endl;
        throw;
    }
}

// 1.3.2 - TRANSACTION TYPE FUNCTIONS

void do_deposit(Customer customers[], int count, int customer_index) {

    double amount;
    cout << "Enter deposit amount: R";
    cin >> amount;

    try {

        validate_amount(amount);

        customers[customer_index].balance += amount;
        update_customers_in_file(customers, count);

        Transaction t;
        strcpy(t.account_number, customers[customer_index].account_number);
        strcpy(t.type, "Deposit");
        t.amount        = amount;
        t.balance_after = customers[customer_index].balance;
        string dt = get_current_datetime();
        strcpy(t.date_time, dt.c_str());
        strcpy(t.description, "Cash deposit");
        save_transaction_to_file(t);

        cout << "Deposit successful!" << endl;
        cout << "Amount  : R" << amount << endl;
        cout << "Balance : R" << customers[customer_index].balance << endl;

    } catch (exception& e) {
        cout << "Deposit cancelled." << endl;
    }
}

void do_withdrawal(Customer customers[], int count, int customer_index) {

    double amount;
    cout << "Enter withdrawal amount: R";
    cin >> amount;

    try {

        validate_withdrawal(
            amount,
            customers[customer_index].balance,
            string(customers[customer_index].account_type)
        );

        customers[customer_index].balance -= amount;
        update_customers_in_file(customers, count);

        Transaction t;
        strcpy(t.account_number, customers[customer_index].account_number);
        strcpy(t.type, "Withdrawal");
        t.amount        = amount;
        t.balance_after = customers[customer_index].balance;
        string dt = get_current_datetime();
        strcpy(t.date_time, dt.c_str());
        strcpy(t.description, "Cash withdrawal");
        save_transaction_to_file(t);

        cout << "Withdrawal successful!" << endl;
        cout << "Amount  : R" << amount << endl;
        cout << "Balance : R" << customers[customer_index].balance << endl;

    } catch (exception& e) {
        cout << "Withdrawal cancelled." << endl;
    }
}

void do_transfer(Customer customers[], int count, int from_index) {

    string to_account;
    cout << "Enter destination account number: ";
    cin >> to_account;

    int to_index = find_customer_by_account(customers, count, to_account);

    if (to_index == -1) {
        cout << "Destination account not found." << endl;
        return;
    }

    cout << "\nDestination Account:" << endl;
    cout << "Name   : " << customers[to_index].full_name      << endl;
    cout << "Account: " << customers[to_index].account_number << endl;

    double amount;
    cout << "\nEnter transfer amount: R";
    cin >> amount;

    try {

        validate_transfer(
            amount,
            customers[from_index].balance,
            string(customers[from_index].account_number),
            to_account
        );

        cout << "\nConfirm transfer of R" << amount;
        cout << " to " << customers[to_index].full_name << "?" << endl;
        cout << "1. Yes" << endl;
        cout << "2. No"  << endl;
        cout << "Enter choice: ";

        int confirm;
        cin >> confirm;

        if (confirm != 1) {
            cout << "Transfer cancelled." << endl;
            return;
        }

        customers[from_index].balance -= amount;
        customers[to_index].balance   += amount;
        update_customers_in_file(customers, count);

        Transaction t_out;
        strcpy(t_out.account_number, customers[from_index].account_number);
        strcpy(t_out.type, "Transfer Out");
        t_out.amount        = amount;
        t_out.balance_after = customers[from_index].balance;
        string dt = get_current_datetime();
        strcpy(t_out.date_time, dt.c_str());
        string desc_out = "Transfer to " + string(customers[to_index].account_number);
        strcpy(t_out.description, desc_out.c_str());
        save_transaction_to_file(t_out);

        Transaction t_in;
        strcpy(t_in.account_number, customers[to_index].account_number);
        strcpy(t_in.type, "Transfer In");
        t_in.amount        = amount;
        t_in.balance_after = customers[to_index].balance;
        strcpy(t_in.date_time, dt.c_str());
        string desc_in = "Transfer from " + string(customers[from_index].account_number);
        strcpy(t_in.description, desc_in.c_str());
        save_transaction_to_file(t_in);

        cout << "\nTransfer successful!" << endl;
        cout << "Sent    : R" << amount << endl;
        cout << "To      : " << customers[to_index].full_name << endl;
        cout << "Balance : R" << customers[from_index].balance << endl;

    } catch (exception& e) {
        cout << "Transfer cancelled." << endl;
    }
}

void show_account_statement(string account_number) {

    cout << "\n********************************" << endl;
    cout << "       ACCOUNT STATEMENT        " << endl;
    cout << "  Account: " << account_number      << endl;
    cout << "********************************" << endl;

    try {

        ifstream file("transactions.dat", ios::binary);

        if (file.is_open() == false) {
            throw runtime_error("Transaction file could not be opened.");
        }

        Transaction t;
        int count = 0;

        while (file.read((char*)&t, sizeof(Transaction))) {

            if (account_number == t.account_number) {
                count++;
                cout << "\n--- Transaction " << count << " ---" << endl;
                cout << "Date    : " << t.date_time      << endl;
                cout << "Type    : " << t.type           << endl;
                cout << "Amount  : R" << t.amount        << endl;
                cout << "Balance : R" << t.balance_after << endl;
                cout << "Details : " << t.description    << endl;
            }
        }

        file.close();

        if (count == 0) {
            cout << "No transactions found for this account." << endl;
        } else {
            cout << "\nTotal transactions: " << count << endl;
        }

    } catch (runtime_error& e) {
        cout << "Statement error: " << e.what() << endl;
    }
}

// TELLER ASSISTED TRANSACTION
void teller_process_transaction(Teller current_teller, Customer customers[], int count) {

    cout << "\n***********************" << endl;
    cout << "  PROCESS TRANSACTION  " << endl;
    cout << "  Branch: " << current_teller.branch_code << endl;
    cout << "***********************" << endl;

    string account_number;
    cout << "Enter Customer Account Number: ";
    cin >> account_number;

    try {

        int customer_index = find_customer_by_account(customers, count, account_number);

        if (customer_index == -1) {
            throw runtime_error("Account not found: " + account_number);
        }

        if (string(customers[customer_index].branch_code) != string(current_teller.branch_code)) {
            throw runtime_error("Account belongs to branch " +
                string(customers[customer_index].branch_code) +
                ". You can only process for branch " +
                string(current_teller.branch_code));
        }

        if (customers[customer_index].is_locked == true) {
            throw runtime_error("Account is temporarily locked.");
        }

        cout << "\nCustomer Found:" << endl;
        cout << "Name   : " << customers[customer_index].full_name      << endl;
        cout << "Account: " << customers[customer_index].account_number << endl;
        cout << "Type   : " << customers[customer_index].account_type   << endl;
        cout << "Balance: R" << customers[customer_index].balance       << endl;

        bool pin_ok = verify_customer_pin(customers, count, customer_index);

        if (pin_ok == false) {
            throw runtime_error("Transaction cancelled. PIN verification failed.");
        }

        int trans_choice = 0;

        cout << "\n--- SELECT TRANSACTION ---" << endl;
        cout << "1. Cash Deposit"      << endl;
        cout << "2. Cash Withdrawal"   << endl;
        cout << "3. Fund Transfer"     << endl;
        cout << "4. Account Statement" << endl;
        cout << "Enter choice: ";
        cin >> trans_choice;

        if (trans_choice == 1) {
            do_deposit(customers, count, customer_index);
        } else if (trans_choice == 2) {
            do_withdrawal(customers, count, customer_index);
        } else if (trans_choice == 3) {
            do_transfer(customers, count, customer_index);
        } else if (trans_choice == 4) {
            show_account_statement(string(customers[customer_index].account_number));
        } else {
            throw invalid_argument("Invalid transaction choice.");
        }

    } catch (exception& e) {
        cout << "Transaction error: " << e.what() << endl;
    }
}

// REGISTER NEW CUSTOMER (1.2.1)
void register_customer(Teller current_teller, Customer customers[], int& customer_count,
                       Branch branches[], int branch_count) {

    cout << "\n***********************" << endl;
    cout << "   REGISTER CUSTOMER   " << endl;
    cout << "   Branch: " << current_teller.branch_code << endl;
    cout << "***********************" << endl;

    Customer new_customer;

    string full_name;
    cout << "\nEnter Full Name (First and Surname): ";
    cin.ignore();
    getline(cin, full_name);

    if (full_name.length() < 2) {
        cout << "Invalid name. Registration cancelled." << endl;
        return;
    }
    strcpy(new_customer.full_name, full_name.c_str());

    string id_number;
    cout << "Enter SA ID Number (13 digits): ";
    cin >> id_number;

    if (validate_id_number(id_number) == false) {
        cout << "Invalid ID number. Must be exactly 13 digits." << endl;
        cout << "Registration cancelled." << endl;
        return;
    }
    strcpy(new_customer.id_number, id_number.c_str());

    string contact;
    cout << "Enter Contact Number (10 digits): ";
    cin >> contact;

    if (validate_contact_number(contact) == false) {
        cout << "Invalid contact number. Must be exactly 10 digits." << endl;
        cout << "Registration cancelled." << endl;
        return;
    }
    strcpy(new_customer.contact_number, contact.c_str());

    string email;
    cout << "Enter Email Address: ";
    cin >> email;

    if (validate_email(email) == false) {
        cout << "Invalid email. Must contain @ and a domain." << endl;
        cout << "Registration cancelled." << endl;
        return;
    }
    strcpy(new_customer.email, email.c_str());

    string address;
    cout << "Enter Physical Address: ";
    cin.ignore();
    getline(cin, address);

    if (address.length() < 5) {
        cout << "Invalid address. Registration cancelled." << endl;
        return;
    }
    strcpy(new_customer.physical_address, address.c_str());

    string dob;
    cout << "Enter Date of Birth (DD/MM/YYYY): ";
    cin >> dob;

    if (validate_date(dob) == false) {
        cout << "Invalid date format. Must be DD/MM/YYYY." << endl;
        cout << "Registration cancelled." << endl;
        return;
    }
    strcpy(new_customer.date_of_birth, dob.c_str());

    cout << "\nSelect Account Type:" << endl;
    cout << "1. Savings       (Min: R100,   Interest: 3.5%)" << endl;
    cout << "2. Cheque        (Min: R500,   Interest: 1.5%)" << endl;
    cout << "3. Fixed Deposit (Min: R1000,  Interest: 7.5%)" << endl;
    cout << "4. Student       (Min: R50,    Interest: 2.0%)" << endl;
    cout << "Enter choice (1-4): ";

    int type_choice;
    cin >> type_choice;

    string account_type_name;

    if (type_choice == 1) {
        account_type_name = "Savings";
    } else if (type_choice == 2) {
        account_type_name = "Cheque";
    } else if (type_choice == 3) {
        account_type_name = "Fixed Deposit";
    } else if (type_choice == 4) {
        account_type_name = "Student";
    } else {
        cout << "Invalid account type. Registration cancelled." << endl;
        return;
    }

    strcpy(new_customer.account_type, account_type_name.c_str());

    Account* acc       = create_account(account_type_name);
    double min_deposit = acc->minimum_deposit;
    delete acc;

    double initial_deposit;
    cout << "Enter Initial Deposit (minimum R" << min_deposit << "): R";
    cin >> initial_deposit;

    try {
        validate_amount(initial_deposit);

        if (initial_deposit < min_deposit) {
            throw invalid_argument("Deposit too low. Minimum for " +
                account_type_name + " is R" + to_string(min_deposit));
        }

    } catch (exception& e) {
        cout << "Registration error: " << e.what() << endl;
        cout << "Registration cancelled." << endl;
        return;
    }

    new_customer.balance = initial_deposit;

    strcpy(new_customer.branch_code, current_teller.branch_code);

    string acc_num = generate_account_number(current_teller.branch_code, customer_count);
    strcpy(new_customer.account_number, acc_num.c_str());

    string raw_pin = generate_pin();
    string enc_pin = encrypt_password(raw_pin);
    strcpy(new_customer.encrypted_pin, enc_pin.c_str());

    new_customer.is_locked = false;

    save_customer_to_file(new_customer);
    customers[customer_count] = new_customer;
    customer_count++;

    update_branch_stats(branches, branch_count,
                        string(current_teller.branch_code), initial_deposit);

    Transaction t;
    strcpy(t.account_number, new_customer.account_number);
    strcpy(t.type, "Deposit");
    t.amount        = initial_deposit;
    t.balance_after = initial_deposit;
    string dt = get_current_datetime();
    strcpy(t.date_time, dt.c_str());
    strcpy(t.description, "Initial deposit on account opening");
    save_transaction_to_file(t);

    cout << "\n********************************" << endl;
    cout << "   REGISTRATION SUCCESSFUL!     " << endl;
    cout << "********************************" << endl;
    cout << "  Name      : " << new_customer.full_name      << endl;
    cout << "  Account   : " << new_customer.account_number << endl;
    cout << "  Type      : " << new_customer.account_type   << endl;
    cout << "  Branch    : " << new_customer.branch_code    << endl;
    cout << "  Balance   : R" << new_customer.balance       << endl;
    cout << "  PIN       : " << raw_pin << " (shown once only!)" << endl;
    cout << "********************************" << endl;
}

// VIEW CUSTOMER DETAILS (TELLER)
void view_customer_details(Teller current_teller, Customer customers[], int customer_count) {

    cout << "\n***********************" << endl;
    cout << "  VIEW CUSTOMER DETAILS" << endl;
    cout << "  Branch: " << current_teller.branch_code << endl;
    cout << "***********************" << endl;

    int found = 0;

    for (int i = 0; i < customer_count; i++) {

        if (string(customers[i].branch_code) == string(current_teller.branch_code)) {

            found++;

            Account* acc = create_account(string(customers[i].account_type));
            acc->balance = customers[i].balance;

            cout << "\n--- Customer " << found << " ---"        << endl;
            cout << "Name      : " << customers[i].full_name        << endl;
            cout << "Account   : " << customers[i].account_number   << endl;
            cout << "ID Number : " << customers[i].id_number        << endl;
            cout << "Contact   : " << customers[i].contact_number   << endl;
            cout << "Email     : " << customers[i].email            << endl;
            cout << "Address   : " << customers[i].physical_address << endl;
            cout << "DOB       : " << customers[i].date_of_birth    << endl;
            cout << "Locked    : " << (customers[i].is_locked ? "Yes" : "No") << endl;

            acc->display_account_info();

            delete acc;
        }
    }

    if (found == 0) {
        cout << "No customers found for branch " << current_teller.branch_code << endl;
    } else {
        cout << "\nTotal customers in branch: " << found << endl;
    }
}
// CHANGE PIN
void change_pin(Customer customers[], int count, int customer_index) {

    string old_pin;
    string new_pin;
    string confirm_pin;

    cout << "\n--- CHANGE PIN ---" << endl;
    cout << "Enter your current PIN: ";
    cin >> old_pin;

    if (encrypt_password(old_pin) != customers[customer_index].encrypted_pin) {
        cout << "Incorrect PIN. Cannot change PIN." << endl;
        return;
    }

    cout << "Enter new PIN (5 digits): ";
    cin >> new_pin;

    try {
        validate_pin_format(new_pin);
    } catch (exception& e) {
        cout << "PIN change cancelled." << endl;
        return;
    }

    cout << "Confirm new PIN: ";
    cin >> confirm_pin;

    if (new_pin != confirm_pin) {
        cout << "PINs do not match. PIN not changed." << endl;
        return;
    }

    string encrypted_new_pin = encrypt_password(new_pin);
    strcpy(customers[customer_index].encrypted_pin, encrypted_new_pin.c_str());
    update_customers_in_file(customers, count);

    cout << "PIN changed successfully!" << endl;
}

// 1.5.1 - INTEREST CALCULATION AND APPLICATION

bool is_eligible_for_interest(Customer customer) {

    string acc_type = string(customer.account_type);

    if (acc_type == "Fixed Deposit") {
        return true;
    }

    if (customer.balance > 0 && customer.is_locked == false) {
        return true;
    }

    return false;
}

double calculate_interest_for_customer(Customer customer) {

    Account* acc = create_account(string(customer.account_type));
    acc->balance = customer.balance;

    double interest = acc->calculate_interest();

    delete acc;

    return interest;
}

void apply_interest_to_all_accounts(Customer customers[], int count,
                                    Branch branches[], int branch_count) {

    cout << "\n**********************************" << endl;
    cout << "       APPLYING INTEREST          " << endl;
    cout << "**********************************" << endl;

    int applied_count          = 0;
    int skipped_count          = 0;
    double total_interest_paid = 0.0;

    for (int i = 0; i < count; i++) {

        if (is_eligible_for_interest(customers[i]) == true) {

            double interest = calculate_interest_for_customer(customers[i]);

            if (interest > 0) {

                double old_balance = customers[i].balance;

                customers[i].balance += interest;

                Transaction t;
                strcpy(t.account_number, customers[i].account_number);
                strcpy(t.type, "Interest");
                t.amount        = interest;
                t.balance_after = customers[i].balance;
                string dt = get_current_datetime();
                strcpy(t.date_time, dt.c_str());
                string acc_type = string(customers[i].account_type);
                string desc = "Interest applied - " + acc_type + " account";
                strcpy(t.description, desc.c_str());
                save_transaction_to_file(t);

                cout << "\nAccount : " << customers[i].account_number << endl;
                cout << "Name    : " << customers[i].full_name        << endl;
                cout << "Type    : " << customers[i].account_type     << endl;
                cout << "Before  : R" << old_balance                  << endl;
                cout << "Interest: R" << interest                     << endl;
                cout << "After   : R" << customers[i].balance         << endl;

                applied_count++;
                total_interest_paid += interest;

                int branch_index = find_branch(branches, branch_count,
                                               string(customers[i].branch_code));
                if (branch_index != -1) {
                    branches[branch_index].total_balance += interest;
                }
            }

        } else {
            skipped_count++;
        }
    }

    update_customers_in_file(customers, count);
    save_branches_to_file(branches, branch_count);

    cout << "\n--- INTEREST SUMMARY ---"         << endl;
    cout << "Accounts updated : " << applied_count        << endl;
    cout << "Accounts skipped : " << skipped_count        << endl;
    cout << "Total paid out   : R" << total_interest_paid << endl;

    if (applied_count == 0) {
        cout << "No eligible accounts found." << endl;
    }
}

void preview_interest(Customer customers[], int count) {

    cout << "\n********************************" << endl;
    cout << "   INTEREST PREVIEW             " << endl;
    cout << "   (no changes applied)         " << endl;
    cout << "********************************" << endl;

    double total_projected = 0.0;
    int eligible_count     = 0;

    for (int i = 0; i < count; i++) {

        if (is_eligible_for_interest(customers[i]) == true) {

            double interest = calculate_interest_for_customer(customers[i]);

            if (interest > 0) {
                eligible_count++;
                total_projected += interest;

                cout << "\nAccount : " << customers[i].account_number << endl;
                cout << "Name    : " << customers[i].full_name        << endl;
                cout << "Type    : " << customers[i].account_type     << endl;
                cout << "Balance : R" << customers[i].balance         << endl;
                cout << "Interest: R" << interest << " (projected)"   << endl;
            }
        }
    }

    cout << "\n--- PREVIEW SUMMARY ---"         << endl;
    cout << "Eligible accounts : " << eligible_count   << endl;
    cout << "Total projected   : R" << total_projected << endl;
}

// SECTION 5.2 - CUSTOMER SEARCH AND FILTERING

void display_customer_result(Customer c, int result_number) {

    cout << "\n--- Result " << result_number << " ---" << endl;
    cout << "Name    : " << c.full_name      << endl;
    cout << "Account : " << c.account_number << endl;
    cout << "Type    : " << c.account_type   << endl;
    cout << "Branch  : " << c.branch_code    << endl;
    cout << "Balance : R" << c.balance       << endl;
    cout << "Locked  : " << (c.is_locked ? "Yes" : "No") << endl;
}

void linear_search_by_name(Customer customers[], int count) {

    cout << "\n--- SEARCH BY NAME ---" << endl;
    cout << "Enter name to search: ";
    cin.ignore();

    string search_term;
    getline(cin, search_term);

    string lower_search = search_term;
    for (int i = 0; i < lower_search.length(); i++) {
        lower_search[i] = tolower(lower_search[i]);
    }

    int results_found = 0;

    cout << "\nSearching for: \"" << search_term << "\"" << endl;
    cout << "********************************" << endl;

    for (int i = 0; i < count; i++) {

        string customer_name = string(customers[i].full_name);
        string lower_name    = customer_name;

        for (int j = 0; j < lower_name.length(); j++) {
            lower_name[j] = tolower(lower_name[j]);
        }

        if (lower_name.find(lower_search) != string::npos) {
            results_found++;
            display_customer_result(customers[i], results_found);
        }
    }

    if (results_found == 0) {
        cout << "No customers found with name containing: " << search_term << endl;
    } else {
        cout << "\nTotal results found: " << results_found << endl;
    }
}

void sort_customers_by_account(Customer customers[], int count) {

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (string(customers[j].account_number) > string(customers[j + 1].account_number)) {
                Customer temp    = customers[j];
                customers[j]     = customers[j + 1];
                customers[j + 1] = temp;
            }
        }
    }
}

void binary_search_by_account(Customer customers[], int count) {

    cout << "\n--- SEARCH BY ACCOUNT NUMBER ---" << endl;
    cout << "Enter account number: ";

    string search_account;
    cin >> search_account;

    cout << "\nSearching for: " << search_account << endl;
    cout << "********************************" << endl;

    sort_customers_by_account(customers, count);

    int left   = 0;
    int right  = count - 1;
    int result = -1;

    while (left <= right) {

        int mid = (left + right) / 2;

        if (search_account == customers[mid].account_number) {
            result = mid;
            break;
        } else if (search_account < customers[mid].account_number) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    if (result == -1) {
        cout << "Account not found: " << search_account << endl;
    } else {
        cout << "Account found!" << endl;
        display_customer_result(customers[result], 1);
    }
}

void filter_by_account_type(Customer customers[], int count) {

    cout << "\n--- FILTER BY ACCOUNT TYPE ---" << endl;
    cout << "1. Savings"       << endl;
    cout << "2. Cheque"        << endl;
    cout << "3. Fixed Deposit" << endl;
    cout << "4. Student"       << endl;
    cout << "Enter choice: ";

    int type_choice;
    cin >> type_choice;

    string filter_type;

    if (type_choice == 1) {
        filter_type = "Savings";
    } else if (type_choice == 2) {
        filter_type = "Cheque";
    } else if (type_choice == 3) {
        filter_type = "Fixed Deposit";
    } else if (type_choice == 4) {
        filter_type = "Student";
    } else {
        cout << "Invalid choice." << endl;
        return;
    }

    cout << "\nShowing all " << filter_type << " accounts:" << endl;
    cout << "********************************" << endl;

    int results_found = 0;

    for (int i = 0; i < count; i++) {
        if (string(customers[i].account_type) == filter_type) {
            results_found++;
            display_customer_result(customers[i], results_found);
        }
    }

    if (results_found == 0) {
        cout << "No " << filter_type << " accounts found." << endl;
    } else {
        cout << "\nTotal " << filter_type << " accounts: " << results_found << endl;
    }
}

void filter_by_branch(Customer customers[], int count) {

    cout << "\n--- FILTER BY BRANCH ---" << endl;
    cout << "1. PTA001 - Pretoria"       << endl;
    cout << "2. JHB002 - Johannesburg"   << endl;
    cout << "3. CPT003 - Cape Town"      << endl;
    cout << "Enter choice: ";

    int branch_choice;
    cin >> branch_choice;

    string filter_branch;

    if (branch_choice == 1) {
        filter_branch = "PTA001";
    } else if (branch_choice == 2) {
        filter_branch = "JHB002";
    } else if (branch_choice == 3) {
        filter_branch = "CPT003";
    } else {
        cout << "Invalid choice." << endl;
        return;
    }

    cout << "\nShowing all customers in branch " << filter_branch << ":" << endl;
    cout << "********************************" << endl;

    int results_found = 0;

    for (int i = 0; i < count; i++) {
        if (string(customers[i].branch_code) == filter_branch) {
            results_found++;
            display_customer_result(customers[i], results_found);
        }
    }

    if (results_found == 0) {
        cout << "No customers found in branch " << filter_branch << endl;
    } else {
        cout << "\nTotal customers in branch " << filter_branch << ": " << results_found << endl;
    }
}

void filter_by_status(Customer customers[], int count) {

    cout << "\n--- FILTER BY ACCOUNT STATUS ---" << endl;
    cout << "1. Show locked accounts"            << endl;
    cout << "2. Show active accounts"            << endl;
    cout << "Enter choice: ";

    int status_choice;
    cin >> status_choice;

    if (status_choice != 1 && status_choice != 2) {
        cout << "Invalid choice." << endl;
        return;
    }

    bool show_locked = (status_choice == 1);

    if (show_locked) {
        cout << "\nShowing all LOCKED accounts:" << endl;
    } else {
        cout << "\nShowing all ACTIVE accounts:" << endl;
    }

    cout << "********************************" << endl;

    int results_found = 0;

    for (int i = 0; i < count; i++) {
        if (customers[i].is_locked == show_locked) {
            results_found++;
            display_customer_result(customers[i], results_found);
        }
    }

    if (results_found == 0) {
        if (show_locked) {
            cout << "No locked accounts found." << endl;
        } else {
            cout << "No active accounts found." << endl;
        }
    } else {
        cout << "\nTotal results: " << results_found << endl;
    }
}

void show_search_menu(Customer customers[], int count) {

    int choice = 0;

    while (choice != 6) {

        cout << "\n***********************"              << endl;
        cout << "   CUSTOMER SEARCH     "              << endl;
        cout << "***********************"              << endl;
        cout << "1. Search by name (linear search)"   << endl;
        cout << "2. Search by account (binary search)" << endl;
        cout << "3. Filter by account type"            << endl;
        cout << "4. Filter by branch"                  << endl;
        cout << "5. Filter by account status"          << endl;
        cout << "6. Back to teller menu"               << endl;
        cout << "-----------------------"              << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            linear_search_by_name(customers, count);
        } else if (choice == 2) {
            binary_search_by_account(customers, count);
        } else if (choice == 3) {
            filter_by_account_type(customers, count);
        } else if (choice == 4) {
            filter_by_branch(customers, count);
        } else if (choice == 5) {
            filter_by_status(customers, count);
        } else if (choice == 6) {
            cout << "Returning to teller menu." << endl;
            break;
        } else {
            cout << "Invalid choice. Please enter 1 to 6." << endl;
        }
    }
}

// 1.6.1 - MANAGEMENT REPORTS

void daily_transaction_report(string branch_code) {

    cout << "\n********************************" << endl;
    cout << "   DAILY TRANSACTION REPORT     " << endl;
    cout << "   Branch : " << branch_code       << endl;
    cout << "   Date   : " << get_today_date()  << endl;
    cout << "********************************" << endl;

    ifstream file("transactions.dat", ios::binary);

    if (file.is_open() == false) {
        cout << "No transaction data found." << endl;
        return;
    }

    Transaction t;
    int total_count        = 0;
    int deposit_count      = 0;
    int withdrawal_count   = 0;
    int transfer_count     = 0;
    int interest_count     = 0;
    double total_deposited = 0.0;
    double total_withdrawn = 0.0;
    double total_interest  = 0.0;

    string today = get_today_date();

    while (file.read((char*)&t, sizeof(Transaction))) {

        string trans_date = string(t.date_time);

        if (trans_date.substr(0, 10) == today) {

            total_count++;

            cout << "\n--- Transaction " << total_count << " ---" << endl;
            cout << "Account : " << t.account_number << endl;
            cout << "Type    : " << t.type           << endl;
            cout << "Amount  : R" << t.amount        << endl;
            cout << "Balance : R" << t.balance_after << endl;
            cout << "Time    : " << t.date_time      << endl;
            cout << "Details : " << t.description    << endl;

            if (string(t.type) == "Deposit") {
                deposit_count++;
                total_deposited += t.amount;
            } else if (string(t.type) == "Withdrawal") {
                withdrawal_count++;
                total_withdrawn += t.amount;
            } else if (string(t.type) == "Transfer Out" ||
                       string(t.type) == "Transfer In") {
                transfer_count++;
            } else if (string(t.type) == "Interest") {
                interest_count++;
                total_interest += t.amount;
            }
        }
    }

    file.close();

    cout << "\n--- DAILY SUMMARY ---"           << endl;
    cout << "Total transactions : " << total_count      << endl;
    cout << "Deposits           : " << deposit_count    << " (R" << total_deposited << ")" << endl;
    cout << "Withdrawals        : " << withdrawal_count << " (R" << total_withdrawn << ")" << endl;
    cout << "Transfers          : " << transfer_count   << endl;
    cout << "Interest payments  : " << interest_count   << " (R" << total_interest  << ")" << endl;

    if (total_count == 0) {
        cout << "No transactions recorded today." << endl;
    }
}

void customer_account_summary(string branch_code, Customer customers[], int customer_count) {

    cout << "\n********************************" << endl;
    cout << "   CUSTOMER ACCOUNT SUMMARY     " << endl;
    cout << "   Branch : " << branch_code       << endl;
    cout << "********************************" << endl;

    int savings_count    = 0;
    int cheque_count     = 0;
    int fixed_count      = 0;
    int student_count    = 0;
    double savings_total = 0.0;
    double cheque_total  = 0.0;
    double fixed_total   = 0.0;
    double student_total = 0.0;
    int locked_count     = 0;
    int total_count      = 0;
    double grand_total   = 0.0;

    for (int i = 0; i < customer_count; i++) {

        if (string(customers[i].branch_code) == branch_code) {

            total_count++;
            grand_total += customers[i].balance;

            if (customers[i].is_locked == true) {
                locked_count++;
            }

            string acc_type = string(customers[i].account_type);

            if (acc_type == "Savings") {
                savings_count++;
                savings_total += customers[i].balance;
            } else if (acc_type == "Cheque") {
                cheque_count++;
                cheque_total += customers[i].balance;
            } else if (acc_type == "Fixed Deposit") {
                fixed_count++;
                fixed_total += customers[i].balance;
            } else if (acc_type == "Student") {
                student_count++;
                student_total += customers[i].balance;
            }
        }
    }

    cout << "\n--- BY ACCOUNT TYPE ---" << endl;
    cout << "Savings Accounts  : " << savings_count << " accounts | R" << savings_total << endl;
    cout << "Cheque Accounts   : " << cheque_count  << " accounts | R" << cheque_total  << endl;
    cout << "Fixed Deposit     : " << fixed_count   << " accounts | R" << fixed_total   << endl;
    cout << "Student Accounts  : " << student_count << " accounts | R" << student_total << endl;

    cout << "\n--- BRANCH TOTALS ---" << endl;
    cout << "Total customers   : " << total_count  << endl;
    cout << "Locked accounts   : " << locked_count << endl;
    cout << "Active accounts   : " << (total_count - locked_count) << endl;
    cout << "Total funds held  : R" << grand_total << endl;

    if (total_count > 0) {
        double avg = grand_total / total_count;
        cout << "Average balance   : R" << avg << endl;
    }
}

void branch_performance_report(Branch branches[], int branch_count,
                                Customer customers[], int customer_count) {

    cout << "\n********************************" << endl;
    cout << "   BRANCH PERFORMANCE REPORT    " << endl;
    cout << "   Generated: " << get_today_date() << endl;
    cout << "********************************" << endl;

    if (branch_count == 0) {
        cout << "No branches found." << endl;
        return;
    }

    int    top_customers_index = 0;
    int    top_balance_index   = 0;
    double top_avg             = 0.0;
    int    top_avg_index       = 0;

    for (int i = 0; i < branch_count; i++) {

        double avg_balance = 0.0;

        if (branches[i].total_customers > 0) {
            avg_balance = branches[i].total_balance / branches[i].total_customers;
        }

        int locked = 0;
        for (int j = 0; j < customer_count; j++) {
            if (string(customers[j].branch_code) == string(branches[i].branch_code)) {
                if (customers[j].is_locked == true) {
                    locked++;
                }
            }
        }

        cout << "\n--- " << branches[i].branch_name << " ---" << endl;
        cout << "Code         : " << branches[i].branch_code     << endl;
        cout << "City         : " << branches[i].city            << endl;
        cout << "Manager      : " << branches[i].manager_name    << endl;
        cout << "Customers    : " << branches[i].total_customers  << endl;
        cout << "Locked Accs  : " << locked                      << endl;
        cout << "Active Accs  : " << (branches[i].total_customers - locked) << endl;
        cout << "Total Funds  : R" << branches[i].total_balance  << endl;
        cout << "Avg Balance  : R" << avg_balance                << endl;

        if (branches[i].total_customers > branches[top_customers_index].total_customers) {
            top_customers_index = i;
        }

        if (branches[i].total_balance > branches[top_balance_index].total_balance) {
            top_balance_index = i;
        }

        if (avg_balance > top_avg) {
            top_avg       = avg_balance;
            top_avg_index = i;
        }
    }

    cout << "\n--- PERFORMANCE RANKINGS ---" << endl;
    cout << "Most Customers  : " << branches[top_customers_index].branch_name;
    cout << " (" << branches[top_customers_index].total_customers << " customers)" << endl;
    cout << "Highest Funds   : " << branches[top_balance_index].branch_name;
    cout << " (R" << branches[top_balance_index].total_balance << ")" << endl;
    cout << "Best Avg Balance: " << branches[top_avg_index].branch_name;
    cout << " (R" << top_avg << " per customer)" << endl;

    int total_customers = 0;
    double total_funds  = 0.0;

    for (int i = 0; i < branch_count; i++) {
        total_customers += branches[i].total_customers;
        total_funds     += branches[i].total_balance;
    }

    cout << "\n--- SYSTEM TOTALS ---"          << endl;
    cout << "Total branches  : " << branch_count    << endl;
    cout << "Total customers : " << total_customers << endl;
    cout << "Total funds     : R" << total_funds    << endl;
}

void show_reports_menu(Teller current_teller, Customer customers[], int customer_count,
                       Branch branches[], int branch_count) {

    int choice = 0;

    while (choice != 4) {

        cout << "\n***********************"          << endl;
        cout << "   MANAGEMENT REPORTS  "          << endl;
        cout << "   Branch: " << current_teller.branch_code << endl;
        cout << "***********************"          << endl;
        cout << "1. Daily Transaction Report"      << endl;
        cout << "2. Customer Account Summary"      << endl;
        cout << "3. Branch Performance Report"     << endl;
        cout << "4. Back to teller menu"           << endl;
        cout << "-----------------------"          << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            daily_transaction_report(string(current_teller.branch_code));
        } else if (choice == 2) {
            customer_account_summary(string(current_teller.branch_code),
                                     customers, customer_count);
        } else if (choice == 3) {
            branch_performance_report(branches, branch_count,
                                      customers, customer_count);
        } else if (choice == 4) {
            cout << "Returning to teller menu." << endl;
        } else {
            cout << "Invalid choice. Please enter 1 to 4." << endl;
        }
    }
}

/*
1.7.1 - FILE HANDLING REQUIREMENTS

All binary .dat files already implemented:
- customers.dat    (customer accounts)
- transactions.dat (transaction history)
- branches.dat     (branch information)
- tellers.dat      (teller credentials)

Additions for 1.7.1:
- system_config.txt (system settings)
- Backup all .dat files to .bak files
- Recover from .bak files
- Export customers and transactions to CSV
- Export summary report to .txt




SYSTEM CONFIG FILE (system_config.txt)
Stores basic system settings as text
Settings: bank name, max customers, version




CREATE system_config.txt WITH DEFAULT SETTINGS
Only runs once if the file does not exist
*/

void setup_system_config() {

    // check if file already exists
    ifstream check("system_config.txt");
    if (check.is_open()) {
        check.close();
        return;
    }

    // create the file with default settings
    // ofstream without ios::binary writes plain text
    ofstream file("system_config.txt");

    if (file.is_open()) {
        file << "bank_name=Standard Bank" << endl;
        file << "max_customers=100" << endl;
        file << "max_tellers=10" << endl;
        file << "max_branches=10" << endl;
        file << "system_version=1.0" << endl;
        file << "created=" << get_current_datetime() << endl;
        file.close();
        cout << "system_config.txt created." << endl;
    } else {
        cout << "Error: Could not create system_config.txt" << endl;
    }
}

// READ AND DISPLAY system_config.txt
// Reads the settings file line by line and prints each setting to the screen
void show_system_config() {

    cout << "\n--- SYSTEM CONFIGURATION ---" << endl;

    ifstream file("system_config.txt");

    if (file.is_open() == false) {
        cout << "system_config.txt not found." << endl;
        return;
    }

    string line;

    // read line by line until end of file
    while (getline(file, line)) {
        cout << line << endl;
    }

    file.close();
}

/*
BACKUP FUNCTIONS
Copies each .dat file to a .bak file in which those .bak files are the backup copies just in case if the data is corrupted the .bak can be used 
to restore to the last good state


BACKUP ONE FILE
Reads source file byte by byte and writes to backup
Returns true if backup succeeded
*/

bool backup_file(string source_name, string backup_name) {

    // open the source file for reading in binary mode
    ifstream source(source_name, ios::binary);

    if (source.is_open() == false) {
        cout << "Could not open " << source_name << " for backup." << endl;
        return false;
    }

    // open the backup file for writing in binary mode
    ofstream backup(backup_name, ios::binary);

    if (backup.is_open() == false) {
        cout << "Could not create " << backup_name << endl;
        source.close();
        return false;
    }

    // copy all bytes from source to backup
    // rdbuf() copies the entire file buffer at once
    backup << source.rdbuf();

    source.close();
    backup.close();

    return true;
}

// BACKUP ALL FILES
// Creates .bak copy of every important file that is called from the admin menu
void backup_all_files() {

    cout << "\n--- CREATING BACKUPS ---" << endl;

    int success_count = 0;

    // backup each file and count successes
    if (backup_file("customers.dat",    "customers.bak")) {
        cout << "customers.dat    -> customers.bak    OK" << endl;
        success_count++;
    }

    if (backup_file("transactions.dat", "transactions.bak")) {
        cout << "transactions.dat -> transactions.bak OK" << endl;
        success_count++;
    }

    if (backup_file("branches.dat",     "branches.bak")) {
        cout << "branches.dat     -> branches.bak     OK" << endl;
        success_count++;
    }

    if (backup_file("tellers.dat",      "tellers.bak")) {
        cout << "tellers.dat      -> tellers.bak      OK" << endl;
        success_count++;
    }

    if (backup_file("system_config.txt", "system_config.bak")) {
        cout << "system_config.txt -> system_config.bak OK" << endl;
        success_count++;
    }

    cout << "\nBackup complete: " << success_count << "/5 files backed up." << endl;
    cout << "Backup time: " << get_current_datetime() << endl;
}

/*
RECOVERY FUNCTIONS
Restores .dat files from .bak backups as this is used when a data file becomes corrupted


RECOVER ALL FILES FROM BACKUP
Copies each .bak file back to the .dat file
It is used when something goes wrong with the data
*/

void recover_from_backup() {

    cout << "\n--- RECOVERING FROM BACKUP ---" << endl;
    cout << "This will replace current data with backup data." << endl;
    cout << "Are you sure?" << endl;
    cout << "1. Yes - Restore from backup" << endl;
    cout << "2. No  - Cancel"              << endl;
    cout << "Enter choice: ";

    int confirm;
    cin >> confirm;

    if (confirm != 1) {
        cout << "Recovery cancelled." << endl;
        return;
    }

    int success_count = 0;

    // restore each file from its backup
    if (backup_file("customers.bak",     "customers.dat")) {
        cout << "customers.bak     -> customers.dat     OK" << endl;
        success_count++;
    } else {
        cout << "customers.bak not found - skipping." << endl;
    }

    if (backup_file("transactions.bak",  "transactions.dat")) {
        cout << "transactions.bak  -> transactions.dat  OK" << endl;
        success_count++;
    } else {
        cout << "transactions.bak not found - skipping." << endl;
    }

    if (backup_file("branches.bak",      "branches.dat")) {
        cout << "branches.bak      -> branches.dat      OK" << endl;
        success_count++;
    } else {
        cout << "branches.bak not found - skipping." << endl;
    }

    if (backup_file("tellers.bak",       "tellers.dat")) {
        cout << "tellers.bak       -> tellers.dat       OK" << endl;
        success_count++;
    } else {
        cout << "tellers.bak not found - skipping." << endl;
    }

    cout << "\nRecovery complete: " << success_count << " file(s) restored." << endl;
    cout << "Please restart the program to load the restored data." << endl;
}

/*
CSV EXPORT FUNCTIONS
CSV = Comma Separated Values
It can be opened in Excel or Google Sheets as each line is one record and each field is separated by a comma


EXPORT CUSTOMERS TO CSV
Creates customers_export.csv
One row per customer with all fields
*/

void export_customers_to_csv(Customer customers[], int count) {

    ofstream file("customers_export.csv");

    if (file.is_open() == false) {
        cout << "Error: Could not create customers_export.csv" << endl;
        return;
    }

    // write the header row first
    // these become the column names in Excel
    file << "Account Number,Full Name,ID Number,Contact,Email,";
    file << "Address,Date of Birth,Account Type,Branch,Balance,Locked" << endl;

    // write one row per customer
    for (int i = 0; i < count; i++) {

        file << customers[i].account_number  << ",";
        file << customers[i].full_name       << ",";
        file << customers[i].id_number       << ",";
        file << customers[i].contact_number  << ",";
        file << customers[i].email           << ",";
        file << customers[i].physical_address << ",";
        file << customers[i].date_of_birth   << ",";
        file << customers[i].account_type    << ",";
        file << customers[i].branch_code     << ",";
        file << customers[i].balance         << ",";
        file << (customers[i].is_locked ? "Yes" : "No") << endl;
    }

    file.close();

    cout << "Customers exported to customers_export.csv (" << count << " records)" << endl;
}

// EXPORT TRANSACTIONS TO CSV
// Creates transactions_export.csv
// One row per transaction with all fields
void export_transactions_to_csv() {

    ifstream in_file("transactions.dat", ios::binary);

    if (in_file.is_open() == false) {
        cout << "No transactions.dat found to export." << endl;
        return;
    }

    ofstream out_file("transactions_export.csv");

    if (out_file.is_open() == false) {
        cout << "Error: Could not create transactions_export.csv" << endl;
        in_file.close();
        return;
    }

    // write the header row
    out_file << "Account Number,Type,Amount,Balance After,Date Time,Description" << endl;

    Transaction t;
    int count = 0;

    // read each transaction and write to CSV
    while (in_file.read((char*)&t, sizeof(Transaction))) {
        count++;

        out_file << t.account_number << ",";
        out_file << t.type           << ",";
        out_file << t.amount         << ",";
        out_file << t.balance_after  << ",";
        out_file << t.date_time      << ",";
        out_file << t.description    << endl;
    }

    in_file.close();
    out_file.close();

    cout << "Transactions exported to transactions_export.csv (" << count << " records)" << endl;
}

// EXPORT SUMMARY REPORT TO TEXT FILE
// Creates summary_report.txt
// A human-readable text summary of the system
void export_summary_report(Customer customers[], int customer_count,
                            Branch branches[], int branch_count) {

    ofstream file("summary_report.txt");

    if (file.is_open() == false) {
        cout << "Error: Could not create summary_report.txt" << endl;
        return;
    }

    // write report header
    file << "****************************************" << endl;
    file << "   STANDARD BANK - SYSTEM SUMMARY       " << endl;
    file << "   Generated: " << get_current_datetime() << endl;
    file << "****************************************" << endl;

    // count totals
    int total_customers  = customer_count;
    int locked_customers = 0;
    double total_funds   = 0.0;

    for (int i = 0; i < customer_count; i++) {
        total_funds += customers[i].balance;
        if (customers[i].is_locked == true) {
            locked_customers++;
        }
    }

    file << "\n--- CUSTOMER SUMMARY ---" << endl;
    file << "Total customers  : " << total_customers  << endl;
    file << "Locked accounts  : " << locked_customers << endl;
    file << "Active accounts  : " << (total_customers - locked_customers) << endl;
    file << "Total funds      : R" << total_funds     << endl;

    // write branch summary
    file << "\n--- BRANCH SUMMARY ---" << endl;

    for (int i = 0; i < branch_count; i++) {
        file << "\nBranch: " << branches[i].branch_name << endl;
        file << "  Code      : " << branches[i].branch_code     << endl;
        file << "  City      : " << branches[i].city            << endl;
        file << "  Manager   : " << branches[i].manager_name    << endl;
        file << "  Customers : " << branches[i].total_customers  << endl;
        file << "  Total Bal : R" << branches[i].total_balance  << endl;
    }

    file << "\n========================================" << endl;
    file << "   END OF REPORT                         " << endl;
    file << "========================================" << endl;

    file.close();

    cout << "Summary report exported to summary_report.txt" << endl;
}

// FILE MANAGEMENT MENU
// Groups all 1.7.1 features together
// Accessible from main menu
void show_file_menu(Customer customers[], int customer_count,
                    Branch branches[], int branch_count) {

    int choice = 0;

    while (choice != 6) {

        cout << "\n***********************"          << endl;
        cout << "   FILE MANAGEMENT     "          << endl;
        cout << "***********************"          << endl;
        cout << "1. View system config"            << endl;
        cout << "2. Backup all files"              << endl;
        cout << "3. Recover from backup"           << endl;
        cout << "4. Export customers to CSV"       << endl;
        cout << "5. Export transactions to CSV"    << endl;
        cout << "6. Export summary report (.txt)"  << endl;
        cout << "7. Back to main menu"             << endl;
        cout << "-----------------------"          << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            // show system_config.txt settings
            show_system_config();

        } else if (choice == 2) {
            // backup all .dat files to .bak
            backup_all_files();

        } else if (choice == 3) {
            // restore .dat files from .bak
            recover_from_backup();

        } else if (choice == 4) {
            // export customers to CSV for Excel
            export_customers_to_csv(customers, customer_count);

        } else if (choice == 5) {
            // export transactions to CSV for Excel
            export_transactions_to_csv();

        } else if (choice == 6) {
            // export text summary report
            export_summary_report(customers, customer_count,
                                  branches, branch_count);

        } else if (choice == 7) {
            cout << "Returning to main menu." << endl;
            break;

        } else {
            cout << "Invalid choice. Please enter 1 to 7." << endl;
        }
    }
}

// CUSTOMER MENU
void show_customer_menu(Customer customers[], int count, int customer_index) {

    int choice = 0;

    while (choice != 5) {

        cout << "\n***********************" << endl;
        cout << "     Information       " << endl;
        cout << "Name   : " << customers[customer_index].full_name      << endl;
        cout << "Account: " << customers[customer_index].account_number << endl;
        cout << "Type   : " << customers[customer_index].account_type   << endl;
        cout << "\n    CUSTOMER MENU      " << endl;
        cout << "1. View account balance"   << endl;
        cout << "2. Perform a transaction"  << endl;
        cout << "3. View account statement" << endl;
        cout << "4. Change PIN"             << endl;
        cout << "5. Logout"                 << endl;
        cout << "-----------------------"   << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {

            Account* acc = create_account(string(customers[customer_index].account_type));
            acc->balance = customers[customer_index].balance;
            acc->display_account_info();

            double interest = acc->calculate_interest();
            cout << "Interest (yearly): R" << interest << endl;

            delete acc;

        } else if (choice == 2) {

            int trans_choice = 0;

            cout << "\n--- TRANSACTIONS ---" << endl;
            cout << "1. Cash Deposit"    << endl;
            cout << "2. Cash Withdrawal" << endl;
            cout << "3. Fund Transfer"   << endl;
            cout << "Enter choice: ";
            cin >> trans_choice;

            if (trans_choice == 1) {
                do_deposit(customers, count, customer_index);
            } else if (trans_choice == 2) {
                do_withdrawal(customers, count, customer_index);
            } else if (trans_choice == 3) {
                do_transfer(customers, count, customer_index);
            } else {
                cout << "Invalid choice." << endl;
            }

        } else if (choice == 3) {
            show_account_statement(string(customers[customer_index].account_number));

        } else if (choice == 4) {
            change_pin(customers, count, customer_index);

        } else if (choice == 5) {
            cout << "\nLogging out. Goodbye, ";
            cout << customers[customer_index].full_name << "!" << endl;

        } else {
            cout << "\nInvalid choice. Please enter 1 to 5." << endl;
        }
    }
}

// CUSTOMER LOGIN
void customer_login(Customer customers[], int count) {

    string input_account;
    string input_pin;
    int tries           = 0;
    bool logged_in      = false;
    int logged_in_index = -1;

    cout << "\n***********************" << endl;
    cout << "    CUSTOMER LOGIN     " << endl;
    cout << "***********************" << endl;

    while (tries < 3) {

        cout << "\nEnter Account Number: ";
        cin >> input_account;

        cout << "Enter PIN: ";
        cin >> input_pin;

        for (int i = 0; i < count; i++) {

            if (input_account == customers[i].account_number) {

                if (customers[i].is_locked == true) {
                    cout << "This account is temporarily locked." << endl;
                    return;
                }

                if (encrypt_password(input_pin) == customers[i].encrypted_pin) {
                    logged_in       = true;
                    logged_in_index = i;
                    break;
                }
            }
        }

        if (logged_in == true) {
            break;
        }

        tries++;
        cout << "Wrong account number or PIN!" << endl;
        cout << "Attempts remaining: " << (3 - tries) << endl;
    }

    if (logged_in == false) {
        cout << "\nToo many failed attempts." << endl;

        for (int i = 0; i < count; i++) {
            if (input_account == customers[i].account_number) {
                customers[i].is_locked = true;
                update_customers_in_file(customers, count);
                cout << "Account " << input_account << " is now temporarily locked." << endl;
                break;
            }
        }
        return;
    }

    cout << "\n***********************" << endl;
    cout << "   Login Successful!   " << endl;
    cout << "Welcome, " << customers[logged_in_index].full_name << endl;
    cout << "***********************" << endl;

    show_customer_menu(customers, count, logged_in_index);
}

// TELLER MENU
void show_teller_menu(Teller current_teller, Customer customers[], int& customer_count,
                      Branch branches[], int branch_count) {

    int choice = 0;

    while (choice != 7) {

        cout << "\n***********************"        << endl;
        cout << "     Information       "        << endl;
        cout << "Name  : " << current_teller.full_name   << endl;
        cout << "Branch: " << current_teller.branch_code << endl;
        cout << "\n      TELLER MENU      "        << endl;
        cout << "1. Register new customer"       << endl;
        cout << "2. View customer details"       << endl;
        cout << "3. Process a transaction"       << endl;
        cout << "4. Management reports"          << endl;
        cout << "5. Apply interest to accounts"  << endl;
        cout << "6. Search and filter customers" << endl;
        cout << "7. Logout"                      << endl;
        cout << "-----------------------"        << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            register_customer(current_teller, customers, customer_count,
                              branches, branch_count);

        } else if (choice == 2) {
            view_customer_details(current_teller, customers, customer_count);

        } else if (choice == 3) {
            teller_process_transaction(current_teller, customers, customer_count);

        } else if (choice == 4) {
            show_reports_menu(current_teller, customers, customer_count,
                              branches, branch_count);

        } else if (choice == 5) {

            int interest_choice = 0;

            cout << "\n--- INTEREST OPTIONS ---"        << endl;
            cout << "1. Preview interest (no changes)"  << endl;
            cout << "2. Apply interest to all accounts" << endl;
            cout << "3. Back"                           << endl;
            cout << "Enter choice: ";
            cin >> interest_choice;

            if (interest_choice == 1) {
                preview_interest(customers, customer_count);

            } else if (interest_choice == 2) {
                cout << "\nThis will add interest to ALL eligible accounts." << endl;
                cout << "Are you sure?"           << endl;
                cout << "1. Yes - Apply interest" << endl;
                cout << "2. No  - Cancel"         << endl;
                cout << "Enter choice: ";

                int confirm;
                cin >> confirm;

                if (confirm == 1) {
                    apply_interest_to_all_accounts(customers, customer_count,
                                                   branches, branch_count);
                } else {
                    cout << "Interest application cancelled." << endl;
                }

            } else {
                cout << "Returning to teller menu." << endl;
            }

        } else if (choice == 6) {
            show_search_menu(customers, customer_count);

        } else if (choice == 7) {
            cout << "\nLogging out. Goodbye, ";
            cout << current_teller.full_name << "!" << endl;

        } else {
            cout << "\nInvalid choice. Please enter 1 to 7." << endl;
        }
    }
}

// 1.4.2 - BRANCH MANAGEMENT FUNCTIONS

void view_all_branches(Branch branches[], int branch_count) {

    cout << "\n********************************" << endl;
    cout << "         ALL BRANCHES           " << endl;
    cout << "********************************" << endl;

    if (branch_count == 0) {
        cout << "No branches found." << endl;
        return;
    }

    for (int i = 0; i < branch_count; i++) {

        cout << "\n--- Branch " << (i + 1) << " ---"        << endl;
        cout << "Code     : " << branches[i].branch_code    << endl;
        cout << "Name     : " << branches[i].branch_name    << endl;
        cout << "City     : " << branches[i].city           << endl;
        cout << "Address  : " << branches[i].address        << endl;
        cout << "Phone    : " << branches[i].phone          << endl;
        cout << "Manager  : " << branches[i].manager_name   << endl;
        cout << "Customers: " << branches[i].total_customers << endl;
        cout << "Total Bal: R" << branches[i].total_balance  << endl;
    }

    cout << "\nTotal branches in system: " << branch_count << endl;
}

void view_branch_details(Branch branches[], int branch_count,
                         Customer customers[], int customer_count) {

    cout << "\n--- VIEW BRANCH DETAILS ---" << endl;
    cout << "Enter Branch Code (e.g. PTA001): ";

    string search_code;
    cin >> search_code;

    int index = find_branch(branches, branch_count, search_code);

    if (index == -1) {
        cout << "Branch not found: " << search_code << endl;
        cout << "Available branches: PTA001, JHB002, CPT003" << endl;
        return;
    }

    cout << "\n********************************" << endl;
    cout << "       BRANCH DETAILS           " << endl;
    cout << "********************************" << endl;
    cout << "Code        : " << branches[index].branch_code     << endl;
    cout << "Name        : " << branches[index].branch_name     << endl;
    cout << "City        : " << branches[index].city            << endl;
    cout << "Address     : " << branches[index].address         << endl;
    cout << "Phone       : " << branches[index].phone           << endl;
    cout << "Manager     : " << branches[index].manager_name    << endl;
    cout << "Customers   : " << branches[index].total_customers << endl;
    cout << "Total Bal   : R" << branches[index].total_balance  << endl;

    cout << "\nCustomers in this branch:" << endl;

    int found = 0;
    for (int i = 0; i < customer_count; i++) {
        if (string(customers[i].branch_code) == search_code) {
            found++;
            cout << "  " << found << ". " << customers[i].full_name;
            cout << " (" << customers[i].account_number << ")" << endl;
        }
    }

    if (found == 0) {
        cout << "  No customers registered yet." << endl;
    }
}

void compare_branches(Branch branches[], int branch_count) {

    if (branch_count == 0) {
        cout << "No branches to compare." << endl;
        return;
    }

    cout << "\n********************************" << endl;
    cout << "    INTER-BRANCH COMPARISON     " << endl;
    cout << "********************************" << endl;

    cout << "\nBranch Code  | Customers | Total Balance   | Avg Balance" << endl;
    cout << "-------------|-----------|-----------------|-------------" << endl;

    int    most_customers_index  = 0;
    int    highest_balance_index = 0;
    int    highest_avg_index     = 0;
    double highest_avg           = 0.0;

    for (int i = 0; i < branch_count; i++) {

        double avg_balance = 0.0;

        if (branches[i].total_customers > 0) {
            avg_balance = branches[i].total_balance / branches[i].total_customers;
        }

        cout << branches[i].branch_code     << "       | ";
        cout << branches[i].total_customers << "         | ";
        cout << "R" << branches[i].total_balance << "          | ";
        cout << "R" << avg_balance << endl;

        if (branches[i].total_customers > branches[most_customers_index].total_customers) {
            most_customers_index = i;
        }

        if (branches[i].total_balance > branches[highest_balance_index].total_balance) {
            highest_balance_index = i;
        }

        if (avg_balance > highest_avg) {
            highest_avg       = avg_balance;
            highest_avg_index = i;
        }
    }

    cout << "\n--- COMPARISON RESULTS ---" << endl;
    cout << "Most Customers   : " << branches[most_customers_index].branch_name;
    cout << " (" << branches[most_customers_index].total_customers << " customers)" << endl;
    cout << "Highest Balance  : " << branches[highest_balance_index].branch_name;
    cout << " (R" << branches[highest_balance_index].total_balance << ")" << endl;
    cout << "Highest Avg Bal  : " << branches[highest_avg_index].branch_name;
    cout << " (R" << highest_avg << " per customer)" << endl;
}

void show_branch_menu(Branch branches[], int branch_count,
                      Customer customers[], int customer_count) {

    int choice = 0;

    while (choice != 4) {

        cout << "\n***********************"  << endl;
        cout << "   BRANCH MANAGEMENT   "  << endl;
        cout << "***********************"  << endl;
        cout << "1. View all branches"     << endl;
        cout << "2. View branch details"   << endl;
        cout << "3. Compare all branches"  << endl;
        cout << "4. Back to main menu"     << endl;
        cout << "-----------------------"  << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            view_all_branches(branches, branch_count);
        } else if (choice == 2) {
            view_branch_details(branches, branch_count, customers, customer_count);
        } else if (choice == 3) {
            compare_branches(branches, branch_count);
        } else if (choice == 4) {
            cout << "Returning to main menu." << endl;
        } else {
            cout << "Invalid choice. Please enter 1 to 4." << endl;
        }
    }
}

// MAIN PROGRAM
int main() {

    // setup all default data files
    setup_default_tellers();
    setup_default_branches();
    setup_system_config();  // NEW - creates system_config.txt

    // load tellers from file
    Teller tellers[10];
    int teller_count = load_tellers_from_file(tellers, 10);

    if (teller_count == 0) {
        cout << "No tellers found. System cannot continue." << endl;
        return 0;
    }

    // load customers from file
    Customer customers[100];
    int customer_count = load_customers_from_file(customers, 100);

    // load branches from file
    Branch branches[10];
    int branch_count = load_branches_from_file(branches, 10);

    cout << "\n---------------------------------" << endl;
    cout << "  TEST LOGIN CREDENTIALS         " << endl;
    cout << "  Teller ID : T001               " << endl;
    cout << "  Password  : Teller@001         " << endl;
    cout << "  (Register a customer to get    " << endl;
    cout << "   account number and PIN)       " << endl;
    cout << "---------------------------------" << endl;

    int main_choice = 0;

    while (main_choice != 5) {

        cout << "\n***********************" << endl;
        cout << "     STANDARD BANK     " << endl;
        cout << "***********************" << endl;
        cout << "1. Teller Login"         << endl;
        cout << "2. Customer Login"       << endl;
        cout << "3. Branch Management"    << endl;
        cout << "4. File Management"      << endl;
        cout << "5. Exit"                 << endl;
        cout << "-----------------------" << endl;
        cout << "Enter choice: ";
        cin >> main_choice;

        if (main_choice == 1) {

            string input_ID;
            string input_password;
            int tries           = 0;
            bool logged_in      = false;
            int logged_in_index = -1;

            cout << "\n***********************" << endl;
            cout << "     TELLER LOGIN      " << endl;
            cout << "***********************" << endl;

            while (tries < 3) {

                cout << "\nEnter Teller ID: ";
                cin >> input_ID;

                cout << "Enter Password: ";
                cin >> input_password;

                string encrypted_input = encrypt_password(input_password);

                for (int i = 0; i < teller_count; i++) {
                    if (input_ID == tellers[i].teller_ID &&
                        encrypted_input == tellers[i].encrypted_password) {
                        logged_in       = true;
                        logged_in_index = i;
                        break;
                    }
                }

                if (logged_in == true) {
                    break;
                }

                tries++;
                cout << "Wrong ID or password!" << endl;
                cout << "Attempts remaining: " << (3 - tries) << endl;
            }

            if (logged_in == false) {
                cout << "\nToo many failed attempts. System locked." << endl;
            } else {
                cout << "\n***********************" << endl;
                cout << "   Login Successful!   " << endl;
                cout << "Welcome, " << tellers[logged_in_index].full_name << endl;
                cout << "Branch:  " << tellers[logged_in_index].branch_code << endl;
                cout << "***********************" << endl;

                show_teller_menu(tellers[logged_in_index], customers,
                                 customer_count, branches, branch_count);
            }

        } else if (main_choice == 2) {
            customer_login(customers, customer_count);

        } else if (main_choice == 3) {
            show_branch_menu(branches, branch_count, customers, customer_count);

        } else if (main_choice == 4) {
            // 1.7.1 - file management menu
            show_file_menu(customers, customer_count, branches, branch_count);

        } else if (main_choice == 5) {
            cout << "\nThank you for using Standard Bank. Goodbye!" << endl;

        } else {
            cout << "\nInvalid choice. Please enter 1 to 5." << endl;
        }
    }

    return 0;
}