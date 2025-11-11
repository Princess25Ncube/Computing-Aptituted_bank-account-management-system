#include <iostream>
#include <fstream>
using namespace std;

class BankAccount {
    int accNo;
    char name[50];
    double balance;
public:
    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accNo;
        cout << "Enter Name: ";
        cin.ignore();
        cin.getline(name, 50);
        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void display() {
        cout << "\nAccount No: " << accNo;
        cout << "\nName      : " << name;
        cout << "\nBalance   : " << balance << endl;
    }

    void deposit(double amt) { balance += amt; }
    void withdraw(double amt) {
        if (amt > balance)
            cout << "Insufficient Balance!\n";
        else
            balance -= amt;
    }

    int getAccNo() { return accNo; }
};

void createAccount() {
    BankAccount acc;
    ofstream file("bank.dat", ios::binary | ios::app);
    acc.createAccount();
    file.write((char*)&acc, sizeof(acc));
    file.close();
    cout << "Account Created!\n";
}

void showAccount(int n) {
    BankAccount acc;
    ifstream file("bank.dat", ios::binary);
    bool found = false;
    while(file.read((char*)&acc, sizeof(acc))) {
        if(acc.getAccNo() == n) {
            acc.display();
            found = true;
        }
    }
    file.close();
    if(!found) cout << "Account not found!\n";
}

void depositWithdraw(int n, int option) {
    fstream file("bank.dat", ios::binary | ios::in | ios::out);
    BankAccount acc;
    bool found = false;
    double amt;

    while(file.read((char*)&acc, sizeof(acc)) && !found) {
        if(acc.getAccNo() == n) {
            acc.display();
            if(option == 1) {
                cout << "Enter amount to deposit: "; cin >> amt;
                acc.deposit(amt);
            }
            else if(option == 2) {
                cout << "Enter amount to withdraw: "; cin >> amt;
                acc.withdraw(amt);
            }
            // move file pointer back
            int pos = (-1) * sizeof(acc);
            file.seekp(pos, ios::cur);
            file.write((char*)&acc, sizeof(acc));
            cout << "Transaction Done!\n";
            found = true;
        }
    }
    file.close();
    if(!found) cout << "Account not found!\n";
}

void displayAll() {
    BankAccount acc;
    ifstream file("bank.dat", ios::binary);
    cout << "\n--- All Accounts ---\n";
    while(file.read((char*)&acc, sizeof(acc))) {
        acc.display();
        cout << "------------------\n";
    }
    file.close();
}

int main() {
    int choice, accNo;

    do {
        cout << "\n=== BANK MENU ===";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit";
        cout << "\n3. Withdraw";
        cout << "\n4. Show Account";
        cout << "\n5. Show All Accounts";
        cout << "\n6. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: createAccount(); break;
            case 2: cout << "Enter Account No: "; cin >> accNo; depositWithdraw(accNo, 1); break;
            case 3: cout << "Enter Account No: "; cin >> accNo; depositWithdraw(accNo, 2); break;
            case 4: cout << "Enter Account No: "; cin >> accNo; showAccount(accNo); break;
            case 5: displayAll(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 6);

    return 0;
}
