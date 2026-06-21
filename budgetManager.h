#ifndef BUDGETMANAGER_H
#define BUDGETMANAGER_H

#include <vector>
#include <string>
#include "transaction.h"

class BudgetManager {
private:
    std::vector<transaction> liste;

public:
    void addTransaction(const transaction& t);
    void displayAll() const;
    double displayBalance() const;
    void displayByCategory() const;
    void removeTransaction(int index);

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif