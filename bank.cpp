#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Customer {
private:
    string name;
    int accountNumber;
    int id;
    double balance;

public:
    Customer(string n, int accNo, int ID, double bal = 0.0) {
        name = n;
        accountNumber = accNo;
        id = ID;
        balance = bal;
    }

    int getID() { return id; }
    string getName() { return name; }
    int getAccountNumber() { return accountNumber; }
    double getBalance() { return balance; }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Amount deposited successfully! New balance: " << balance << endl;
        } else {
            cout << "Invalid amount!" << endl;
        }
    }

    void withdraw(double amount) {
        if (amount <= balance && amount > 0) {
            balance -= amount;
            cout << "Withdrawal successful! Remaining balance: " << balance << endl;
        } else {
            cout << "Invalid or insufficient balance!" << endl;
        }
    }

    void display() {
        cout << "\nName: " << name
             << "\nAccount Number: " << accountNumber
             << "\nCustomer ID: " << id
             << "\nBalance: " << balance << endl;
    }
};

class Bank {
private:
    vector<Customer> customers;

public:
    void addCustomer() {
        string name;
        int accNo, id;
        double initialBalance;

        cout << "\nEnter Customer Name: ";
        cin.ignore();
        getline(cin, name);

        cout << "Enter Account Number: ";
        cin >> accNo;

        cout << "Enter Unique Customer ID: ";
        cin >> id;

        cout << "Enter Initial Balance: ";
        cin >> initialBalance;

        customers.push_back(Customer(name, accNo, id, initialBalance));
        cout << "Customer added successfully!\n";
    }

    Customer* login() {
        int id;
        string name;

        cout << "\n--- Customer Login ---\n";
        cout << "Enter Your Name: ";
        cin.ignore();
        getline(cin, name);

        cout << "Enter Your Customer ID: ";
        cin >> id;

        for (auto &cust : customers) {
            if (cust.getID() == id && cust.getName() == name) {
                cout << "\nLogin Successful! Welcome " << name << "!\n";
                return &cust;
            }
        }
        cout << "Invalid Name or ID!\n";
        return nullptr;
    }

    void displayAll() {
        cout << "\n--- All Customer Details ---\n";
        for (auto &cust : customers)
            cust.display();
    }
};

int main() {
    Bank bank;
    int choice;

    while (true) {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====";
        cout << "\n1. Add New Customer";
        cout << "\n2. Customer Login";
        cout << "\n3. Display All Customers (Admin)";
        cout << "\n4. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 1) {
            bank.addCustomer();
        } 
        else if (choice == 2) {
            Customer* loggedIn = bank.login();
            if (loggedIn != nullptr) {
                int subChoice;
                do {
                    cout << "\n--- Customer Menu ---";
                    cout << "\n1. Check Balance";
                    cout << "\n2. Deposit Money";
                    cout << "\n3. Withdraw Money";
                    cout << "\n4. Display Account Details";
                    cout << "\n5. Logout";
                    cout << "\nEnter your choice: ";
                    cin >> subChoice;

                    if (subChoice == 1)
                        cout << "Your Balance: " << loggedIn->getBalance() << endl;
                    else if (subChoice == 2) {
                        double amt;
                        cout << "Enter amount to deposit: ";
                        cin >> amt;
                        loggedIn->deposit(amt);
                    } 
                    else if (subChoice == 3) {
                        double amt;
                        cout << "Enter amount to withdraw: ";
                        cin >> amt;
                        loggedIn->withdraw(amt);
                    } 
                    else if (subChoice == 4) {
                        loggedIn->display();
                    }
                } while (subChoice != 5);
            }
        } 
        else if (choice == 3) {
            bank.displayAll();
        } 
        else if (choice == 4) {
            cout << "Thank you for using the system!" << endl;
            break;
        } 
        else {
            cout << "Invalid choice! Try again.\n";
        }
    }

    return 0;
}