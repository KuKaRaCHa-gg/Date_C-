#include <iostream>
#include <string>

using namespace std;

#include "Operation.h"

int main(int argc, char *argv[]) {
    // 01/10/2010, "Retrait distributeur", -1200
    // 02/10/2010, "Remise de chèque", 458
    // date actuelle, "Remise espèces", 1000
    Operation op1(1, 10, 2010, "Retrait distributeur", -1200.00);
    Operation op2(2, 10, 2010, "Remise de chèque", 458.00);
    Operation op3("Remise espèces", 1000.00);
    cout << "Nombre d'opérations créées : " << Operation::getCompteur() << endl;
	cout << "affichage des opérations :" << endl;
	op1.afficher();
	op2.afficher();
	op3.afficher();

    
    return 0;
}
