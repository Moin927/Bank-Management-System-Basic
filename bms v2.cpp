#include <iostream>
#include <vector>
#include <stdexcept>
#include <string>
using namespace std;

// Custom exception classes
class InsufficientFundsException : public exception {
    const char* what() const throw() {
        return "Error: Insufficient funds for this withdrawal!";
    }
};

class InvalidAmountException : public exception {
    const char* what() const throw() {
        return "Error: Invalid amount entered!";
    }
};

class AccountNotFoundException : public exception {
    const char* what() const throw() {
        return "Error: Account not found!";
    }
};

class BankAccount {
public:
    string accountHolder;
    double balance;

    BankAccount(string name, double initial_balance = 0.0) {
        accountHolder = name;
        balance = initial_balance;
    }

    void deposit(double amount) {
        if (amount <= 0) {
            throw InvalidAmountException();
        }
        balance += amount;
        cout << "Deposited " << amount << ". Current balance: " << balance << endl;
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            throw InvalidAmountException();
        }
        if (amount > balance) {
            throw InsufficientFundsException();
        }
        balance -= amount;
        cout << "Withdrew " << amount << ". Current balance: " << balance << endl;
    }

    void checkBalance() const {
        cout << "Current balance: " << balance << endl;
    }
};

void showMenu() {
    cout << "\n1. Create Account" << endl;
    cout << "2. Deposit" << endl;
    cout << "3. Withdraw" << endl;
    cout << "4. Check Balance" << endl;
    cout << "5. Exit" << endl;
}

int main() {
    vector<BankAccount> accounts;
    string accountHolder;
    double balance;
    int choice;
    double amount;

    while (true) {
        showMenu();
        cout << "Choose an option (1-5): ";
        cin >> choice;

        try {
            switch (choice) {
                case 1:
                    cout << "Enter account holder name: ";
                    cin >> accountHolder;
                    accounts.push_back(BankAccount(accountHolder));
                    cout << "Account created for " << accountHolder << endl;
                    break;

                case 2:
                    cout << "Enter account holder name: ";
                    cin >> accountHolder;
                    bool foundDeposit = false;
                    for (auto& account :accounts) {
                        if (account.accountHolder == accountHolder) {
                            foundDeposit = true;
                            cout << "Enter amount to deposit: ";
                            cin >> amount;
                            account.deposit(amount);
                            break;
                        }
                    }
                    if (!foundDeposit) {
                        throw AccountNotFoundException();
                    }
                    break;

                case 3:
                    cout << "Enter account holder name: ";
                    cin >> accountHolder;
                    bool foundWithdraw = false;
                    for (auto& account : accounts) {
                        if (account.accountHolder == accountHolder) {
                            foundWithdraw = true;
                            cout << "Enter amount to withdraw: ";
                            cin >> amount;
                            account.withdraw(amount);
                            break;
                        }
                    }
                    if (!foundWithdraw) {
                        throw AccountNotFoundException();
                    }
                    break;

                case 4:
                    cout << "Enter account holder name: ";
                    cin >> accountHolder;
                    bool foundBalance = false;
                    for (auto& account : accounts) {
                        if (account.accountHolder == accountHolder) {
                            foundBalance = true;
                            account.checkBalance();
                            break;
                        }
                    }
                    if (!foundBalance) {
                        throw AccountNotFoundException();
                    }
                    break;

                case 5:
                    cout << "Thank you for using the Bank Management System. Goodbye!" << endl;
                    return 0;

                default:
                    cout << "Invalid option. Please choose between 1 and 5." << endl;
                    break;
            }
        }
        catch (const exception& e) {
            cout << e.what() << endl;
        }
    }

    return 0;
}

