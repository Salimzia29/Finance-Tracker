#ifndef TRANSACTION_MANAGER_H
#define TRANSACTION_MANAGER_H

#include <vector>
#include <string>
#include "Transaction.h"

class TransactionManager {
private:
    std::vector<Transaction> transactions;
    int nextId;
    std::vector<Transaction>::iterator findTransactionById(int id);

public:
    TransactionManager();

    void addTransaction(const std::string& date, const std::string& type, double amount, const std::string& category, const std::string& description);
    void viewAllTransactions() const;
    void generateSummary() const;

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    void deleteTransaction(const std::string& filename);
    void editTransaction(const std::string& filename);

    void viewByCategory(const std::string& category) const;
    void viewByDateRange(const std::string& startDate, const std::string& endDate) const;

    // Helper utilities
    std::string trim(const std::string& s) const;
    std::string toLower(std::string t) const;
};

#endif // TRANSACTION_MANAGER_H
