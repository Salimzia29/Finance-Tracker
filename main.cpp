#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include "TransactionManager.h"

const std::string FileName = "/Users/salim/Desktop/C++/Finance Tracker/Finance Tracker/Transaction.csv";

void DisplayMenu() {
    std::cout << "\n===== Personal Finance Tracker =====\n";
    std::cout << "1. Add Transaction\n";
    std::cout << "2. View All Transactions\n";
    std::cout << "3. Edit Transaction\n";
    std::cout << "4. Delete Transaction\n";
    std::cout << "5. Generate Financial Summary\n";
    std::cout << "6. Filter By Category\n";
    std::cout << "7. Filter By Date Range\n";
    std::cout << "0. Exit\n";
    std::cout << "====================================\n";
    std::cout << "Enter your choice: ";
}

int main(int argc, const char* argv[]) {
    TransactionManager Manager;
    Manager.loadFromFile(FileName);
    int choice;
    
    while (true) {
        DisplayMenu();
        
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\nInvalid Input. Please enter a number.\n";
            continue;
        }
        
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1: {
                std::string Date, Type, Description, Category;
                double amount;
                
                std::cout << "Enter Date (YYYY-MM-DD): ";
                std::getline(std::cin, Date);
                
                std::cout << "Enter Type (Expense / Income): ";
                std::getline(std::cin, Type);
                
                std::cout << "Enter Amount: $";
                if (!(std::cin >> amount)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid numeric input for amount.\n";
                    break;
                }
                if (amount < 0) {
                    std::cout << "Amount cannot be negative.\n";
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }
                
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                
                std::cout << "Enter Category: ";
                std::getline(std::cin, Category);
                
                std::cout << "Enter Description: ";
                std::getline(std::cin, Description);
                
                Manager.addTransaction(Date, Type, amount, Category, Description);
                Manager.saveToFile(FileName);
                break;
            }
            case 2:
                Manager.viewAllTransactions();
                break;
            case 3:
                Manager.editTransaction(FileName);
                break;
            case 4:
                Manager.deleteTransaction(FileName);
                break;
            case 5:
                Manager.generateSummary();
                break;
            case 6: {
                std::cout << "Enter Category to Filter by: ";
                std::string Category;
                std::getline(std::cin, Category);
                Manager.viewByCategory(Category);
                break;
            }
            case 7: {
                std::string Start_Date, End_Date;
                std::cout << "Enter start date (YYYY-MM-DD): ";
                std::getline(std::cin, Start_Date);
                
                std::cout << "Enter end date (YYYY-MM-DD): ";
                std::getline(std::cin, End_Date);
                
                Manager.viewByDateRange(Start_Date, End_Date);
                break;
            }
            case 0:
                std::cout << "\nProgram Exiting securely....\n";
                return 0;
            default:
                std::cout << "\nInvalid Choice. Select options 0 through 7.\n";
                break;
        }
    }
    return 0;
}
