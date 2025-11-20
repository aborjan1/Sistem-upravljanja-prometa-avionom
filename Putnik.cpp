#include "Putnik.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

Putnik::Putnik(int oib, const string& ime, const string& brojPutovnice)
    : OIB(oib), ime(ime), brojPutovnice(brojPutovnice) {}

void Putnik::DodajPutnika() {
    cout << "Unesi OIB: ";
    cin >> OIB;
    cin.ignore();
    cout << "Unesi ime: ";
    getline(cin, ime);
    cout << "Unesi broj putovnice: ";
    getline(cin, brojPutovnice);

    SpremiUDatoteku();
}
void Putnik::AzurirajPutnika() {
    int trazeniOIB;
    cout << "Unesi OIB putnika za azuriranje: ";
    cin >> trazeniOIB;
    cin.ignore();

    ifstream ulaz("putnici.txt");
    ofstream izlaz("temp.txt");
    bool pronaden = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string oibStr, imeStr, putovnicaStr;

        getline(ss, oibStr, ',');
        getline(ss, imeStr, ',');
        getline(ss, putovnicaStr, ',');

        int oib;
        stringstream ssOIB(oibStr);
        ssOIB >> oib;

        if (oib == trazeniOIB) {
            pronaden = true;
            cout << "Unesi novo ime: ";
            getline(cin, ime);
            cout << "Unesi novi broj putovnice: ";
            getline(cin, brojPutovnice);

            izlaz << oib << "," << ime << "," << brojPutovnice << "\n";
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("putnici.txt");
    rename("temp.txt", "putnici.txt");

    if (pronaden)
        cout << "Putnik uspjesno azuriran.\n";
    else
        cout << "Putnik s tim OIB-om nije pronaden.\n";
}

void Putnik::IzbrisiPutnika() {
    int trazeniOIB;
    cout << "Unesi OIB putnika za brisanje: ";
    cin >> trazeniOIB;
    cin.ignore();

    ifstream ulaz("putnici.txt");
    ofstream izlaz("temp.txt");
    bool obrisan = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string oibStr;
        getline(ss, oibStr, ',');

        int oib;
        stringstream ssOIB(oibStr);
        ssOIB >> oib;

        if (oib == trazeniOIB) {
            obrisan = true;
            // ne pišemo liniju
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("putnici.txt");
    rename("temp.txt", "putnici.txt");

    if (obrisan)
        cout << "Putnik uspjesno obrisan.\n";
    else
        cout << "Putnik s tim OIB-om nije pronaden.\n";
}
void Putnik::PrikaziPutnika() const {
    cout << "Putnik: " << ime << " | OIB: " << OIB
         << " | Putovnica: " << brojPutovnice << endl;
}

void Putnik::SpremiUDatoteku() const {
    ofstream dat("putnici.txt", ios::app);
    if (dat.is_open()) {
        dat << OIB << "," << ime << "," << brojPutovnice << "\n";
        dat.close();
    } else {
        cerr << "Greska pri otvaranju datoteke!" << endl;
    }
}

void Putnik::PrikaziSvePutnike() {
    ifstream dat("putnici.txt");
    string linija;

    cout << "--- Popis putnika ---\n";

    while (getline(dat, linija)) {
        stringstream ss(linija);
        string oib, ime, putovnica;

        getline(ss, oib, ',');
        getline(ss, ime, ',');
        getline(ss, putovnica, ',');

        cout << "OIB: " << oib
             << " | Ime: " << ime
             << " | Putovnica: " << putovnica << endl;
    }
}

