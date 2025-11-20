#include "Rezervacija.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdio>
using namespace std;

Rezervacija::Rezervacija(int id, int putnikOIB, int brojLeta, const string& sjedalo,
                         const string& status, const string& datum, double cijena)
    : id(id), putnikOIB(putnikOIB), brojLeta(brojLeta),
      sjedalo(sjedalo), status(status), datum(datum), cijena(cijena) {}

void Rezervacija::DodajRezervaciju() {
    cout << "Unesi ID rezervacije: ";
    cin >> id;
    cout << "Unesi OIB putnika: ";
    cin >> putnikOIB;
    cout << "Unesi broj leta: ";
    cin >> brojLeta;
    cin.ignore();
    cout << "Unesi broj sjedala (npr. 12A): ";
    getline(cin, sjedalo);
    cout << "Unesi status (potvrdena/otkazana): ";
    getline(cin, status);
    cout << "Unesi datum rezervacije (dd.mm.gggg): ";
    getline(cin, datum);
    cout << "Unesi cijenu: ";
    cin >> cijena;

    SpremiUDatoteku();
}
void Rezervacija::OtkaziRezervaciju() {
    int trazeniID;
    cout << "Unesi ID rezervacije za otkazivanje: ";
    cin >> trazeniID;
    cin.ignore();

    ifstream ulaz("rezervacije.txt");
    ofstream izlaz("temp.txt");
    bool otkazana = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string idStr;
        getline(ss, idStr, ',');

        int id;
        stringstream ssID(idStr);
        ssID >> id;

        if (id == trazeniID) {
            otkazana = true;
            // ne upisujemo ovaj redak › "otkazano"
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("rezervacije.txt");
    rename("temp.txt", "rezervacije.txt");

    if (otkazana)
        cout << "Rezervacija je uspjesno otkazana.\n";
    else
        cout << "Rezervacija s tim ID-om nije pronadena.\n";
}

void Rezervacija::SpremiUDatoteku() const {
    ofstream dat("rezervacije.txt", ios::app);
    if (dat.is_open()) {
        dat << id << "," << putnikOIB << "," << brojLeta << ","
            << sjedalo << "," << status << "," << datum << "," << cijena << "\n";
        dat.close();
    } else {
        cerr << "Greska pri otvaranju datoteke!" << endl;
    }
}

void Rezervacija::PrikaziRezervaciju() const {
    cout << "ID: " << id
         << " | Putnik OIB: " << putnikOIB
         << " | Let: " << brojLeta
         << " | Sjedalo: " << sjedalo
         << " | Status: " << status
         << " | Datum: " << datum
         << " | Cijena: " << cijena << " EUR" << endl;
}

void Rezervacija::PrikaziSveRezervacije() {
    ifstream dat("rezervacije.txt");
    string linija;
    cout << "--- Popis rezervacija ---\n";

    while (getline(dat, linija)) {
        stringstream ss(linija);
        string idStr, oibStr, letStr, sjedalo, status, datum, cijenaStr;

        getline(ss, idStr, ',');
        getline(ss, oibStr, ',');
        getline(ss, letStr, ',');
        getline(ss, sjedalo, ',');
        getline(ss, status, ',');
        getline(ss, datum, ',');
        getline(ss, cijenaStr, ',');

        cout << "ID: " << idStr
             << " | Putnik: " << oibStr
             << " | Let: " << letStr
             << " | Sjedalo: " << sjedalo
             << " | Status: " << status
             << " | Datum: " << datum
             << " | Cijena: " << cijenaStr << " EUR" << endl;
    }
}

