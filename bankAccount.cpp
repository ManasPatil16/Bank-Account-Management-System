#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

class bankAccount {
private:
    string bankName;
    int bankCode;
    string accountHolderName;
    string accountNumber;
    string accountPassword;
    string addharNumber;
    string email;
    string phoneNumber;
    double balance;
    vector<string> transactionHistory;

public:
    bankAccount() {
        bankName = "TCBOI";
        balance = 0;
    }

    void saveToFile();
    void loadFromFile();
    void mainMenu();
    void createAccount();
    void loginBankAccount();
    void depositMoney();
    void withdrawMoney();
    void checkBalance();
    void accountDetails();
    void allTransactionHistory();
};

void bankAccount::saveToFile() {
    ofstream file((accountNumber + ".txt").c_str());
    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    file << accountHolderName << endl;
    file << accountNumber << endl;
    file << accountPassword << endl;
    file << addharNumber << endl;
    file << email << endl;
    file << phoneNumber << endl;
    file << balance << endl;

    for (int i = 0; i < transactionHistory.size(); i++) {
        file << transactionHistory[i] << endl;
    }
    file.close();
}

void bankAccount::loadFromFile() {
    ifstream file((accountNumber + ".txt").c_str());
    if (!file) {
        cout << "Account file not found!\n";
        return;
    }

    getline(file, accountHolderName);
    getline(file, accountNumber);
    getline(file, accountPassword);
    getline(file, addharNumber);
    getline(file, email);
    getline(file, phoneNumber);
    file >> balance;
    file.ignore();

    transactionHistory.clear();
    string transaction;
    while (getline(file, transaction)) {
        transactionHistory.push_back(transaction);
    }
    file.close();
}

void bankAccount::createAccount() {
    cout << "\n----- Create Account -----\n";
    cout << "Enter Full Name   : ";
    getline(cin, accountHolderName);
    cout << "Enter Email       : ";
    getline(cin, email);
    cout << "Enter Phone No    : ";
    getline(cin, phoneNumber);
    cout << "Enter Aadhar No   : ";
    getline(cin, addharNumber);
    cout << "Enter Password    : ";
    getline(cin, accountPassword);

    balance = 500.0;

    ifstream in("BankCode.txt");
    if (in) {
        in >> bankCode;
        in.close();
    } else {
        bankCode = 1001;
    }

    ofstream out("BankCode.txt");
    out << bankCode + 1;
    out.close();

    accountNumber = bankName + to_string(bankCode);
    transactionHistory.clear();
    transactionHistory.push_back("Initial Deposit : 500");

    saveToFile();

    cout << "\nAccount Created Successfully!\n";
    cout << "Account Number : " << accountNumber << endl;
    cout << "Minimum Balance: 500\n";
}

void bankAccount::loginBankAccount() {
    string enteredAccountNumber, enteredPassword;

    cout << "\n----- Login -----\n";
    cout << "Enter Account Number : ";
    getline(cin, enteredAccountNumber);
    accountNumber = enteredAccountNumber;

    ifstream file((enteredAccountNumber + ".txt").c_str());
    if (!file) {
        cout << "Account not found!\n";
        return;
    }
    file.close();

    loadFromFile();

    cout << "Enter Password : ";
    getline(cin, enteredPassword);

    if (enteredPassword == accountPassword) {
        cout << "Login Successful!\n";
        mainMenu();
    } else {
        cout << "Invalid Password!\n";
    }
}

void bankAccount::depositMoney() {
    double amount;
    cout << "Enter amount to deposit: ";
    cin >> amount;
    cin.ignore();

    if (amount > 0) {
        balance += amount;
        transactionHistory.push_back("Deposit : " + to_string(amount));
        saveToFile();
        cout << "Deposit Successful!\n";
    } else {
        cout << "Invalid amount!\n";
    }
}

void bankAccount::withdrawMoney() {
    double amount;
    cout << "Enter amount to withdraw: ";
    cin >> amount;
    cin.ignore();

    if (amount > 0 && amount <= balance) {
        balance -= amount;
        transactionHistory.push_back("Withdraw : " + to_string(amount));
        saveToFile();
        cout << "Withdraw Successful!\n";
    } else {
        cout << "Insufficient Balance!\n";
    }
}

void bankAccount::checkBalance() {
    cout << "Current Balance: " << balance << endl;
}

void bankAccount::accountDetails() {
    cout << "\n----- Account Details -----\n";
    cout << "Name       : " << accountHolderName << endl;
    cout << "Account No : " << accountNumber << endl;
    cout << "Aadhar No  : " << addharNumber << endl;
    cout << "Email      : " << email << endl;
    cout << "Phone No   : " << phoneNumber << endl;
    cout << "Balance    : " << balance << endl;
}

void bankAccount::allTransactionHistory() {
    cout << "\n----- Transaction History -----\n";
    for (int i = 0; i < transactionHistory.size(); i++) {
        cout << transactionHistory[i] << endl;
    }
}

void bankAccount::mainMenu() {
    int choice;
    do {
        cout << "\n----- Account Menu -----\n";
        cout << "1. Deposit Money\n";
        cout << "2. Withdraw Money\n";
        cout << "3. Check Balance\n";
        cout << "4. Account Details\n";
        cout << "5. Transaction History\n";
        cout << "6. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            depositMoney();
            break;
        case 2:
            withdrawMoney();
            break;
        case 3:
            checkBalance();
            break;
        case 4:
            accountDetails();
            break;
        case 5:
            allTransactionHistory();
            break;
        case 6:
            cout << "Logging out...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 6);
}

int main() {
    bankAccount account;
    int choice;

    do {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            account.createAccount();
            break;
        case 2:
            account.loginBankAccount();
            break;
        case 3:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 3);

    return 0;
}
