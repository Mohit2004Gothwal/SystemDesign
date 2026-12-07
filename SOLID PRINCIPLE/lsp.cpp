// Liskov Substitution Principle
/*
The Liskov Substitution Principle states that objects of a superclass should be replaceable
with objects of a subclass without affecting the correctness of the program.
In other words, subclasses should be able to stand in for their parent classes
without causing unexpected behavior.
*/


#include<bits/stdc++.h>
using namespace std;
class DepositOnlyAccount{
    public:
    virtual void deposit(double amount ) =0;
};
class WithdrawableAccount : public DepositOnlyAccount{
    public:
      virtual void withdraw(double amount) =0;
};

/* class Account{
    public:
      virtual void deposit (double amount) =0;
      virtual void withdraw(double amount) =0;
};
*/
class SavingAccount: public WithdrawableAccount{
private:
      double balance;
public:
    SavingAccount(){
        balance =0;
    }
    void deposit(double amount){
        balance += amount;
        cout<<"Deposited "<<amount<<" in Saving Account"<<endl;
    }
    void withdraw(double amount){
        if(amount > balance){
            throw runtime_error("Insufficient balance in Saving Account");
        }
        balance -= amount;
        cout<<"Withdrew "<<amount<<" from Saving Account"<<endl;
    }
};
class CurrentAccount: public WithdrawableAccount{
private:
      double balance;
public:
    CurrentAccount(){
        balance =0;
    }
    void deposit(double amount){
        balance += amount;
        cout<<"Deposited "<<amount<<" in Current Account"<<endl;
    }
    void withdraw(double amount){
        if(amount > balance){
            throw runtime_error("Insufficient balance in Current Account");
        }
        balance -= amount;
        cout<<"Withdrew "<<amount<<" from Current Account"<<endl;
    }
};
class FixedTermAccount: public DepositOnlyAccount{
private:
      double balance;
public:
     FixedTermAccount(){
         balance =0;
     }
      void deposit(double amount){
        balance += amount;
        cout<<"Deposited "<<amount<<" in Fixed Term Account."<<endl;
        cout<<"Balance in Fixed Term Account: "<<balance<<endl;
      }

};

// Client Class
class BankClient{
private:
     vector<WithdrawableAccount*> withdrawableaccounts;
     vector<DepositOnlyAccount*> depositonlyaccounts;
public:
     BankClient(vector<WithdrawableAccount*> w_accounts,vector<DepositOnlyAccount*> d_accounts){
        this->withdrawableaccounts = w_accounts;
        this->depositonlyaccounts = d_accounts;
     }
     void processTransactions(){
        for(WithdrawableAccount* acc : withdrawableaccounts){
            acc->deposit(1000);
            acc->withdraw(500);
        }
        for(DepositOnlyAccount* acc : depositonlyaccounts){
            acc->deposit(5000);
        }
     }
};
int main(){
    cout<<"Liskov Substitution Principle"<<endl;
    vector<WithdrawableAccount*> withdrawableaccounts;
    withdrawableaccounts.push_back(new SavingAccount());
    withdrawableaccounts.push_back(new CurrentAccount());

    vector<DepositOnlyAccount*> depositonlyaccounts;
    depositonlyaccounts.push_back(new FixedTermAccount());

    BankClient* client = new BankClient(withdrawableaccounts , depositonlyaccounts);
    client->processTransactions();
   
    return 0;
}