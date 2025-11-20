#include "Zaposlenik.h"
#include <iostream>

using namespace std;

Zaposlenik::Zaposlenik(int oib, const string& ime, const string& uloga)
    : OIB(oib), ime(ime), uloga(uloga) {}

int Zaposlenik::getOIB() const {
    return OIB;
}

string Zaposlenik::getIme() const {
    return ime;
}

string Zaposlenik::getUloga() const {
    return uloga;
}

