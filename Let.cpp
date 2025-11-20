#include "Let.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdio>
using namespace std;

Let::Let(int brojLeta, const string& polaziste, const string& odrediste,
         int trajanje, int pilotOIB, int avionId)
    : brojLeta(brojLeta), polazisteICAO(polaziste), odredisteICAO(odrediste),
      trajanje(trajanje), pilotOIB(pilotOIB), avionId(avionId) {}

bool Let::ProvjeriPostojanjeLeta(int trazeniBroj) const {
    ifstream ulaz("letovi.txt");
    bool pronaden = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string brojStr;

        // Uzimamo broj leta iz linije
        getline(ss, brojStr, ',');

        int broj;
        stringstream ssBroj(brojStr);
        ssBroj >> broj;

        // Provjera postoji li let s traženim brojem
        if (broj == trazeniBroj) {
            pronaden = true;
            break;  // Ako pronaðemo let, izlazimo iz petlje
        }
    }

    ulaz.close();  // Zatvori datoteku

    return pronaden;  // Vraæamo true ako je pronaðeno, inaèe false
}


void Let::DodajLet() {
    cout << "Unesi broj leta: ";
    cin >> brojLeta;
    cin.ignore();
    cout << "Unesi polaziste (ICAO oznaka): ";
    getline(cin, polazisteICAO);
    cout << "Unesi odrediste (ICAO oznaka): ";
    getline(cin, odredisteICAO);
    cout << "Unesi trajanje leta (u minutama): ";
    cin >> trajanje;
    cout << "Unesi OIB pilota: ";
    cin >> pilotOIB;
    cout << "Unesi ID aviona: ";
    cin >> avionId;

    SpremiUDatoteku();
}


void Let::AzurirajLet() {
    int trazeniBroj;
    cout << "Unesi broj leta za azuriranje: ";
    cin >> trazeniBroj;
    cin.ignore();

    ifstream ulaz("letovi.txt");
    ofstream izlaz("temp.txt");
    bool pronaden = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string brojStr, polazisteStr, odredisteStr, trajanjeStr, pilotStr, avionStr;

        getline(ss, brojStr, ',');
        getline(ss, polazisteStr, ',');
        getline(ss, odredisteStr, ',');
        getline(ss, trajanjeStr, ',');
        getline(ss, pilotStr, ',');
        getline(ss, avionStr, ',');

        int broj;
        stringstream ssBroj(brojStr);
        ssBroj >> broj;

        if (broj == trazeniBroj) {
            pronaden = true;
            cout << "Unesi novo polaziste (ICAO): ";
            getline(cin, polazisteICAO);
            cout << "Unesi novo odrediste (ICAO): ";
            getline(cin, odredisteICAO);
            cout << "Unesi novo trajanje (u minutama): ";
            cin >> trajanje;
            cout << "Unesi novi OIB pilota: ";
            cin >> pilotOIB;
            cout << "Unesi novi ID aviona: ";
            cin >> avionId;

            izlaz << broj << "," << polazisteICAO << "," << odredisteICAO << ","
                  << trajanje << "," << pilotOIB << "," << avionId << "\n";
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("letovi.txt");
    rename("temp.txt", "letovi.txt");

    if (pronaden)
        cout << "Let uspjesno azuriran.\n";
    else
        cout << "Let s tim brojem nije pronaden.\n";
}

void Let::IzbrisiLet() {
    int trazeniBroj;
    cout << "Unesi broj leta za brisanje: ";
    cin >> trazeniBroj;
    cin.ignore();

    ifstream ulaz("letovi.txt");
    ofstream izlaz("temp.txt");
    bool obrisan = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string brojStr;
        getline(ss, brojStr, ',');

        int broj;
        stringstream ssBroj(brojStr);
        ssBroj >> broj;

        if (broj == trazeniBroj) {
            obrisan = true;
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("letovi.txt");
    rename("temp.txt", "letovi.txt");

    if (obrisan)
        cout << "Let uspjesno obrisan.\n";
    else
        cout << "Let s tim brojem nije pronaden.\n";
}

void Let::PrikaziLet() const {
    cout << "Let " << brojLeta
         << " | Polaziste: " << polazisteICAO
         << " | Odrediste: " << odredisteICAO
         << " | Trajanje: " << trajanje << " min"
         << " | Pilot OIB: " << pilotOIB
         << " | Avion ID: " << avionId << endl;
}

void Let::SpremiUDatoteku() const {
    ofstream dat("letovi.txt", ios::app);
    if (dat.is_open()) {
        dat << brojLeta << "," << polazisteICAO << "," << odredisteICAO << ","
            << trajanje << "," << pilotOIB << "," << avionId << "\n";
        dat.close();
    } else {
        cerr << "Greska pri otvaranju datoteke!" << endl;
    }
}

void Let::PrikaziSveLetove() {
    ifstream dat("letovi.txt");
    string linija;
    cout << "--- Popis letova ---\n";

    while (getline(dat, linija)) {
        stringstream ss(linija);
        string broj, polaziste, odrediste, trajanjeStr, pilot, avion;

        getline(ss, broj, ',');
        getline(ss, polaziste, ',');
        getline(ss, odrediste, ',');
        getline(ss, trajanjeStr, ',');
        getline(ss, pilot, ',');
        getline(ss, avion, ',');

        cout << "Broj leta: " << broj
             << " | Polaziste: " << polaziste
             << " | Odrediste: " << odrediste
             << " | Trajanje: " << trajanjeStr << " min"
             << " | Pilot OIB: " << pilot
             << " | Avion ID: " << avion << endl;
    }
}

