#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

class Account {
public:
    string owner;
    int accountNumber;
    long long balance;

    void show() {
        cout << "\n-----------------" << endl;
        cout << "Owner: " << owner << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: " << balance << endl;
    }

    void showBalance() {
        cout << "Current Balance: " << balance << endl;
    }
};

// 💾 Save
void saveToFile(vector<Account>& accounts) {
    ofstream file("bank.txt");

    for (Account a : accounts) {
        file << a.owner << " "
             << a.accountNumber << " "
             << a.balance << endl;
    }

    file.close();
}

// 📂 Load
void loadFromFile(vector<Account>& accounts) {
    ifstream file("bank.txt");

    Account a;

    while (file >> a.owner >> a.accountNumber >> a.balance) {
        accounts.push_back(a);
    }

    file.close();
}

// ➕ Add
void addAccount(vector<Account>& accounts) {
    Account a;

    cout << "Owner: ";
    cin >> a.owner;

    cout << "Account Number: ";
    cin >> a.accountNumber;

    cout << "Balance: ";
    cin >> a.balance;

    accounts.push_back(a);
    saveToFile(accounts);

    cout << "Account Added!" << endl;
}

// 📋 Show All
void showAll(vector<Account>& accounts) {
    cout << "\n--- ALL ACCOUNTS ---\n";

    for (Account a : accounts) {
        a.show();
    }
}

// 🔍 Search
void searchAccount(vector<Account>& accounts) {
    int acc;
    cout << "Enter Account Number: ";
    cin >> acc;

    for (Account &a : accounts) {
        if (a.accountNumber == acc) {
            a.show();
            return;
        }
    }

    cout << "Account not found!" << endl;
}

// 💰 Deposit
void deposit(vector<Account>& accounts) {
    int acc;
    double amount;

    cout << "Account Number: ";
    cin >> acc;

    cout << "Amount: ";
    cin >> amount;

    for (Account &a : accounts) {
        if (a.accountNumber == acc) {
            a.balance += amount;
            cout << "Deposit successful!" << endl;
            saveToFile(accounts);
            return;
        }
    }

    cout << "Account not found!" << endl;
}

// 💸 Withdraw
void withdraw(vector<Account>& accounts) {
    int acc;
    double amount;

    cout << "Account Number: ";
    cin >> acc;

    cout << "Amount: ";
    cin >> amount;

    for (Account &a : accounts) {
        if (a.accountNumber == acc) {

            if (amount <= a.balance) {
                a.balance -= amount;
                cout << "Withdrawal successful!" << endl;
                saveToFile(accounts);
            } else {
                cout << "Not enough balance!" << endl;
            }

            return;
        }
    }

    cout << "Account not found!" << endl;
}

// 💵 Show Balance Only
void showBalance(vector<Account>& accounts) {
    int acc;

    cout << "Account Number: ";
    cin >> acc;

    for (Account a : accounts) {
        if (a.accountNumber == acc) {
            a.showBalance();
            return;
        }
    }

    cout << "Account not found!" << endl;
}
void transferMoney(vector<Account>& accounts) {
    int fromAcc, toAcc;
    long long amount;

    cout << "From Account: ";
    cin >> fromAcc;

    cout << "To Account: ";
    cin >> toAcc;

    cout << "Amount: ";
    cin >> amount;

    int fromIndex = -1;
    int toIndex = -1;

    for(int i = 0; i < accounts.size(); i++) {
        if(accounts[i].accountNumber == fromAcc)
            fromIndex = i;

        if(accounts[i].accountNumber == toAcc)
            toIndex = i;
    }

    if(fromIndex == -1 || toIndex == -1) {
        cout << "Account not found!" << endl;
        return;
    }

    if(accounts[fromIndex].balance < amount) {
        cout << "Not enough balance!" << endl;
        return;
    }

    accounts[fromIndex].balance -= amount;
    accounts[toIndex].balance += amount;

    saveToFile(accounts);

    cout << "Transfer successful!" << endl;
}
void deleteAccount(vector<Account>& accounts) {

    int acc;

    cout << "Account Number: ";
    cin >> acc;

    for(int i = 0; i < accounts.size(); i++) {

        if(accounts[i].accountNumber == acc) {

            accounts.erase(accounts.begin() + i);

            saveToFile(accounts);

            cout << "Account deleted!" << endl;

            return;
        }
    }

    cout << "Account not found!" << endl;
}
void saveHistory(string text) {

    ofstream file("history.txt", ios::app);

    file << text << endl;

    file.close();
}
void showHistory() {

    ifstream file("history.txt");

    string line;

    cout << "\n--- HISTORY ---\n";

    while(getline(file, line)) {
        cout << line << endl;
    }

    file.close();
}
bool login() {

    string username;
    string password;

    cout << "\n===== LOGIN =====\n";

    cout << "Username: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;

    if(username == "admin" &&
       password == "1234")
    {
        return true;
    }

    return false;
}

void statistics(vector<Account>& accounts) {

    cout << "\n===== STATISTICS =====\n";

    cout << "Total Accounts: "
         << accounts.size()
         << endl;

    long long totalMoney = 0;

    for(Account a : accounts) {
        totalMoney += a.balance;
    }

    cout << "Total Bank Money "
         << totalMoney
         << endl;
}

int main () {

    if(!login()) {
        return 0;
    }
    vector<Account> accounts;

    loadFromFile(accounts);

    int choice;

    do {
        cout << "\n===== BANK PRO v2 =====\n";
        cout << "1. Add Account\n";
        cout << "2. Show All Accounts\n";
        cout << "3. Search Account\n";
        cout << "4. Deposit\n";
        cout << "5. Withdraw\n";
        cout << "6. Show Balance\n";
        cout << "7. Transfer Money\n";
        cout << "8. Delete Account\n";
        cout << "9. Show History\n";
        cout << "10. Statistics\n";
        cout << "11. Exit\n";
        cout << "Choice: ";

        cin >> choice;

        switch (choice) {

        case 1:
            addAccount(accounts);
            break;

        case 2:
            showAll(accounts);
            break;

        case 3:
            searchAccount(accounts);
            break;

        case 4:
            deposit(accounts);
            break;

        case 5:
            withdraw(accounts);
            break;

        case 6:
            showBalance(accounts);
            break;

        case 7:
            transferMoney(accounts);
            break;
        case 8:
            deleteAccount(accounts);
            break;
        case 9:
            showHistory();
            break;
        case 10:
            statistics(accounts);
            break;
        case 11:
            cout << "Goodbye!" << endl;
            saveToFile(accounts);
            break; 
        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 11);

    return 0;
}
