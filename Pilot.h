#ifndef PILOT_H
#define PILOT_H

#include "Zaposlenik.h"
#include <string>

using namespace std;

class Pilot : public Zaposlenik {
private:
    int satiLeta;
    string tipAviona;

public:
    Pilot(int oib = 0, const string& ime = "", const string& uloga = "Pilot",
          int satiLeta = 0, const string& tipAviona = "");

    void DodajZaposlenika() override;
    void AzurirajZaposlenika() override;
    void IzbrisiZaposlenika() override;
    void PrikaziZaposlenika() const override;
	void IspisiCertifikatePilota();
	void EvidentirajSatePilota();
	
    void SpremiUDatoteku() const;
    static void PrikaziSvePilote();
};

#endif

