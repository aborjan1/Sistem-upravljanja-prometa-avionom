#ifndef KONTROLORLETA_H
#define KONTROLORLETA_H

#include "Zaposlenik.h"
#include "Let.h"
#include "Pista.h"

#include <string>

using namespace std;

class KontrolorLeta : public Zaposlenik {
private:
    string smjena;
    string toranj;
    string nivoOvlasti;

public:
    KontrolorLeta(int oib = 0, const string& ime = "", const string& uloga = "Kontrolor Leta",
                  const string& smjena = "", const string& toranj = "", const string& nivoOvlasti = "");

    void DodajZaposlenika() override;
    void AzurirajZaposlenika() override;
    void IzbrisiZaposlenika() override;
    void PrikaziZaposlenika() const override;
	void DodijeliPistu(int brojLeta, string oznakaPiste);
	void EvidentirajPovreduPravila();

    void SpremiUDatoteku() const;
    static void PrikaziSveKontrolore();
};

#endif


