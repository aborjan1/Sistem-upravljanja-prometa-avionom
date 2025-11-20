#ifndef ZRACNALUKA_H
#define ZRACNALUKA_H

#include <string>
using namespace std;

class ZracnaLuka {
private:
    string oznakaICAO;
    string naziv;
    string grad;
    string drzava;

public:
    ZracnaLuka(const string& icao = "", const string& naziv = "",
               const string& grad = "", const string& drzava = "");

    void DodajZracnuLuku();
    void PrikaziZracnuLuku() const;
    void AzurirajZracnuLuku();
	void IzbrisiZracnuLuku();
	

    void SpremiUDatoteku() const;
    static void PrikaziSveZracneLuke();
};

#endif

