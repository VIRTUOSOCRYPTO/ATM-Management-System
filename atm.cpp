#include <iostream>
#include <mysql/mysql.h>
#include <iomanip>
#include <regex>
using namespace std;

MYSQL* conn;
MYSQL_ROW row;
MYSQL_RES* res;

void connectDatabase() {
    conn = mysql_init(0);
    conn = mysql_real_connect(conn, "localhost", "atm_user", "atm123", "atm_db", 3306, NULL, 0);
    if (conn) {
        cout << "Connected to ATM database!\n";
    } else {
        cout << "Connection failed: " << mysql_error(conn) << endl;
        exit(1);
    }
}

// Create account

void createAccount() {
    string name, pin;
    double balance;
    cout << "Enter Name: "; cin >> ws; getline(cin, name);

    // PIN input validation (4 digits)
    while (true) {
        cout << "Enter 4-digit PIN: "; cin >> pin;
        if (pin.length() == 4 && all_of(pin.begin(), pin.end(), ::isdigit)) break;
        cout << "Invalid PIN! Must be exactly 4 digits.\n";
    }

    cout << "Enter Initial Balance: "; cin >> balance;

    // Generate random 11-digit account number
    srand(time(0));
    long long acc_no = 10000000000LL + rand() % 90000000000LL;

    string query = "INSERT INTO accounts(acc_no, name, pin, balance) VALUES(" +
                   to_string(acc_no) + ", '" + name + "', '" + pin + "', " + to_string(balance) + ")";

    if (mysql_query(conn, query.c_str()) == 0) {
        cout << "Account created successfully!\n";
        cout << "Your 11-digit Account Number is: " << acc_no << "\n";
    } else {
        cout << "Error: " << mysql_error(conn) << endl;
    }
}

// View balance
void viewBalance() {
    int acc; string pin;
    cout << "Enter Account No: "; cin >> acc;
    cout << "Enter PIN: "; cin >> pin;

    string query = "SELECT balance FROM accounts WHERE acc_no=" + to_string(acc) + " AND pin='" + pin + "'";
    if (mysql_query(conn, query.c_str())) {
        cout << "Query Failed: " << mysql_error(conn) << endl;
        return;
    }
    res = mysql_store_result(conn);
    if ((row = mysql_fetch_row(res)))
        cout << "Balance: " << row[0] << "\n";
    else
        cout << "Invalid account or PIN!\n";
}

// Deposit money
void depositMoney() {
    int acc; string pin; double amt;
    cout << "Enter Account No: "; cin >> acc;
    cout << "Enter PIN: "; cin >> pin;
    cout << "Enter Amount to Deposit: "; cin >> amt;

    string query = "UPDATE accounts SET balance=balance+" + to_string(amt) +
                   " WHERE acc_no=" + to_string(acc) + " AND pin='" + pin + "'";
    if (mysql_query(conn, query.c_str()) == 0 && mysql_affected_rows(conn) > 0)
        cout << "Deposit successful!\n";
    else
        cout << "Deposit failed! Check account/PIN.\n";
}

// Withdraw money
void withdrawMoney() {
    int acc; string pin; double amt;
    cout << "Enter Account No: "; cin >> acc;
    cout << "Enter PIN: "; cin >> pin;
    cout << "Enter Amount to Withdraw: "; cin >> amt;

    string query = "SELECT balance FROM accounts WHERE acc_no=" + to_string(acc) + " AND pin='" + pin + "'";
    mysql_query(conn, query.c_str());
    res = mysql_store_result(conn);
    if ((row = mysql_fetch_row(res))) {
        double bal = stod(row[0]);
        if (bal >= amt) {
            query = "UPDATE accounts SET balance=balance-" + to_string(amt) +
                    " WHERE acc_no=" + to_string(acc) + " AND pin='" + pin + "'";
            mysql_query(conn, query.c_str());
            cout << "Withdrawal successful!\n";
        } else {
            cout << "Insufficient balance!\n";
        }
    } else {
        cout << "Invalid account or PIN!\n";
    }
}

// Change PIN
void changePIN() {
    int acc; string oldPin, newPin;
    cout << "Enter Account No: "; cin >> acc;
    cout << "Enter Old PIN: "; cin >> oldPin;
    cout << "Enter New PIN: "; cin >> newPin;

    string query = "UPDATE accounts SET pin='" + newPin + "' WHERE acc_no=" + to_string(acc) + " AND pin='" + oldPin + "'";
    if (mysql_query(conn, query.c_str()) == 0 && mysql_affected_rows(conn) > 0)
        cout << "PIN changed successfully!\n";
    else
        cout << "PIN change failed! Check account/PIN.\n";
}

// Delete account
void deleteAccount() {
    int acc; string pin;
    cout << "Enter Account No: "; cin >> acc;
    cout << "Enter PIN: "; cin >> pin;

    string query = "DELETE FROM accounts WHERE acc_no=" + to_string(acc) + " AND pin='" + pin + "'";
    if (mysql_query(conn, query.c_str()) == 0 && mysql_affected_rows(conn) > 0)
        cout << "Account deleted successfully!\n";
    else
        cout << "Delete failed! Check account/PIN.\n";
}

int main() {
    connectDatabase();
    int choice;
    do {
        cout << "\n--- ATM Management System ---\n";
        cout << "1. Create Account\n2. View Balance\n3. Deposit Money\n4. Withdraw Money\n5. Change PIN\n6. Delete Account\n7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: createAccount(); break;
            case 2: viewBalance(); break;
            case 3: depositMoney(); break;
            case 4: withdrawMoney(); break;
            case 5: changePIN(); break;
            case 6: deleteAccount(); break;
            case 7: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 7);

    mysql_close(conn);
    return 0;
}
