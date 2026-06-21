#include "transaction.h"
using std::string;



transaction::transaction(string t ,double m ,string c,string d):type(t),montant(m),categorie(c),description(d){}

string transaction::get_type() const{
    return type;
}
double transaction::get_montant() const{
    return montant;
}
string transaction::get_categorie() const{
    return categorie;
}
string transaction::get_description() const{
    return description;
}
