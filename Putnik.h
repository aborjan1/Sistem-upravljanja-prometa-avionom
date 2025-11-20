#ifndef PUTNIK_H
#define PUTNIK_H

#include <string>
using namespace std;

class Putnik {
private:
    int OIB;
    string ime;
    string brojPutovnice;

public:
    Putnik(int oib = 0, const string& ime = "", const string& brojPutovnice = "");

    void DodajPutnika();
    void PrikaziPutnika() const;
	void AzurirajPutnika();
	void IzbrisiPutnika();

    void SpremiUDatoteku() const;
    static void PrikaziSvePutnike();
};

#endif

