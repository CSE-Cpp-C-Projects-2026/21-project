#include <iostream>
#include <fstream>
#include <string>
using namespace std;
class Budget {
        private:
            int budgetID;
            string category;
            double budgetLimit;
            double amountSpent;

        public:
            Budget()
            {
                budgetID = 0;
                category = "";
                budgetLimit = 0;
                amountSpent = 0;
            }
            Budget(int id, string cat, double limit)
            {
                budgetID = id;
                category = cat;
                budgetLimit = limit;
                amountSpent = 0;
            }
             void addExpense(double amount)–
            {
                amountSpent += amount;
                if (amountSpent > budgetLimit)
                 {
                    cout << "Warning! Budget exceeded!" << endl;
                }
            }
            void displayBudget()
            {
                cout << "Budget ID: " << budgetID << endl;
                cout << "Category: " << category << endl;
                cout << "Budget Limit: " << budgetLimit << endl;
                cout << "Amount Spent: " << amountSpent << endl;
                cout << "Remaining Budget: " << budgetLimit - amountSpent << endl;
            }
};

class Savings {
    private:
        double savingsGoal;
        double currentSavings;
    public:
        Savings()
        {
            savingsGoal = 0;
            currentSavings == 0;
        }
        Savings(double goal)
        {
            savingsGoal = goal;

        }
        void addSavings(double amount)
        {
            if (amount > 0)
            {
                currentSavings += amount;
                cout << "Savings added successfully!" << endl;
            }
            else
            {
                cout << "Invalid amount!" << endl;
            }
        }
        void displaySavings()
        {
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
        ReportGenerator()
        {
            totalIncome = 0;
            totalExpenses = 0;
            totalSavings = 0;
        }
        void addIncome(double amount)
        {
            if (amount > 0)
            totalIncome += amount;
        }
        void addExpenses(double amount)
        {
            if (amount > 0)
            totalExpenses += amount;
        }  
        void addSavings(double amount)
        {

            if (amount > 0)
            totalSavings += amount;
        }  
        void generateReport()
        {
            cout << "\n===== Financial Report =====" << endl;
            cout << "Total Income: " << totalIncome << endl;
            cout << "Total Expenses: " << totalExpenses << endl;
            cout << "Total Savings: " << totalSavings << endl;
            cout << "Remaining Balance: " << totalIncome - totalExpenses << endl;
            cout << "Net Savings: " << totalIncome - totalExpenses << endl;
            cout << " ==============================" << endl;
        }
};
class FileManager {
    private:
        string filename;
    public:
        FileManager()
        {
            filename = "finance_data.txt";
        }
        void saveData(string data)
        {
            ofstream file(filename, ios::app);
            if (file.is_open())
            {
                file << data << endl;
                file.close();
                cout << "Data saved successfully!" << endl;
            }
            else 
            {
                cout << "Unable to open file!" << endl;
            }
        }
        void readData()
        {
            ifstream file(filename);
            string line;
            if (file.is_open())
            {
                cout << "\n===== SAVED FINANCIAL DATA =====" << endl;
                while (getline(file, line))
                {
                    cout << line << endl;
                }
                file.close();
            }
            else
            {
                cout << "No saved data found!" << endl;
            }
        }
        void clearData()
        {
            ofstream file(filename, ios::trunc);
            if (file.is_open())
            {
                file.close();
                cout << "All saved data cleared!" << endl;
            }
            else 
            {
                cout << "Unable to clear file!" << endl;
            }
        }
};
int main() {
    int choice;
    double amount;
    Budget budget(101, "General", 10000);
    Savings savings(20000);
    ReportGenerator report;
    FileManager file;
    do 
    {
        cout << "\n===== PERSONAL FINANCE MANAGEMENT SYSTEM =====" << endl;
        cout << "1. Add Budget Expense" << endl;
        cout << "2. Add Savings" << endl;
        cout << "3. Display Budget Details" << endl;
        cout << "4. Display Savings Details" << endl;
        cout << "5. Generate Financial Report" << endl;
        cout << "6. Save Financial Data" << endl;
        cout << "7. View Saved Data" << endl;
        cout << "8. Clear Saved Data" << endl;
        cout << "9. Exit" << endl;
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter expense amount: ";
                cin >> amount;
                if (amount > 0)
                {
                    budget.addExpense(amount);
                    report.addExpenses(amount);
                    file.saveData("Expense: " + to_string(amount));
                }
                else
                {
                    cout << "Invalid amount!" << endl;
                }

                break;
            case 2:
               cout << "Enter savings amount: ";
                cin >> amount;
                if (amount > 0)
                {
                    savings.addSavings(amount);
                    report.addSavings(amount);
                    file.saveData("Savings: " + to_string(amount));
                }
                else
                {
                    cout << "Invalid amount!" << endl;
                }
                break;
            case 3:
                budget.displayBudget();
                break;
            case 4:
                savings.displaySavings();
                break;      
            case 5:
                report.generateReport();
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
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 9);
    return 0;
}







        
          