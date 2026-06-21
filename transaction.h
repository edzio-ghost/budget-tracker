#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class transaction {
    private:
        std::string type;
        double montant;
        std::string categorie;
        std::string description;

    public:
        transaction(std::string t, double m, std::string c, std::string d);

        std::string get_type() const;
        double get_montant() const;
        std::string get_categorie() const;
        std::string get_description() const;
};

#endif