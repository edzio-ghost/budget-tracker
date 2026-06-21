Gestionnaire de budget
Ce programme permet de gérer vos finances personnelles directement depuis votre terminal. Il aide à suivre vos revenus et vos dépenses, à catégoriser vos opérations et à garder un œil sur votre solde en temps réel.

Fonctionnalités:
-Ajouter des revenus ou des dépenses.

-Lister toutes vos transactions.

-Consulter votre solde actuel.

-Trier les transactions par catégorie.

-Supprimer une transaction existante.

-Sauvegarder et charger vos données depuis un fichier.

Utilisation:

Une fois le programme lancé, un menu s'affiche pour vous guider. Il suffit de taper le numéro de l'action que vous souhaitez réaliser.

Lors de l'ajout d'une transaction, le programme vous demandera le type, le montant et une catégorie obligatoire.

La description est optionnelle ; vous pouvez simplement appuyer sur Entrée pour passer ce champ.

Le programme est protégé contre les erreurs de saisie : si vous faites une erreur, il vous expliquera comment corriger votre entrée.

Installation et lancement
Pour utiliser ce programme, vous devez d'abord le compiler. Dans votre terminal, placez-vous dans le dossier du projet et tapez la commande suivante :

Bash:

g++ main.cpp budgetManager.cpp transaction.cpp -o budgetTracker
Ensuite, lancez l'application avec :

Sur Windows : budgetTracker.exe

Sur Mac ou Linux : ./budgetTracker