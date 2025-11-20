#ifndef LET_H
#define LET_H

#include <string>
using namespace std;

class Let {
private:
    int brojLeta;
    string polazisteICAO;
    string odredisteICAO;
    int trajanje; // u minutama
    int pilotOIB; // FK na Pilot
    int avionId;  // FK na Avion
  
	
public:
    Let(int brojLeta = 0, const string& polaziste = "", const string& odrediste = "",
        int trajanje = 0, int pilotOIB = 0, int avionId = 0);
	
    void DodajLet();
    void PrikaziLet() const;
	void AzurirajLet();
	void IzbrisiLet();
	bool ProvjeriPostojanjeLeta(int broj) const;
	
    void SpremiUDatoteku() const;
    static void PrikaziSveLetove();
};

#endif

