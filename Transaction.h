#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction {
private:
    int id;
    std::string date;
    std::string type;
    double amount;
    std::string description;
    std::string category;

public:
    Transaction(int id, const std::string& date, const std::string& type, double amount, const std::string& category, const std::string& description);
    
    // Getters
    int getID() const;
    const std::string& getDate() const;
    const std::string& getType() const;
    double getAmount() const;
    const std::string& getDescription() const;
    const std::string& getCategory() const;
    
    // Setters
    void setDate(const std::string& newDate);
    void setAmount(double newAmount);
    void setCategory(const std::string& newCategory);
    void setDescription(const std::string& newDescription);
    
    void Display() const;
};

#endif // TRANSACTION_H
