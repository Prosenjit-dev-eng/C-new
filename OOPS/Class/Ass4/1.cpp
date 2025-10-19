#include<iostream>
using namespace std;
#define size 10000
/*1.Design the class(es) for the following. Each account has account number and balance amount. A list of account is to be maintained where one can add and find account, display information of all accounts. While adding, account number must be unique. Withdraw object has account number (must exist) and amount (will not exceed balance amount of corresponding account). Withdraw object will update the balance of corresponding account in the list.  User will be able to search and view account, add account and withdraw money from the account. Implement your design. Use friend function wherever required and again, modify your implementation to avoid friend function. */
class Withdraw;
class Account{
    static int nextAccNo; // shared by all accounts
    int acc_no;
    double balance;
    friend class Withdraw;
    public:
    // if !default constructor 
    Account() : acc_no(0), balance(0) {} // default constructor
    // Account() {
    // acc_no = 0;
    // balance = 0;
    // } we can also write it
//  If Account doesn’t have a default constructor,
// the compiler won’t know how to initialize those blank slots,
// and you’ll get a compilation error ❌.
    Account(double bal) {
        acc_no = ++nextAccNo; // automatically assign next unique number
        balance = bal;
    }
    double getBalance()const{
        return balance;
    }
    int getAccNo()const{
        return acc_no;
    }
    void display()const{
        cout<<"Account No: "<<acc_no<<endl;
        cout<<"Balance: "<<balance<<endl;
    }
    ~Account(){
        cout<<"The account is destroyed"<<endl;
    }

};
int Account::nextAccNo = 1000;
class AccountList{
    Account arr[size];
    int cnt;
    // cnt keeps track of how many accounts are currently in use.
    // No duplicate checking needed since accNo auto-increments.
    public:
    AccountList(){
        cnt = 0;// here cnt tracks no of accounts
        // but static shared by all the classes, so it automatically here
        // which is here to check the uniqueness 
    }
    void addaccount(double balance){
    if (cnt < size) {
            arr[cnt] = Account(balance);
            cout << "Account added successfully. Account No: "
                 << arr[cnt].getAccNo() << endl;
            cnt++;
        } else {
            cout << "Account list full!" << endl;
        }
    }
    Account *findAccount(int accountNo){

        // use pointer to modify it
        for (int i = 0; i < cnt; i++)
        {
            if (arr[i].getAccNo() == accountNo)
            {
                return &arr[i];
            }
            
        }
        return nullptr;
        
    }
    void displayinfo(){
    for (int i = 0; i < cnt; i++)
        {
            arr[i].display();
            
        }
    }
    ~AccountList(){
        cout<<"Destroyed AccountList"<<endl;
    }
};
class Withdraw{
    int accno; // account number to withdraw from
    double amount;  // amount to withdraw
    public:
    Withdraw(int a, double amt) : accno(a),amount(amt){}
    void doWithdraw(Account accounts[], int cnt){
        for (int i = 0; i < cnt; i++)
        {
            if (accounts[i].acc_no == accno)
            {
                if (accounts[i].balance > amount)
                {
                    accounts[i].balance -= amount;
                }
                else 
                    cout<<"Insufficinet balance"<<endl;
                return;
                
            }
            
        }
        cout<<"Account not found!"<<endl;
        
    }

};
int main() {
    AccountList bank;

    // Adding accounts
    bank.addaccount(200);   // 1001
    bank.addaccount(500);   // 1002
    bank.addaccount(1000);  // 1003

    cout << "\nAll accounts:\n";
    bank.displayinfo();

    // Withdraw money
    int accNo;
    double amt;

    // Example 1: withdraw 50 from account 1001
    accNo = 1001;
    amt = 50;
    Account* acc = bank.findAccount(accNo);
    if (acc) {
        if (acc->getBalance() >= amt) {
            // Access balance via setter or a dedicated withdraw method
            *acc = Account(acc->getBalance() - amt); // simple approach
            cout << "Withdrawal of " << amt << " from account " << accNo << " successful.\n";
        } else {
            cout << "Insufficient balance in account " << accNo << endl;
        }
    } else {
        cout << "Account " << accNo << " not found!\n";
    }

    // Example 2: withdraw 600 from account 1002
    accNo = 1002;
    amt = 600;
    acc = bank.findAccount(accNo);
    if (acc) {
        if (acc->getBalance() >= amt) {
            *acc = Account(acc->getBalance() - amt);
            cout << "Withdrawal of " << amt << " from account " << accNo << " successful.\n";
        } else {
            cout << "Insufficient balance in account " << accNo << endl;
        }
    } else {
        cout << "Account " << accNo << " not found!\n";
    }

    // Example 3: withdraw from non-existent account
    accNo = 2000;
    amt = 100;
    acc = bank.findAccount(accNo);
    if (!acc) {
        cout << "Account " << accNo << " not found!\n";
    }

    cout << "\nAccounts after withdrawals:\n";
    bank.displayinfo();

    return 0;
}
