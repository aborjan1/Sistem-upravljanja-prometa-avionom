#include "Pista.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdio> 
using namespace std;

Pista::Pista(const string& oznaka, int duljina, const string& status, const string& zracnaLukaICAO)
    : oznakaPiste(oznaka), duljina(duljina), status(status), zracnaLukaICAO(zracnaLukaICAO) {}

bool Pista::ProvjeriPostojanjePiste(string trazenaOznaka) const {
    ifstream ulaz("piste.txt");
    bool pronaden = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string oznakaStr;

        // Ispisuj oznaku iz linije
        getline(ss, oznakaStr, ',');

        if (oznakaStr == trazenaOznaka) {
            pronaden = true;
            break;  // Ako je pronaðena, izlazimo iz petlje jer ne treba dalje tražiti
        }
    }

    ulaz.close();  // Zatvori datoteku

    return pronaden;  // Ako je pronaðeno, vraæamo true, inaèe false
}

void Pista::DodajPistu() {
    cout << "Unesi oznaku piste (npr. 09L, 27R): ";
    getline(cin >> ws, oznakaPiste);
    cout << "Unesi duljinu piste (u metrima): ";
    cin >> duljina;
    cin.ignore();
    cout << "Unesi status piste (slobodna/zauzeta): ";
    getline(cin, status);
    cout << "Unesi ICAO oznaku zracne luke: ";
    getline(cin, zracnaLukaICAO);

    SpremiUDatoteku();
}


void Pista::AzurirajPistu() {
    string trazenaOznaka;
    cout << "Unesi oznaku piste za azuriranje: ";
    getline(cin >> ws, trazenaOznaka);

    ifstream ulaz("piste.txt");
    ofstream izlaz("temp.txt");
    bool pronadena = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string oznakaStr, duljinaStr, statusStr, icaoStr;

        getline(ss, oznakaStr, ',');
        getline(ss, duljinaStr, ',');
        getline(ss, statusStr, ',');
        getline(ss, icaoStr, ',');

        if (oznakaStr == trazenaOznaka) {
            pronadena = true;
            cout << "Unesi novu duljinu piste (u metrima): ";
            cin >> duljina;
            cin.ignore();
            cout << "Unesi novi status (slobodna/zauzeta): ";
            getline(cin, status);
            cout << "Unesi novu ICAO oznaku zracne luke: ";
            getline(cin, zracnaLukaICAO);

            izlaz << oznakaStr << "," << duljina << "," << status << "," << zracnaLukaICAO << "\n";
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("piste.txt");
    rename("temp.txt", "piste.txt");

    if (pronadena)
        cout << "Pista uspjesno azurirana.\n";
    else
        cout << "Pista s tom oznakom nije pronadena.\n";
}

void Pista::IzbrisiPistu() {
    string trazenaOznaka;
    cout << "Unesi oznaku piste za brisanje: ";
    getline(cin >> ws, trazenaOznaka);

    ifstream ulaz("piste.txt");
    ofstream izlaz("temp.txt");
    bool obrisana = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string oznakaStr;
        getline(ss, oznakaStr, ',');

        if (oznakaStr == trazenaOznaka) {
            obrisana = true;
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("piste.txt");
    rename("temp.txt", "piste.txt");

    if (obrisana)
        cout << "Pista uspjesno obrisana.\n";
    else
        cout << "Pista s tom oznakom nije pronadena.\n";
}

void Pista::PrikaziPistu() const {
    cout << "Pista: " << oznakaPiste
         << " | Duljina: " << duljina << "m"
         << " | Status: " << status
         << " | Zracna luka: " << zracnaLukaICAO << endl;
}

void Pista::SpremiUDatoteku() const {
    ofstream dat("piste.txt", ios::app);
    if (dat.is_open()) {
        dat << oznakaPiste << "," << duljina << "," << status << "," << zracnaLukaICAO << "\n";
        dat.close();
    } else {
        cerr << "Greska pri otvaranju datoteke!" << endl;
    }
}

void Pista::PrikaziSvePiste() {
    ifstream dat("piste.txt");
    string linija;
    cout << "--- Popis pista ---\n";

    while (getline(dat, linija)) {
        stringstream ss(linija);
        string oznaka, duljinaStr, status, icao;

        getline(ss, oznaka, ',');
        getline(ss, duljinaStr, ',');
        getline(ss, status, ',');
        getline(ss, icao, ',');

        cout << "Oznaka: " << oznaka
             << " | Duljina: " << duljinaStr << "m"
             << " | Status: " << status
             << " | Zracna luka: " << icao << endl;
    }
}

