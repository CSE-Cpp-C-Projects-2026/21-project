#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cctype>
#include <vector>
#include <queue>
#include <algorithm>
#include <map>
using namespace std;
class User{
    private:
        int userId;
        string name;
        string email;
    public:
        User(int id, string n, string e) {
            userId=id;
            name=n;
            email=e;
        }
        bool isValid() {
            if(userId<=0 || name.empty() || email.empty())
                return false;
            return true;
        }
        void login() {
            cout<<"User login successful"<<endl;
        }
        void manageAccount() {
            cout<<"Managing user account"<<endl;
        }
        void viewReports() {
            cout<<"Viewing reports"<<endl;
        }
        void displayUser() {
            if(!isValid())  {
                cout<<"Invalid user details!"<<endl;
                return;
            }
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
        Account(int id, string name, double b) {
            accountId=id;
            accountName=name;
            balance=b;
        }
        bool isValid() {
            if(accountId<=0 || accountName.empty() || balance<0)
                return false;
            return true;
        }
        bool addIncome(double amount) {
            if(amount<=0 || !isValid())  {
                cout<<"Invalid amount!"<<endl;
                return false;
            }
            balance+=amount;
            return true;
        }
        bool addExpense(double amount) {
            if(amount<=0 || amount>balance || !isValid())  {
                cout<<"Invalid expense!"<<endl;
                return false;
            }
            balance-=amount;
            return true;
        }
        bool transferTo(Account &target, double amount) {
            if(amount<=0 || amount>balance || !isValid() || !target.isValid() || this==&target)  {
                cout<<"Invalid transfer!"<<endl;
                return false;
            }
            balance-=amount;
            target.balance+=amount;
            cout<<"Transfer successful!"<<endl;
            return true;
        }
        double getBalance()  {
            return balance;
        }
        int getAccountId()  {
            return accountId;
        }
        string getAccountName()  {
            return accountName;
        }
        bool reverseTransaction(double amount, string type)  {
            if(!isValid() || amount<=0)
                return false;
            if(type=="Income")  {
                if(amount>balance)
                    return false;
                balance-=amount;
            }
            else if(type=="Expense") {
                balance+=amount;
            }
            else
                return false;
            return true;
        }
        void displayAccount()  {
            if(!isValid())  {
                cout<<"Invalid account details!"<<endl;
                return;
            }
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
        Category(int id, string name, string type)  {
            categoryId=id;
            categoryName=name;
            categoryType=type;
        }
        bool isValid()  {
            if(categoryId<=0 || categoryName.empty() || categoryType.empty())
                return false;
            if(categoryType!="Income" && categoryType!="Expense")
                return false;
            return true;
        }
        string getCategoryName()  {
            return categoryName;
        }
        string getCategoryType()  {
            return categoryType;
        }
        void displayCategory()  {
            if(!isValid())  {
                cout<<"Invalid category details!"<<endl;
                return;
            }
            cout<<"Category Id: "<<categoryId<<endl;
            cout<<"Category Name: "<<categoryName<<endl;
            cout<<"Category Type: "<<categoryType<<endl;
        }
};
class Transaction {
    private:
        int transactionId;
        int accountId;
        string type;
        bool processed;
        bool cancelled;
        string category;
        double amount;
        double paidAmount;
        string date;
        string description;
    public:
        Transaction(int id, string d, string t, string c, double a, string desc, bool status=false)  {
            transactionId=id;
            accountId=0;
            type=t;
            category=c;
            amount=a;
            date=d;
            description=desc;
            processed=status;
            cancelled=false;
            paidAmount=0;
        }
        bool isCancelled()  {
            return cancelled;
        }
        bool cancel()  {
            if(processed || cancelled)  {
                return false;
            }
            cancelled=true;
            return true;
        }
        bool isValid() const  {
            if(transactionId<=0 || amount<=0)
                return false;
            bool validDescription=false;
            for(char ch:description)  {
                if(!isspace(static_cast<unsigned char>(ch)))  {
                    validDescription=true;
                    break;
                }
            }
            if(category.empty() || date.length()!=10 || !validDescription)
                return false;
            if(date[2]!='-' || date[5]!='-')
                return false;
            for(int i=0;i<date.length();i++)  {
                if(i!=2 && i!=5 && !isdigit(date[i]))
                    return false;
            }
            int day=stoi(date.substr(0,2));
            int month=stoi(date.substr(3,2));
            int year=stoi(date.substr(6,4));
            if(month<1 || month>12 || day<1)
                return false;
            int daysInMonth[]={31,28,31,30,31,30,31,31,30,31,30,31};
            if(year%400==0 || (year%100!=0 && year%4==0))
                daysInMonth[1]=29;
            if(day>daysInMonth[month-1])
                return false;
            if(type!="Income" && type!="Expense")
                return false;
            return true;
        }
        void displayTransaction() const  {
            if(!isValid())  {
                cout<<"Invalid transaction details!"<<endl;
                return;
            }
            cout<<"Transaction Id: "<<transactionId<<endl;
            if(accountId>0)   
                cout<<"Account Id: "<<accountId<<endl;
            else
                cout<<"Account: Not assigned"<<endl;
            cout<<"Type: "<<type<<endl;
            cout<<"Category: "<<category<<endl;
            cout<<"Amount: "<<amount<<endl;
            cout<<"Date: "<<date<<endl;
            cout<<"Description: "<<description<<endl;
        }
        int getTransactionId() const  {
            return transactionId;
        }
        bool updateDetails(string newDate, string newType, string newCategory, double newAmount, string newDescription)  {
            if(processed || cancelled) {
                cout<<"Cannot modify a processed transaction!"<<endl;
                return false;
            }
            Transaction temp(transactionId,newDate,newType,newCategory,newAmount,newDescription);
            if(!temp.isValid())  {
                cout<<"Invalid updated transaction details!"<<endl;
                return false;
            }
            date=newDate;
            type=newType;
            category=newCategory;
            amount=newAmount;
            description=newDescription;
            cout<<"Transaction updated successfully!"<<endl;
            return true;
        }
        int getAccountId() const  {
            return accountId;
        }
        bool isProcessed() const  {
            return processed;
        }
        double getAmount() const  {
            return amount;
        }
        double getOutstandingAmount() const  {
            return amount-paidAmount;
        }
        double getPaidAmount() const  {
            return paidAmount;
        }
        void restoreState(int savedAccountId, bool savedProcessed, double savedPaidAmount,bool cancel)  {
            accountId=savedAccountId;
            processed=savedProcessed;
            paidAmount=savedPaidAmount;
            cancelled=cancel;
        }
        bool makePartialPayment(double payment)  {
            if(!processed || payment<=0 || payment>amount-paidAmount)  {
                cout<<"Invalid partial payment!"<<endl;
                return false;
            }
            paidAmount += payment;
            cout<<"Partial payment recorded!"<<endl;
            cout<<"Outstanding amount: "<<getOutstandingAmount()<<endl;
            return true;
        }
        string getType() const  {
            return type;
        }
        string getCategory() const {
            return category;
        }
        string getDate() const  {
            return date;
        }
        string getDescription() const  {
            return description;
        }
        bool process(Account &account, Category &cat)  {
            if(cancelled)  {
                cout<<"Cancelled transaction cannot be processed!"<<endl;
                return false;
            }
            if(processed)  {
                cout<<"Transaction already processed!"<<endl;
                return false;
            }
            if(!account.isValid())  {
                cout<<"Invalid account!"<<endl;
                return false;
            }
            if(!isValid() || !cat.isValid())  {
                cout<<"Invalid transaction or category details!"<<endl;
                return false;
            }
            if(category!=cat.getCategoryName() || type!=cat.getCategoryType())  {
                cout<<"Category mismatch!"<<endl;
                return false;
            }
            bool success;
            if(type=="Income")
                success = account.addIncome(amount);
            else 
                success = account.addExpense(amount);
            if(success) {
                accountId=account.getAccountId();
                processed=true;
            }
            return success;
        }
};
bool isDuplicateTransactionId(const vector<Transaction> &transactions, int id)  {
    for(const Transaction &t : transactions)  {
        if(t.getTransactionId()==id)
            return true;
    }
    return false;
}
void displayAllTransactions(const vector<Transaction> &transactions)  {
    if(transactions.empty())  {
        cout<<"No transactions available!"<<endl;
        return;
    }
    for(const Transaction &t : transactions)  {
        t.displayTransaction();
        cout<<"-----------------------------"<<endl;
    }
}
void filterTransactionsByCategory(const vector<Transaction> &transactions, string categoryName)  {
    bool found=false;
    for(const Transaction &t : transactions)  {
        if(t.getCategory()==categoryName)  {
            t.displayTransaction();
            cout<<"-----------------------------"<<endl;
            found=true;
        }
    }
    if(!found)
        cout<<"No transactions found for category: "<<categoryName<<endl;
}
void sortTransactionsByAmount(vector<Transaction> &transactions)  {
    if(transactions.empty())  {
        cout<<"No transactions available to sort!"<<endl;
        return;
    }
    sort(transactions.begin(),transactions.end(),[](const Transaction &a, const Transaction &b) {
        return a.getAmount()<b.getAmount(); 
    });
    cout<<"Transactions sorted by amount!"<<endl;
    displayAllTransactions(transactions);
}
void generateTransactionSummary(const vector<Transaction> &transactions)  {
    double totalIncome=0;
    double totalExpenses=0;
    bool found=false;
    map<string, double> categoryTotals;
    for(const Transaction &t : transactions) {
        if(t.isCancelled()||!t.isProcessed())  
            continue;
        found=true;
        if(t.getType() =="Income")  {
            totalIncome+=t.getAmount();  }
        else  {
            totalExpenses+=t.getAmount();  }
        categoryTotals[t.getCategory()]+=t.getAmount();
    }
    if(!found)  {
        cout<<"No valid transactions available for summary!"<<endl;
        return;  }
    cout<<"\n===== TRANSACTION SUMMARY ====="<<endl;
    cout<<"Total Income: "<<totalIncome<<endl;
    cout<<"TotalExpenses: "<<totalExpenses<<endl;
    cout<<"Net Amount: "<<totalIncome-totalExpenses<<endl;
    cout<<"\nCategory-wise Summary:"<<endl;
    for(const auto &entry:categoryTotals)  {
        cout<<entry.first<<": "<<entry.second<<endl;
    }
}
void generateExceptionReport(const vector<Transaction> &transactions)  {
    bool found=false;
    cout<<"\n===== EXCEPTION REPORT ====="<<endl;
    for(const Transaction &t : transactions)  {
        if(!t.isProcessed() && !t.isCancelled())  {
            cout<<"Pending Transaction ID: "<<t.getTransactionId()<<endl;
            found=true;
        }
    }
    if(!found) 
        cout<<"No pending transactions found!"<<endl;
}
Transaction* findTransactionById(vector<Transaction> &transactions, int id)  {
    for(Transaction &t : transactions)  {
        if(t.getTransactionId()==id)
            return &t;
    }
    return nullptr;
}
class Budget {
        private:
            int budgetID;
            string category;
            double budgetLimit;
            double amountSpent;
        public:
            Budget()  {
                budgetID = 0;
                category = "";
                budgetLimit = 0;
                amountSpent = 0;
            }
            Budget(int id, string cat, double limit)  {
                budgetID = id;
                category = cat;
                budgetLimit = limit;
                amountSpent = 0;
            }
            bool isValid()  {
                if(budgetID <= 0 || category.empty() || budgetLimit<=0)
                    return false;
                return true;
            }
            bool addExpense(double amount)  {
                if(amount <= 0 || !isValid())  {
                    cout << "Invalid expense amount or budget!" << endl;
                    return false;
                }
                if (amount > budgetLimit-amountSpent)  {
                    cout << "Warning! Budget exceeded!" << endl;
                    return false;
                }
                amountSpent += amount;
                cout<<"Expense added successfully!"<<endl;
                return true;
            }
            void displayBudget()  {
                if(!isValid())  {
                    cout << "Invalid budget details!" << endl;
                    return;
                }
                cout << "Budget ID: " << budgetID << endl;
                cout << "Category: " << category << endl;
                cout << "Budget Limit: " << budgetLimit << endl;
                cout << "Amount Spent: " << amountSpent << endl;
                if(amountSpent >= budgetLimit)
                    cout << "Remaining Budget: 0" << endl;
                else
                    cout << "Remaining Budget: " << budgetLimit - amountSpent << endl;
            }
};
class Savings {
    private:
        double savingsGoal;
        double currentSavings;
    public:
        Savings()  {
            savingsGoal=0;
            currentSavings=0;
        }
        Savings(double goal)  {
            savingsGoal=goal;
            currentSavings=0;
        }
        bool isValid()  {
            if(savingsGoal<=0 || currentSavings<0)
                return false;
            return true;
        }
        bool addSavings(double amount)  {
            if(amount <= 0 || !isValid())  {
                cout << "Invalid savings amount or savings account!" << endl;
                return false;
            }
            currentSavings+=amount;
            if(currentSavings >= savingsGoal)  {
                cout << "Congratulations! savings goal achieved!" << endl;
            }
            cout<<"Savings added successfully!"<<endl;
            return true;
        }
        void displaySavings()  {
            if(!isValid())  {
                cout << "Invalid savings account!" << endl;
                return;
            }
            cout << "Savings Goal: " << savingsGoal << endl;
            cout << "Current Savings: " << currentSavings << endl;
            cout << "Remaining Goal: " << savingsGoal - currentSavings << endl;
        }
};
class ReportGenerator {
    private:
        double totalIncome;
        double totalExpenses;
        double totalSavings;
    public:
        ReportGenerator()  {
            totalIncome = 0;
            totalExpenses = 0;
            totalSavings = 0;
        }
        void addIncome(double amount)  {
            if (amount > 0)
               totalIncome += amount;
        }
        void addExpenses(double amount)  {
            if (amount > 0)
               totalExpenses += amount;
        } 
        void removeIncome(double amount)  {
            if (amount > 0 && amount <= totalIncome)
               totalIncome -= amount;
        }
        void removeExpenses(double amount)  {
            if (amount > 0 && amount <= totalExpenses)
               totalExpenses -= amount;
        } 
        void addSavings(double amount)  {
            if (amount > 0)
               totalSavings += amount;
        }  
        void generateReport(double balance)  {
            cout << "\n===== Financial Report =====" << endl;
            cout << "Total Income: " << totalIncome << endl;
            cout << "Total Expenses: " << totalExpenses << endl;
            cout << "Total Savings: " << totalSavings << endl;
            cout << "Remaining Balance: " << balance << endl;
            double netSavings = totalIncome - totalExpenses;
            cout << "Net Savings: " << netSavings << endl;
            cout << " ==============================" << endl;
        }
};
bool addNewTransaction(vector<Transaction> &transactions,queue<int> &transactionQueue, Account &account1, Account &account2, Category &category, ReportGenerator &report)  {
    int id,accountId;
    string date,type,categoryName,description;
    double amount;
    cout<<"Enter transaction ID: ";
    if(!(cin>>id))  {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"Invalid ID!"<<endl;
        return false;
    }
    if(id<=0)  {
        cout<<"Transaction ID must be positive!"<<endl;
        return false;
    }
    if(isDuplicateTransactionId(transactions, id))  {
        cout<<"Transaction ID already exists!"<<endl;
        return false;
    }
    cout<<"Enter account ID: ";
    if(!(cin>>accountId))  {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"Invalid account ID!"<<endl;
        return false;
    }
    if(accountId!=account1.getAccountId() && accountId!=account2.getAccountId())  {
        cout<<"Account ID does not match!"<<endl;
        return false;
    }
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
    cout<<"Enter date (DD-MM-YYYY): ";
    getline(cin,date);
    cout<<"Enter type (Income/Expense): ";
    getline(cin,type);  
    cout<<"Enter category: ";
    getline(cin,categoryName);
    if(date.empty() || type.empty() || categoryName.empty())  {
        cout<<"All fields are mandatory!"<<endl;
        return false;
    }
    cout<<"Enter amount: ";
    if(!(cin>>amount))  {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"Invalid amount!"<<endl;
        return false;
    }
    cout<<"Enter description: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, description);
    if(categoryName!=category.getCategoryName() || type!=category.getCategoryType())  {
        cout<<"Category and type mismatch!"<<endl;
        return false;
    }
    Category cat(1, category.getCategoryName(), category.getCategoryType());
    Transaction t(id, date, type, categoryName, amount, description);
    if(!t.isValid() || !cat.isValid())  {
        cout<<"Invalid transaction or category details!"<<endl;
        return false;
    }
    transactions.push_back(t);
    transactionQueue.push(id);
    cout<<"Transaction registered and added to queue!"<<endl;
    return true;
}
void processTransactionQueue(queue<int> &transactionQueue, vector<Transaction> &transactions, Account &account1, Account &account2, ReportGenerator &report)  {
    if(transactionQueue.empty())  {
        cout<<"No pending transactions!"<<endl;
        return;
    }
    vector<int> failedIDs;
    int pendingCount=transactionQueue.size();
    for(int i=0;i<pendingCount;i++)  {
        int id = transactionQueue.front();
        transactionQueue.pop();
        Transaction* t = findTransactionById(transactions, id);
        if(t==nullptr)  {
            cout<<"Transaction ID "<<id<<" not found!"<<endl;
            continue;
        }
        if(t->isCancelled())  {
            cout<<"Transaction ID "<<id<<" was cancelled. Skipping!"<<endl;
            continue;
        }
        if(t->isProcessed())  {
            cout<<"Transaction ID "<<id<<" is already processed!"<<endl;
            continue;
        }
        Category cat(1, t->getCategory(), t->getType());
        Account* selectedAccount=nullptr;
        if(t->getAccountId()==account1.getAccountId())
            selectedAccount= &account1;
        else if(t->getAccountId()==account2.getAccountId())
            selectedAccount= &account2;
        if(selectedAccount!=nullptr && t->process(*selectedAccount, cat)) {
            if(t->getType()=="Income")
                report.addIncome(t->getAmount());
            else
                report.addExpenses(t->getAmount());
            cout<<"Transaction ID "<<id<<" processed successfully!"<<endl;
            success=true;
        }
        if(!success) {
            cout<<"Transaction ID "<<id<<" processing failed!"<<endl;
            failedIDs.push_back(id);
        }
    }
    for(int id:failedIDs)  {
        transactionQueue.push(id);
    }
}
class FileManager {
    private:
        string filename;
    public:
        FileManager()  {
            filename = "finance_data.txt";
        }
        void saveBinaryData(const vector<Transaction> &transactions)  {
            ofstream outFile("transactions.dat",ios::binary);
            if(!outFile)  {
                cout<<"Unable to open binary file!"<<endl;
                return;
            }
            int count=static_cast<int>(transactions.size());
            outFile.write(reinterpret_cast<const char*>(&count), sizeof(count));
            for(const Transaction &t : transactions)  {
                int id=t.getTransactionId();
                int accountId=t.getAccountId();
                double amount=t.getAmount();
                double paidAmount=t.getPaidAmount();
                bool processed=t.isProcessed();
                bool cancelled=t.isCancelled();
                string date=t.getDate();
                string type=t.getType();
                string category=t.getCategory();
                string description=t.getDescription();
                outFile.write(reinterpret_cast<const char*>(&id),sizeof(id));
                outFile.write(reinterpret_cast<const char*>(&accountId), sizeof(accountId));
                outFile.write(reinterpret_cast<const char*>(&amount),sizeof(amount));
                outFile.write(reinterpret_cast<const char*>(&paidAmount),sizeof(paidAmount));
                outFile.write(reinterpret_cast<const char*>(&processed),sizeof(processed));
                outFile.write(reinterpret_cast<const char*>(&cancelled),sizeof(cancelled));
                auto writeString=[&](const string &value)  {
                    size_t length=value.size();
                    outFile.write(reinterpret_cast<const char*>(&length),sizeof(length));
                    outFile.write(value.data(),length);
                };
                writeString(date);
                writeString(type);
                writeString(category);
                writeString(description);
            }
            outFile.close();
            if(outFile) 
                cout<<"Binary transaction data saved!"<<endl;
            else 
                cout<<"Error while saving binary data!"<<endl;
        }
        void loadBinaryData(vector<Transaction> &transactions)  {
            ifstream inFile("transactions.dat",ios::binary);
            if(!inFile)  {
                cout<<"No binary data found!"<<endl;
                return;
            }
            int count;
            inFile.read(reinterpret_cast<char*>(&count),sizeof(count));
            if(!inFile || count<0 || count>100000)  {
                cout<<"Invalid binary file!"<<endl;
                return;
            }
            vector<Transaction> loadedTransactions;
            auto readString=[&] (string &value)  {
                size_t length;
                inFile.read(reinterpret_cast<char*>(&length),sizeof(length));
                if(!inFile || length>1000000)
                    return false;
                value.resize(length);
                if(length>0)
                    inFile.read(&value[0],length);
                return static_cast<bool>(inFile);
            };
            for(int i=0;i<count;i++)  {
                int id,accountId;
                double amount,paidAmount;
                bool processed,cancelled;
                string date,type,category,description;
                inFile.read(reinterpret_cast<char*>(&id), sizeof(id));
                inFile.read(reinterpret_cast<char*>(&accountId), sizeof(accountId));
                inFile.read(reinterpret_cast<char*>(&amount), sizeof(amount));
                inFile.read(reinterpret_cast<char*>(&paidAmount), sizeof(paidAmount));
                inFile.read(reinterpret_cast<char*>(&processed), sizeof(processed));
                inFile.read(reinterpret_cast<char*>(&cancelled), sizeof(cancelled));
                if(!inFile || !readString(date) || !readString(type) || !readString(category) || !readString(description))  {
                    cout<<"Corrupted binary file!"<<endl;
                    return;
                }
                if(isDuplicateTransactionId(loadedTransactions,id))  {
                    cout<<"Duplicate transaction ID in binary file!"<<endl;
                    return;
                }
                Transaction t(id, date, type, category, amount, description);
                if(!t.isValid() || paidAmount<0 || paidAmount>amount || accountId<0 || (processed && accountId == 0))  {
                    cout<<"Invalid transaction in binary file!"<<endl;
                    return;
                }
                t.restoreState(accountId, processed, paidAmount,cancelled);
                loadedTransactions.push_back(t);
            }
            transactions=loadedTransactions;
            cout<<"Binary transactions loaded successfully!"<<endl;
            displayAllTransactions(transactions);
        }
        void saveData(string data)  {
            ofstream file(filename, ios::app);
            if (file.is_open())  {
                file << data << endl;
                file.close();
                cout << "Data saved successfully!" << endl;
            }
            else 
                cout << "Unable to open file!" << endl;
        }
        void readData()  {
            ifstream file(filename);
            string line;
            if (file.is_open())  {
                cout << "\n===== SAVED FINANCIAL DATA =====" << endl;
                while (getline(file, line))  {
                    cout << line << endl;
                }
                file.close();
            }
            else
                cout << "No saved data found!" << endl;
        }
        void clearData()  {
            ofstream file(filename, ios::trunc);
            if (file.is_open())  {
                file.close();
                cout << "All saved data cleared!" << endl;
            }
            else 
                cout << "Unable to clear file!" << endl;
        }
};
int main() {
    ReportGenerator report;
    vector<Transaction> transactions;
    queue<int> transactionQueue;
    User u1(101, "John Doe", "john.doe@example.com");
    if(!u1.isValid())  {
        cout<<"Invalid user!"<<endl;
        return 0;
    }
    u1.login();
    u1.manageAccount();
    u1.viewReports();
    u1.displayUser();
    Account a1(201, "Savings", 10000);
    if(!a1.isValid())  {
        cout<<"Invalid account!"<<endl;
        return 0;
    }
    Account a2(202, "Emergency Fund", 5000);
    if(!a2.isValid())  {
        cout<<"Invalid second account!"<<endl;
        return 0;
    }
    a1.addIncome(2000);
    a1.addExpense(1500);
    report.addIncome(2000);
    report.addExpenses(1500);
    a1.displayAccount();
    Category c1(1, "Food", "Expense");
    if(c1.isValid())
        c1.displayCategory();
    else
        cout<<"Invalid category!"<<endl;
    Transaction t1(1, "08-12-2026", "Expense", "Food", 500, "Lunch");
    if(t1.isValid())
        t1.displayTransaction();
    else
        cout<<"Invalid transaction!"<<endl;
    if(!isDuplicateTransactionId(transactions, t1.getTransactionId()) && t1.isValid() && t1.process(a1, c1))  {
        cout<<"Transaction successful!"<<endl;
        report.addExpenses(t1.getAmount());
        transactions.push_back(t1);
    }
    else
        cout<<"Transaction failed!"<<endl;
    a1.displayAccount();
    Category c2(2, "Salary", "Income");
    Transaction t2(2, "08-12-2026", "Income", "Salary", 2000, "Monthly salary");
    if(!c2.isValid())  {
        cout<<"Invalid category!"<<endl;
        return 0;
    }
    if(!isDuplicateTransactionId(transactions, t2.getTransactionId()) && t2.isValid() && t2.process(a1, c2))  {
        cout<<"Income Added successfully!"<<endl;
        report.addIncome(t2.getAmount());
        transactions.push_back(t2);
    }
    else
        cout<<"Income transaction failed!"<<endl;
    a1.displayAccount();
    Transaction t3(3, "08-12-2026", "Expense", "Food", 20000, "Shopping");
    if(isDuplicateTransactionId(transactions, t3.getTransactionId()) || !t3.isValid() || !t3.process(a1, c1))
        cout<<"Transaction Rejected!"<<endl;
    int choice;
    double amount;
    Budget budget(101, "General", 10000);
    if(!budget.isValid())  {
        cout<<"Invalid budget!"<<endl;
        return 0;
    }
    Savings savings(20000);
    if(!savings.isValid())  {
        cout<<"Invalid savings goal!"<<endl;
        return 0;
    }
    FileManager file;
    do   {
        cout << "\n===== PERSONAL FINANCE MANAGEMENT SYSTEM =====" << endl;
        cout << "1. Add Budget Expense"<<"\n2. Add Savings" << endl;
        cout << "3. Display Budget Details" <<"\n4. Display Savings Details" << endl;
        cout << "5. Generate Financial Report" <<"\n6. Save Financial Data" << endl;
        cout << "7. View Saved Data" <<"\n8. Clear Saved Data" << endl;
        cout << "9. Exit" <<"\n10. View All Transactions"<<endl;
        cout << "11. Search Transaction by ID"<<"\n12. Transfer Money Between Accounts"<<endl;
        cout << "13. Delete Transaction"<<"\n14. Register New Transaction"<<endl;
        cout << "15. Update Transaction"<<"\n16. Process Transaction Queue"<<endl;
        cout << "17. Filter Transactions by Category"<<"\n18. Sort Transactionsn by Amount"<<endl;
        cout << "19. Transaction Summary Report"<<"\n20. Exception Report"<<endl;
        cout << "21. Save Transactions in Binary File"<<"\n22. Load Transactions from Binary File"<<endl;
        cout << "\nEnter your choice: ";
        if (!(cin >> choice))  {
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            choice = 0;
        }
        switch (choice) {
            case 1:
                cout << "Enter expense amount: ";
                if (!(cin >> amount))  {
                    cin.clear(); 
                    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                    cout << "Invalid amount!" << endl;
                    break;
                }
                if (budget.addExpense(amount))  {
                    report.addExpenses(amount);
                    file.saveData("Expense: " + to_string(amount));
                }
                else
                    cout << "Invalid amount!" << endl;
                break;
            case 2:
               cout << "Enter savings amount: ";
                if (!(cin >> amount))  {
                    cin.clear(); 
                    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                    cout << "Invalid amount!" << endl;
                    break;
                }
                if (savings.addSavings(amount))  {
                    report.addSavings(amount);
                    file.saveData("Savings: " + to_string(amount));
                }
                else
                    cout << "Invalid amount!" << endl;
                break;
            case 3:
                budget.displayBudget();
                break;
            case 4:
                savings.displaySavings();
                break;      
            case 5:
                report.generateReport(a1.getBalance());
                break;
            case 6:
                file.saveData("Financial data saved successfully."); 
                cout << "Data saved! " << endl;
                break;
            case 7:
                file.readData();
                break;
            case 8:
                file.clearData();
                break;
            case 9:
                cout << "Thank you for using the system!" << endl;
                break;
            case 10:
                displayAllTransactions(transactions);
                break;
            case 11:
            {
                cout << "Enter transaction ID to search: ";
                int id;
                if (!(cin >> id))  {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid ID!" << endl;
                    break;
                }
                Transaction* found = findTransactionById(transactions, id);
                if (found)
                    found->displayTransaction();
                else
                    cout << "Transaction not found!" << endl;
                break;
            }
            case 12:
            {
                cout << "Enter amount to transfer: ";
                double transferAmount;
                if (!(cin >> transferAmount))  {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid amount!" << endl;
                    break;
                }
                if (a1.transferTo(a2, transferAmount))  {
                    cout << "Transfer successful!" << endl;
                    file.saveData("Transferred: " + to_string(transferAmount) + " from Account " + to_string(a1.getAccountId()) + " to Account " + to_string(a2.getAccountId()));
                }
                else
                    cout << "Transfer failed!" << endl;
                break;
            }
            case 13:
            {
                cout << "Enter transaction ID to delete: ";
                int id;
                if (!(cin >> id))  {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid ID!" << endl;
                    break;
                }
                bool found = false;
                for (auto it = transactions.begin(); it != transactions.end(); ++it)  {
                    if (it->getTransactionId() == id)  {
                        found=true;
                        if(!it->isProcessed())  {
                            if(it->cancel())  
                                cout<<"Pending transaction cancelled successfully!"<<endl;
                            else
                                cout<<"Transaction is already cancelled!"<<endl;
                            break;
                        }
                        Account* acc=nullptr;
                        if(it->getAccountId()==a1.getAccountId())
                            acc=&a1;
                        else if(it->getAccountId()==a2.getAccountId())
                            acc=&a2;
                        if(acc && acc->reverseTransaction(it->getAmount(), it->getType()))  {
                            if(it->getType()=="Income")
                                report.removeIncome(it->getAmount());
                            else
                                report.removeExpenses(it->getAmount());
                            transactions.erase(it);
                            cout << "Transaction deleted successfully!" << endl;
                        }
                        else
                            cout << "Unable to delete transaction!" << endl;
                        break;
                    }
                }
                if (!found)
                    cout << "Transaction not found!" << endl;
                break;
            }
            case 14:
                addNewTransaction(transactions, transactionQueue, a1, a2, c1, report);
                break;
            case 15:
            {
                int id;
                string date, type, categoryName, description;
                double amount;
                cout << "Enter transaction ID to update: ";
                if (!(cin >> id))  {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid ID!" << endl;
                    break;
                }
                Transaction* found = findTransactionById(transactions, id);
                if(found==nullptr)  {
                    cout << "Transaction not found!" << endl;
                    break;
                }
                cout << "Enter new date (DD-MM-YYYY): ";
                cin >> date;
                cout << "Enter new type (Income/Expense): ";
                cin >> type;
                cout << "Enter new category: ";
                cin >> categoryName;
                cout << "Enter new amount: ";
                if (!(cin >> amount))  {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid amount!" << endl;
                    break;
                }
                cout << "Enter new description: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, description);
                found->updateDetails(date, type, categoryName, amount, description);
                break;
            }
            case 16:
                processTransactionQueue(transactionQueue, transactions, a1, a2, report);
                break;
            case 17:
            {
                string categoryName;
                cout << "Enter category to filter: ";
                cin >> categoryName;
                filterTransactionsByCategory(transactions, categoryName);
                break;
            }
            case 18:
                sortTransactionsByAmount(transactions);
                break;
            case 19:
                generateTransactionSummary(transactions);
                break;
            case 20:
                generateExceptionReport(transactions);
                break;
            case 21:
                file.saveBinaryData(transactions);
                break;
            case 22:
                file.loadBinaryData(transactions);
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 9);
    return 0;
}