#ifndef ZAPOSLENIK_H
#define ZAPOSLENIK_H

#include <string>
using namespace std;
class Zaposlenik {
protected:
    int OIB;
    string ime;
    string uloga;

public:
    Zaposlenik(int oib = 0, const std::string& ime = "", const std::string& uloga = "");
    virtual ~Zaposlenik() {} 

    virtual void DodajZaposlenika() = 0;
    virtual void AzurirajZaposlenika() = 0;
    virtual void IzbrisiZaposlenika() = 0;
    virtual void PrikaziZaposlenika() const = 0;

    int getOIB() const;
    string getIme() const;
    string getUloga() const;
};

#endif

