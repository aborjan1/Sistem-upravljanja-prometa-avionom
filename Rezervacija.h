#ifndef REZERVACIJA_H
#define REZERVACIJA_H

#include <string>
using namespace std;

class Rezervacija {
private:
    int id;
    int putnikOIB;     
    int brojLeta;      
    string sjedalo;
    string status;
    string datum;
    double cijena;

public:
    Rezervacija(int id = 0, int putnikOIB = 0, int brojLeta = 0,
                const string& sjedalo = "", const string& status = "",
                const string& datum = "", double cijena = 0.0);

    void DodajRezervaciju();
    void PrikaziRezervaciju() const;
	void OtkaziRezervaciju();
    
    void SpremiUDatoteku() const;
    static void PrikaziSveRezervacije();
    
};

#endif

