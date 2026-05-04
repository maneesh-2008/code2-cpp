#include <iostream>
#include <fstream>
using namespace std;
struct Account {
    int accNo;
    char name[50];
    float balance;
};
void createAccount() {
    Account a;
    ofstream file("bank.txt", ios::app);
    cout << "Enter Account Number: ";
    cin >> a.accNo;
    cout << "Enter Name: ";
    cin >> a.name;
    cout << "Enter Balance: ";
    cin >> a.balance;
    file << a.accNo << " " << a.name << " " << a.balance << endl;
    file.close();
    cout << "Account Created Successfully!\n";
}
void displayAccount() {
    Account a;
    ifstream file("bank.txt");
    int acc;
    cout << "Enter Account Number: ";
    cin >> acc;
    bool found = false;
    while (file >> a.accNo >> a.name >> a.balance) {
        if (a.accNo == acc) {
            cout << "\nAccount Found!\n";
            cout << "Account No: " << a.accNo << endl;
            cout << "Name: " << a.name << endl;
            cout << "Balance: " << a.balance << endl;
            found = true;
        }
    }
    if (!found)
        cout << "Account Not Found!\n";
    file.close();
}
void deposit() {
    Account a;
    ifstream file("bank.txt");
    ofstream temp("temp.txt");
    int acc;
    float amt;
    cout << "Enter Account Number: ";
    cin >> acc;
    cout << "Enter Amount: ";
    cin >> amt;
    while (file >> a.accNo >> a.name >> a.balance) {
        if (a.accNo == acc) {
            a.balance += amt;
            cout << "Amount Deposited!\n";
        }
        temp << a.accNo << " " << a.name << " " << a.balance << endl;
    }
    file.close();
    temp.close();
    remove("bank.txt");
    rename("temp.txt", "bank.txt");
}
void withdraw() {
    Account a;
    ifstream file("bank.txt");
    ofstream temp("temp.txt");
    int acc;
    float amt;
    cout << "Enter Account Number: ";
    cin >> acc;
    cout << "Enter Amount: ";
    cin >> amt;
    while (file >> a.accNo >> a.name >> a.balance) {
        if (a.accNo == acc) {
            if (amt > a.balance) {
                cout << "Insufficient Balance!\n";
            } else {
                a.balance -= amt;
                cout << "Withdrawal Successful!\n";
            }
        }
        temp << a.accNo << " " << a.name << " " << a.balance << endl;
    }
    file.close();
    temp.close();
    remove("bank.txt");
    rename("temp.txt", "bank.txt");
}
int main() {
    int choice;
    do {
        cout << "\n===== BANK SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Display Account\n";
        cout << "3. Deposit\n";
        cout << "4. Withdraw\n";
        cout << "5. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1) createAccount();
        else if (choice == 2) displayAccount();
        else if (choice == 3) deposit();
        else if (choice == 4) withdraw();
        else if (choice == 5) cout << "Thank You!\n";
        else cout << "Invalid Choice!\n";
    } while (choice != 5);
    return 0;
}