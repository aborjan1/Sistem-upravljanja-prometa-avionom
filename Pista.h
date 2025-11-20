#ifndef PISTA_H
#define PISTA_H

#include <string>
using namespace std;

class Pista {
private:
    string oznakaPiste;
    int duljina; 
    string status; 
    string zracnaLukaICAO; 

public:
    Pista(const string& oznaka = "", int duljina = 0, const string& status = "slobodna",
          const string& zracnaLukaICAO = "");
	
    void DodajPistu();
    void PrikaziPistu() const;
	void AzurirajPistu();
	void IzbrisiPistu();
	bool ProvjeriPostojanjePiste(string oznaka) const;
    void SpremiUDatoteku() const;
    static void PrikaziSvePiste();
};

#endif

