#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>

using namespace std;

#include "Operation.h"

// Initialisation des membres statiques
int Operation::compteur = 0;
int Operation::nbOpEnCours = 0;

// Constructeur avec libellé et montant
Operation::Operation(string libelle, float montant)
    : numero(++compteur), date(), libelle(libelle), montant(montant) {
    nbOpEnCours++;
}

// Constructeur avec date, libellé et montant
Operation::Operation(int j, int m, int a, string libelle, float montant)
    : numero(++compteur), date(j, m, a), libelle(libelle), montant(montant) {
    nbOpEnCours++;
}

// Destructeur
Operation::~Operation() {
    nbOpEnCours--;
}

// Méthodes statiques
int Operation::getCompteur() {
    return compteur;
}

int Operation::getNbOpEnCours() {
    return nbOpEnCours;
}

// Accesseurs
int Operation::getNumero() {
    return numero;
}

Date Operation::getDate() {
    return date;
}

string Operation::getLibelle() {
    return libelle;
}

float Operation::getMontant() {
    return montant;
}

// Affichage
void Operation::afficher() {
    ostringstream oss;
    oss << fixed << setprecision(2) << montant;
    cout << "Opération n°" << numero << " du " << date.format(Numerique)
         << " : " << libelle << " - " << oss.str() << " EUR"
         << " Date: " << date.format(DateLong) << endl;
}
