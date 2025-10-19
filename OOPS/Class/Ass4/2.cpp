#include<iostream>
using namespace std;
#define SIZE 10000

class Account {
    static int nextAccNo;
    int acc_no;
    double balance;

public:
    Account() : acc_no(0), balance(0) {}
    Account(double bal) {
        acc_no = ++nextAccNo; // unique account number
        balance = bal;
    }

    int getAccNo() const { return acc_no; }
    double getBalance() const { return balance; }

    // Public method to withdraw money safely
    bool withdraw(double amt) {
        if (amt <= balance) {
            balance -= amt;
            return true;
        }
        return false; // insufficient balance
    }

    void display() const {
        cout << "Account No: " << acc_no << ", Balance: " << balance << endl;
    }
};
int Account::nextAccNo = 1000;

class AccountList {
    Account arr[SIZE];
    int cnt;

public:
    AccountList() : cnt(0) {}

    void addAccount(double balance) {
        if (cnt < SIZE) {
            arr[cnt] = Account(balance);
            cout << "Account added successfully. Account No: "
                 << arr[cnt].getAccNo() << endl;
            cnt++;
        } else {
            cout << "Account list full!" << endl;
        }
    }

    Account* findAccount(int accountNo) {
        for (int i = 0; i < cnt; i++) {
            if (arr[i].getAccNo() == accountNo)
                return &arr[i];
        }
        return nullptr;
    }

    void displayInfo() {
        for (int i = 0; i < cnt; i++)
            arr[i].display();
    }
};

class Withdraw {
    int accNo;
    double amount;

public:
    Withdraw(int a, double amt) : accNo(a), amount(amt) {}

    void doWithdraw(AccountList &bank) {
        Account* acc = bank.findAccount(accNo);
        if (acc) {
            if (acc->withdraw(amount))
                cout << "Withdrawal successful. New balance: " << acc->getBalance() << endl;
            else
                cout << "Insufficient balance" << endl;
        } else {
            cout << "Account not found!" << endl;
        }
    }
};

int main() {
    AccountList bank;

    // Adding accounts
    bank.addAccount(200);
    bank.addAccount(500);
    bank.addAccount(1000);

    cout << "\nAll accounts:\n";
    bank.displayInfo();

    // Withdraw money
    Withdraw w1(1001, 50);  // withdraw 50 from account 1001
    w1.doWithdraw(bank);

    Withdraw w2(1002, 600); // withdraw 600 from account 1002
    w2.doWithdraw(bank);

    Withdraw w3(2000, 100); // non-existent account
    w3.doWithdraw(bank);

    cout << "\nAccounts after withdrawals:\n";
    bank.displayInfo();

    return 0;
}
