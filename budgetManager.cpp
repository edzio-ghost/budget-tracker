#include "budgetManager.h"
#include <iostream>
#include <fstream>

using std::cout;
using std::endl;
using std::string;

void BudgetManager::addTransaction(const transaction& t){
    if(t.get_montant()<0)
       throw std::invalid_argument("Le montant ne peux pas etre negatif");
    liste.push_back(t);
}

void BudgetManager::displayAll() const{
    if(liste.empty()){
        throw std::runtime_error("Aucune transaction trouver ");
    }
    for(size_t i = 0; i < liste.size(); i++){
        cout << i + 1 << ". " << liste[i].get_type() << " | "
             << liste[i].get_montant() << " | " << liste[i].get_categorie() << " | "
             << liste[i].get_description() << endl;
    }
}

double BudgetManager::displayBalance() const{
    if(liste.empty())
       throw std::runtime_error("Erreur:pas de donnees pour calculer le solde!");
    double solde = 0;
    for(const auto& t : liste){
        if(t.get_type() == "revenu")
            solde += t.get_montant();
        else
            solde -= t.get_montant();
    }
    return solde;
}

void BudgetManager::displayByCategory() const{
    if(liste.empty())
        throw std::runtime_error("Aucune transaction trouver");
    
    for(const auto& t : liste){
        cout << "Categorie: " << t.get_categorie() 
             << " | Type: " << (t.get_type() == "revenu" ? "Positif" : "Negatif")
             << " | Montant: " << t.get_montant() << endl;
    }
}

void BudgetManager::removeTransaction(int index) {
    if (index < 0 || index >= (int)liste.size()) {
        throw std::out_of_range("Erreur : L'index de la transaction est invalide.");
    }
    liste.erase(liste.begin() + index);
}

void BudgetManager::saveToFile(const string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Impossible de creer le fichier de sauvegarde.");}
    for (const auto& t : liste) {
        file << t.get_type() << ";" << t.get_montant() << ";"
             << t.get_categorie() << ";" << t.get_description() << "\n";
    }
}

void BudgetManager::loadFromFile(const string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Erreur : Impossible d'ouvrir le fichier : " + filename);
    }

    liste.clear();
    string line;
    while (std::getline(file, line)) {
        size_t p1 = line.find(';');
        size_t p2 = line.find(';', p1 + 1);
        size_t p3 = line.find(';', p2 + 1);
        if (p3 == string::npos) continue;

        string type = line.substr(0, p1);
        double montant = std::stod(line.substr(p1 + 1, p2 - p1 - 1));
        string categorie = line.substr(p2 + 1, p3 - p2 - 1);
        string description = line.substr(p3 + 1);

        liste.push_back(transaction(type, montant, categorie, description));
    }
}