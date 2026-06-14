#include "Transaction.h"
#include <iostream>
#include <iomanip>

Transaction::Transaction(int ID, const std::string& d, const std::string& t, double money, const std::string& cat, const std::string& descr)
    : id(ID), date(d), type(t), amount(money), category(cat), description(descr) {}

int Transaction::getID() const { return id; }
const std::string& Transaction::getDate() const { return date; }
const std::string& Transaction::getType() const { return type; }
double Transaction::getAmount() const { return amount; }
const std::string& Transaction::getDescription() const { return description; }
const std::string& Transaction::getCategory() const { return category; }

void Transaction::setDate(const std::string& newDate) { date = newDate; }
void Transaction::setAmount(double newAmount) { amount = newAmount; }
void Transaction::setCategory(const std::string& newCategory) { category = newCategory; }
void Transaction::setDescription(const std::string& newDescription) { description = newDescription; }

void Transaction::Display() const {
    std::cout << "------------------------------------------\n";
    std::cout << "Transaction ID: " << id << "\n";
    std::cout << "Date          : " << date << "\n";
    std::cout << "Type          : " << type << "\n";
    std::cout << "Amount        : $" << std::fixed << std::setprecision(2) << amount << "\n";
    std::cout << "Category      : " << category << "\n";
    std::cout << "Description   : " << description << "\n";
    std::cout << "------------------------------------------\n";
}
