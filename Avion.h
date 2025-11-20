#ifndef AVION_H
#define AVION_H

#include <string>
using namespace std;

class Avion {
private:
    int id;
    string model;
    int kapacitet;
    bool status; 

public:
    Avion(int id = 0, const string& model = "", int kapacitet = 0, bool status = true);

    void DodajAvion();
    void PrikaziAvion() const;
	void AzurirajAvion();
	void IzbrisiAvion();
	
    void SpremiUDatoteku() const;
    static void PrikaziSveAvione();
};

#endif

