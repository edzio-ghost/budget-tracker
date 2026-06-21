#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include "budgetManager.h"

using namespace std;

// Fonction pour valider que le texte n'est pas vide et ne contient pas de point-virgule
bool estValide(const string& texte) {
    return !texte.empty() && texte.find(';') == string::npos;
}

// Fonction pour demander le type de transaction
string demanderType() {
    string type;
    while (true) {
        cout << "Type (revenu ou depense) : ";
        cin >> type;
        transform(type.begin(), type.end(), type.begin(), ::tolower);
        if (type == "revenu" || type == "depense") return type;
        cout << "Veuillez entrer revenu ou depense uniquement." << endl;
    }
}

void afficherMenu() {
    cout << "\nMenu :" << endl;
    cout << "1. Ajouter une transaction" << endl;
    cout << "2. Lister les transactions" << endl;
    cout << "3. Consulter le solde" << endl;
    cout << "4. Trier par categorie" << endl;
    cout << "5. Supprimer une transaction" << endl;
    cout << "6. Sauvegarder dans un fichier" << endl;
    cout << "0. Quitter" << endl;
    cout << "Votre choix : ";
}

int main() {
    BudgetManager manager;
    int choix;

    do {
        afficherMenu();
        
        if (!(cin >> choix)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entree invalide." << endl;
            continue;
        }

        try {
            switch(choix) {
                case 1: {
                    string type = demanderType();
                    double mont;
                    cout << "Montant : ";
                    while (!(cin >> mont)) {
                        cout << "Veuillez entrer un nombre valide : ";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    }
                    
                    cin.ignore();
                    string cat, desc;
                    
                    do {
                        cout << "Categorie (obligatoire) : ";
                        getline(cin, cat);
                        if (!estValide(cat)) cout << "Cette categorie est invalide." << endl;
                    } while (!estValide(cat));

                    cout << "Description (optionnelle, pressez entree pour ignorer) : ";
                    getline(cin, desc);
                    if (desc.empty()) desc = "Aucune description";

                    manager.addTransaction(transaction(type, mont, cat, desc));
                    cout << "Transaction enregistree." << endl;
                    break;
                }
                case 2: manager.displayAll(); break;
                case 3: cout << "Solde actuel : " << manager.displayBalance() << " EUR" << endl; break;
                case 4: manager.displayByCategory(); break;
                case 5: {
                    int index;
                    cout << "Numero de la transaction a supprimer : ";
                    cin >> index;
                    manager.removeTransaction(index - 1);
                    cout << "Transaction supprimee." << endl;
                    break;
                }
                case 6: {
                    string file;
                    cout << "Nom du fichier : "; 
                    cin >> file;
                    manager.saveToFile(file);
                    cout << "Sauvegarde terminee." << endl;
                    break;
                }
                case 0: cout << "Fin du programme." << endl; break;
                default: cout << "Option inconnue." << endl;
            }
        } catch (const exception& e) {
            cout << "Erreur : " << e.what() << endl;
        }
    } while(choix != 0);

    return 0;
}