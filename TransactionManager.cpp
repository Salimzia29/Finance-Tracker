#include "TransactionManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <algorithm>

TransactionManager::TransactionManager() : nextId(1) {}

std::vector<Transaction>::iterator TransactionManager::findTransactionById(int id) {
    for (auto it = transactions.begin(); it != transactions.end(); ++it) {
        if (it->getID() == id) {
            return it;
        }
    }
    return transactions.end();
}

void TransactionManager::addTransaction(const std::string& d, const std::string& t, double money, const std::string& cat, const std::string& descr) {
    std::string normType = toLower(t);
    if (normType != "income" && normType != "expense") {
        std::cout << "\nError: Invalid Transaction Type! Must be 'Expense' or 'Income'.\n";
        return;
    }

    transactions.emplace_back(nextId, trim(d), normType, money, trim(cat), trim(descr));
    nextId++;
    std::cout << "\nTransaction Added Successfully!\n";
}

void TransactionManager::viewAllTransactions() const {
    if (transactions.empty()) {
        std::cout << "\nNo Transactions to Display\n";
        return;
    }
        
    std::cout << "\n=============  All Transactions  ===========\n";
    for (const auto& transaction : transactions) {
        transaction.Display();
    }
    std::cout << "===============     END     ===============\n";
}

void TransactionManager::loadFromFile(const std::string& file) {
    std::ifstream input(file);
    transactions.clear();

    int maxid = 0;
    int lineNumber = 0;

    if (!input.is_open()) {
        std::cout << "Data file not found. A new one will be created automatically.\n";
        return;
    }

    std::string line;
    while (std::getline(input, line)) {
        lineNumber++;
        if (trim(line).empty()) continue;

        std::stringstream ss(line);
        std::string idStr, date, type, amountStr, category, description;

        if (!(std::getline(ss, idStr, '|') &&
              std::getline(ss, date, '|') &&
              std::getline(ss, type, '|') &&
              std::getline(ss, amountStr, '|') &&
              std::getline(ss, category, '|') &&
              std::getline(ss, description))) {
            std::cerr << "Corrupted line bypassed at line: " << lineNumber << "\n";
            continue;
        }

        try {
            int id = std::stoi(trim(idStr));
            double amount = std::stod(trim(amountStr));
            maxid = std::max(maxid, id);

            transactions.emplace_back(id, trim(date), toLower(type), amount, trim(category), trim(description));
        } catch (const std::exception&) {
            std::cerr << "Invalid format conversion skipped at line: " << lineNumber << "\n";
        }
    }
    nextId = transactions.empty() ? 1 : maxid + 1;
}
    
void TransactionManager::saveToFile(const std::string& file) const {
    std::ofstream output(file, std::ios::trunc);
    if (!output.is_open()) {
        std::cerr << "Error: Could not open file to write transactions.\n";
        return;
    }

    for (const auto& tx : transactions) {
        output << tx.getID() << "|"
               << tx.getDate() << "|"
               << tx.getType() << "|"
               << tx.getAmount() << "|"
               << tx.getCategory() << "|"
               << tx.getDescription() << "\n";
    }
}

void TransactionManager::generateSummary() const {
    double total_Income = 0.0;
    double total_Expense = 0.0;
    
    if (transactions.empty()) {
        std::cout << "\nNo Financial Summary to Display\n";
        return;
    }

    for (const auto& tx : transactions) {
        if (tx.getType() == "income") {
            total_Income += tx.getAmount();
        } else if (tx.getType() == "expense") {
            total_Expense += tx.getAmount();
        }
    }
    
    double netBalance = total_Income - total_Expense;
    
    std::cout << "\n===== Financial Summary =====\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Total Income:    $" << total_Income << "\n";
    std::cout << "Total Expenses:  $" << total_Expense << "\n";
    std::cout << "-------------------------\n";
    std::cout << "Net Balance:     $" << netBalance << "\n";
    std::cout << "-------------------------\n";
}

