#include <iostream>
#include <string>
using namespace std;
class User{
    private:
        int userId;
        string name;
        string email;
    public:
        User(int id, string n, string e)
        {
            userId=id;
            name=n;
            email=e;
        }
        void login()
        {
            cout<<"User login successful"<<endl;
        }
        void manageAccount()
        {
            cout<<"Managing user account"<<endl;
        }
        void viewReports()
        {
            cout<<"Viewing reports"<<endl;
        }
        void displayUser()
        {
            cout<<"User Id: "<<userId<<endl;
            cout<<"Name: "<<name<<endl;
            cout<<"Email: "<<email<<endl;
        }
};
class Account {
    private:
        int accountId;
        string accountName;
        double balance;
    public:
        Account(int id, string name, double b)
        {
            accountId=id;
            accountName=name;
            balance=b;
        }
        bool addIncome(double amount)
        {
            if(amount<=0)
            {
                cout<<"Invalid amount!"<<endl;
                return false;
            }
            balance+=amount;
            return true;
        }
        bool addExpense(double amount)
        {
            if(amount<=0 || amount>balance)
            {
                cout<<"Invalid expense!"<<endl;
                return false;
            }
            balance-=amount;
            return true;
        }
        double getBalance() 
        {
            return balance;
        }
        void displayAccount()
        {
            cout<<"Account Id: "<<accountId<<endl;
            cout<<"Account Name: "<<accountName<<endl;
            cout<<"Balance: "<<balance<<endl;
        }
};
class Category {
    private:
        int categoryId;
        string categoryName;
        string categoryType;
    public:
        Category(int id, string name, string type)
        {
            categoryId=id;
            categoryName=name;
            categoryType=type;
        }
        bool isValid()
        {
            if(categoryId<=0 || categoryName.empty())
                return false;
            if(categoryType!="Income" && categoryType!="Expense")
                return false;
            return true;
        }
        string getCategoryName()
        {
            return categoryName;
        }
        string getCategoryType()
        {
            return categoryType;
        }
        void displayCategory()
        {
            cout<<"Category Id: "<<categoryId<<endl;
            cout<<"Category Name: "<<categoryName<<endl;
            cout<<"Category Type: "<<categoryType<<endl;
        }
};
class Transaction {
    private:
        int transactionId;
        string type;
        string category;
        double amount;
        string date;
        string description;
    public:
        Transaction(int id, string d, string t, string c, double a, string desc)
        {
            transactionId=id;
            type=t;
            category=c;
            amount=a;
            date=d;
            description=desc;
        }
        bool isValid()
        {
            if(transactionId<=0 || amount<=0)
                return false;
            if(category.empty() || date.empty())
                return false;
            if(type!="Income" && type!="Expense")
                return false;
            return true;
        }
        void displayTransaction()
        {
            cout<<"Transaction Id: "<<transactionId<<endl;
            cout<<"Type: "<<type<<endl;
            cout<<"Category: "<<category<<endl;
            cout<<"Amount: "<<amount<<endl;
            cout<<"Date: "<<date<<endl;
            cout<<"Description: "<<description<<endl;
        }
        double getAmount()
        {
            return amount;
        }
        string getType()
        {
            return type;
        }
        bool process(Account &account, Category &cat)
        {
            if(!isValid() || !cat.isValid())
            {
                return false;
            }
            if(category!=cat.getCategoryName() || type!=cat.getCategoryType())
            {
                return false;
            }
            if(type=="Income")
            {
                return account.addIncome(amount);
            }
            else 
            {
                return account.addExpense(amount);
            }
        }
};
int main() {
    User u1(101, "John Doe", "john.doe@example.com");
    u1.login();
    u1.manageAccount();
    u1.viewReports();
    u1.displayUser();
    Account a1(201, "Savings", 10000);
    a1.addIncome(2000);
    a1.addExpense(1500);
    a1.displayAccount();
    Category c1(1, "Food", "Expense");
    if(c1.isValid())
    {
        c1.displayCategory();
    }
    else
    {
        cout<<"Invalid category!"<<endl;
    }
    Transaction t1(1, "08-12-2026", "Expense", "Food", 500, "Lunch");
    if(t1.isValid())
    {
        t1.displayTransaction();
    }
    else
    {
        cout<<"Invalid transaction!"<<endl;
    }
    if(t1.process(a1, c1))
    {
        cout<<"Transaction successful!"<<endl;
    }
    else
    {
        cout<<"Transaction failed!"<<endl;
    }
    a1.displayAccount();
    Category c2(2, "Salary", "Income");
    Transaction t2(2, "08-12-2026", "Income", "Salary", 2000, "Monthly salary");
    if(t2.process(a1, c2))
    {
        cout<<"Income Added successfully!"<<endl;
    }
    a1.displayAccount();
    Transaction t3(3, "08-12-2026", "Expense", "Food", 20000, "Shopping");
    if(!t3.process(a1, c1))
    {
        cout<<"Transaction Rejected!"<<endl;
    }
    return 0;
}