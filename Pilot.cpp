#include "Pilot.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <cstdio>
#include <string>

using namespace std;

Pilot::Pilot(int oib, const string& ime, const string& uloga,
             int satiLeta, const string& tipAviona)
    : Zaposlenik(oib, ime, uloga), satiLeta(satiLeta), tipAviona(tipAviona) {}

void Pilot::DodajZaposlenika() {
    cout << "Unesi OIB: ";
    cin >> OIB;
    cin.ignore();
    cout << "Unesi ime: ";
    getline(std::cin, ime);
    uloga = "Pilot";
    cout << "Unesi sate leta: ";
    cin >> satiLeta;
    cin.ignore();
    cout << "Unesi tip aviona: ";
    getline(std::cin, tipAviona);

    SpremiUDatoteku();
}

void Pilot::AzurirajZaposlenika() {
    int trazeniOIB;
    cout << "Unesi OIB pilota za azuriranje: ";
    cin >> trazeniOIB;
    cin.ignore();

    ifstream ulaz("piloti.txt");
    ofstream izlaz("temp.txt");
    bool pronaden = false;

    if (!ulaz.is_open() || !izlaz.is_open()) {
        cerr << "Greska pri otvaranju datoteka!" << endl;
        return;
    }

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string oibStr, imeStr, satiStr, tipStr;

        getline(ss, oibStr, ',');
        getline(ss, imeStr, ',');
        getline(ss, satiStr, ',');
        getline(ss, tipStr, ',');

        int oib;
		stringstream ssOIB(oibStr);
		ssOIB >> oib;


        if (oib == trazeniOIB) {
            pronaden = true;
            cout << "Unesi novo ime: ";
            getline(cin, ime);
            cout << "Unesi nove sate leta: ";
            cin >> satiLeta;
            cin.ignore();
            cout << "Unesi novi tip aviona: ";
            getline(cin, tipAviona);

            izlaz << oib << "," << ime << "," << satiLeta << "," << tipAviona << "\n";
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("piloti.txt");
    rename("temp.txt", "piloti.txt");

    if (pronaden)
        cout << "Pilot uspjesno azuriran.\n";
    else
        cout << "Pilot s tim OIB-om nije pronaden.\n";
}

void Pilot::IzbrisiZaposlenika() {
    int trazeniOIB;
    cout << "Unesi OIB pilota za brisanje: ";
    cin >> trazeniOIB;
    cin.ignore();

    ifstream ulaz("piloti.txt");
    ofstream izlaz("temp.txt");
    bool obrisan = false;

    if (!ulaz.is_open() || !izlaz.is_open()) {
        cerr << "Greska pri otvaranju datoteka!" << endl;
        return;
    }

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
            // ne pisemo ovaj redak u novu datoteku (preskacemo)
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("piloti.txt");
    rename("temp.txt", "piloti.txt");

    if (obrisan)
        cout << "Pilot uspjesno obrisan.\n";
    else
        cout << "Pilot s tim OIB-om nije pronaden.\n";
}

void Pilot::IspisiCertifikatePilota() {
    int trazeniOIB;
    cout << "Unesi OIB pilota za ispis certifikata: ";
    cin >> trazeniOIB;

    ifstream ulaz("piloti.txt");
    string linija;
    bool pronaden = false;

    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string oibStr, imeStr, satiStr, tipStr;

        getline(ss, oibStr, ',');
        getline(ss, imeStr, ',');
        getline(ss, satiStr, ',');
        getline(ss, tipStr, ',');

        int oib;
		stringstream ssOIB(oibStr);
		ssOIB >> oib;

        if (oib == trazeniOIB) {
            pronaden = true;
            cout << "Certifikat pilota za upravljanje tipom aviona: " << tipStr << endl;
            break;
        }
    }

    if (!pronaden)
        cout << "Pilot nije pronaðen." << endl;

    ulaz.close();
}


void Pilot::EvidentirajSatePilota() {
    int trazeniOIB, trajanje;
    cout << "Unesi OIB pilota za evidentiranje sati: ";
    cin >> trazeniOIB;
    cout << "Unesi trajanje leta (u minutama): ";
    cin >> trajanje;

    ifstream ulaz("piloti.txt");
    ofstream izlaz("temp.txt");
    string linija;
    bool pronaden = false;

    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string oibStr, imeStr, satiStr, tipStr;

        getline(ss, oibStr, ',');
        getline(ss, imeStr, ',');
        getline(ss, satiStr, ',');
        getline(ss, tipStr, ',');

        int oib;
		stringstream ssOIB(oibStr);
		ssOIB >> oib;
		
		int satiLeta;
		stringstream ssSati(satiStr);
		ssSati >> satiLeta;
       

        if (oib == trazeniOIB) {
            pronaden = true;
            satiLeta += trajanje; // dodajemo sate
            izlaz << oib << "," << imeStr << "," << satiLeta << "," << tipStr << "\n";
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("piloti.txt");
    rename("temp.txt", "piloti.txt");

    if (pronaden)
        cout << "Sati leta uspješno evidentirani.\n";
    else
        cout << "Pilot s tim OIB-om nije pronaðen.\n";
}


void Pilot::PrikaziZaposlenika() const {
    cout << "Pilot: " << ime << " | OIB: " << OIB
              << " | Sati leta: " << satiLeta
              << " | Tip aviona: " << tipAviona << std::endl;
}

void Pilot::SpremiUDatoteku() const {
    ofstream dat("piloti.txt", ios::app);
    if (dat.is_open()) {
        dat << OIB << "," << ime << "," << satiLeta << "," << tipAviona << "\n";
        dat.close();
    } else {
        std::cerr << "Greška pri otvaranju datoteke!\n";
    }
}

void Pilot::PrikaziSvePilote() {
    ifstream dat("piloti.txt");
    string linija;

    cout << "--- Popis pilota ---\n";

    while (getline(dat, linija)) {
        stringstream ss(linija);
        string oib, ime, sati, tip;

        getline(ss, oib, ',');
        getline(ss, ime, ',');
        getline(ss, sati, ',');
        getline(ss, tip, ',');

        cout << "OIB: " << oib
                  << " | Ime: " << ime
                  << " | Sati leta: " << sati
                  << " | Tip aviona: " << tip << std::endl;
    }
}