void TransactionManager::deleteTransaction(const std::string& file){
    int id = 0;
    std::cout << "\nEnter Transaction ID to Delete: ";
    std::cin >> id;
    if (std::cin.fail()) {
        std::cout << "\nInvalid Transaction ID\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }
    
    auto it = findTransactionById(id);
    if (it != transactions.end()) {
        std::cout << "\nTransaction Found\n";
        it->Display();
        
        char confirmation;
        std::cout << "\nAre you sure you want to delete this transaction? (y/n): ";
        std::cin >> confirmation;
        
        if (confirmation == 'Y' || confirmation == 'y') {
            transactions.erase(it);
            saveToFile(file);
            std::cout << "Transaction Deleted Successfully\n";
        } else {
            std::cout << "Deletion Cancelled\n";
        }
    } else {
        std::cout << "\nTransaction ID " << id << " Not Found\n";
    }
}

void TransactionManager::editTransaction(const std::string& file) {
    int ID = 0;
    std::cout << "\nEnter ID To Edit Transaction: ";
    std::cin >> ID;
    if (std::cin.fail()) {
        std::cout << "\nInvalid Transaction ID!\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    auto it = findTransactionById(ID);
    if (it != transactions.end()) {
        std::cout << "\nCurrent Transaction Details\n";
        it->Display();
        
        std::cout << "\n1. Date\n2. Amount\n3. Category\n4. Description\n0. Exit\n";
        std::cout << "Which field do you want to edit?: ";
        int choice;
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cout << "\nInvalid Choice\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear stream buffer

        switch (choice) {
            case 1: {
                std::string newDate;
                std::cout << "Enter new date (YYYY-MM-DD): ";
                std::getline(std::cin, newDate);
                it->setDate(trim(newDate));
                break;
            }
            case 2: {
                double newAmount;
                std::cout << "Enter new Amount: ";
                std::cin >> newAmount;
                if (std::cin.fail() || newAmount < 0) {
                    std::cout << "\nInvalid Amount\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    return;
                }
                it->setAmount(newAmount);
                break;
            }
            case 3: {
                std::string newCategory;
                std::cout << "Enter new Category: ";
                std::getline(std::cin, newCategory);
                it->setCategory(trim(newCategory));
                break;
            }
            case 4: {
                std::string newDescription;
                std::cout << "Enter new Description: ";
                std::getline(std::cin, newDescription);
                it->setDescription(trim(newDescription));
                break;
            }
            case 0:
                std::cout << "\nEdit Cancelled\n";
                return;
            default:
                std::cout << "\nInvalid Choice! Edit Cancelled\n";
                return;
        }
        saveToFile(file);
        std::cout << "\nTransaction Updated and Saved Successfully\n";
    } else {
        std::cout << "\nTransaction ID " << ID << " Not Found\n";
    }
}

void TransactionManager::viewByCategory(const std::string& category) const {
    std::cout << "\nTransactions in Category: " << category << "\n";
    bool found = false;
    for (const auto& transaction : transactions) {
        if (toLower(transaction.getCategory()) == toLower(category)) {
            transaction.Display();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No Transactions Found in category: " << category << "\n";
    }
    std::cout << "----------------------------------------\n";
}

void TransactionManager::viewByDateRange(const std::string& startDate, const std::string& endDate) const {
    std::cout << "\nTransactions From " << startDate << " to " << endDate << "\n";
    bool found = false;
    for (const auto& transaction : transactions) {
        if (transaction.getDate() >= startDate && transaction.getDate() <= endDate) {
            transaction.Display();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No Transactions Found in range " << startDate << " to " << endDate << "\n";
    }
    std::cout << "----------------------------------------\n";
}

std::string TransactionManager::trim(const std::string& s) const {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end = s.find_last_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    return s.substr(start, end - start + 1);
}

std::string TransactionManager::toLower(std::string t) const {
    std::transform(t.begin(), t.end(), t.begin(), ::tolower);
    return trim(t);
}
