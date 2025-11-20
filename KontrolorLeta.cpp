#include "KontrolorLeta.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdio>
using namespace std;

KontrolorLeta::KontrolorLeta(int oib, const string& ime, const string& uloga,
                             const string& smjena, const string& toranj, const string& nivoOvlasti)
    : Zaposlenik(oib, ime, uloga), smjena(smjena), toranj(toranj), nivoOvlasti(nivoOvlasti) {}

void KontrolorLeta::DodajZaposlenika() {
    cout << "Unesi OIB: ";
    cin >> OIB;
    cin.ignore();
    cout << "Unesi ime: ";
    getline(cin, ime);
    uloga = "Kontrolor Leta";
    cout << "Unesi smjenu: ";
    getline(cin, smjena);
    cout << "Unesi toranj: ";
    getline(cin, toranj);
    cout << "Unesi nivo ovlasti: ";
    getline(cin, nivoOvlasti);

    SpremiUDatoteku();
}

void KontrolorLeta::AzurirajZaposlenika() {
    int trazeniOIB;
    cout << "Unesi OIB kontrolora za azuriranje: ";
    cin >> trazeniOIB;
    cin.ignore();

    ifstream ulaz("kontrolori.txt");
    ofstream izlaz("temp.txt");
    bool pronaden = false;

    if (!ulaz.is_open() || !izlaz.is_open()) {
        cerr << "Greska pri otvaranju datoteka!" << endl;
        return;
    }

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string oibStr, imeStr, toranjStr, smjenaStr, nivoOvlastiStr;

        getline(ss, oibStr, ',');
        getline(ss, imeStr, ',');
        getline(ss, toranjStr, ',');
        getline(ss, smjenaStr, ',');
		getline(ss, nivoOvlastiStr, ',');
		
        int oib;
        stringstream ssOIB(oibStr);
        ssOIB >> oib;

        if (oib == trazeniOIB) {
            pronaden = true;
            cout << "Unesi novo ime: ";
            getline(cin, ime);
            cout << "Unesi novi toranj: ";
            getline(cin, toranj);
            cout << "Unesi novu smjenu: ";
            getline(cin, smjena);
			cout << "Unesi novi nivo ovlasti: ";
            getline(cin, nivoOvlasti);
            izlaz << oib << "," << ime << "," << toranj << "," << smjena << "," << nivoOvlasti << "\n";
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("kontrolori.txt");
    rename("temp.txt", "kontrolori.txt");

    if (pronaden)
        cout << "Kontrolor uspjesno azuriran.\n";
    else
        cout << "Kontrolor s tim OIB-om nije pronaden.\n";
}

void KontrolorLeta::IzbrisiZaposlenika() {
    int trazeniOIB;
    cout << "Unesi OIB kontrolora za brisanje: ";
    cin >> trazeniOIB;
    cin.ignore();

    ifstream ulaz("kontrolori.txt");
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
            // preskoci zapis
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("kontrolori.txt");
    rename("temp.txt", "kontrolori.txt");

    if (obrisan)
        cout << "Kontrolor uspjesno obrisan.\n";
    else
        cout << "Kontrolor s tim OIB-om nije pronaden.\n";
}

void KontrolorLeta::DodijeliPistu(int brojLeta, string oznakaPiste) {
    Let let;
    Pista pista;

    if (let.ProvjeriPostojanjeLeta(brojLeta) && pista.ProvjeriPostojanjePiste(oznakaPiste)) {
        cout << "Dodjeljujem pistu " << oznakaPiste << " letu " << brojLeta << endl;

        // Ovdje bi trebalo pohraniti podatke u datoteku
        ofstream dat("dodijeljene_piste.txt", ios::app);
        if (dat.is_open()) {
            dat << "Let " << brojLeta << " dodijeljen pisti " << oznakaPiste << "\n";
            dat.close();
        } else {
            cerr << "Greška pri otvaranju datoteke!" << endl;
        }
    } else {
        cout << "Let ili pista s tim ID-om ne postoji!" << endl;
    }
}
void KontrolorLeta::EvidentirajPovreduPravila() {
    Let let;
    int brojLeta;
    cout << "Unesite broj leta za povredu pravila: ";
    cin >> brojLeta;
    // Provjeri postoji li let
    if (let.ProvjeriPostojanjeLeta(brojLeta)) {
        cout << "Evidentiramo povredu pravila za let broj " << brojLeta << endl;
        
        // Pohrana povrede pravila u datoteku
        ofstream dat("povrede_pravila.txt", ios::app);
        if (dat.is_open()) {
            dat << "Let " << brojLeta << " je prekršio pravila\n";
            dat.close();
        } else {
            cerr << "Greška pri otvaranju datoteke!" << endl;
        }
    } else {
        cout << "Let s tim brojem ne postoji!" << endl;
    }
}


void KontrolorLeta::PrikaziZaposlenika() const {
    cout << "Kontrolor: " << ime << " | OIB: " << OIB
              << " | Smjena: " << smjena
              << " | Toranj: " << toranj
              << " | Nivo ovlasti: " << nivoOvlasti << endl;
}

void KontrolorLeta::SpremiUDatoteku() const {
    ofstream dat("kontrolori.txt", ios::app);
    if (dat.is_open()) {
        dat << OIB << "," << ime << "," << smjena << "," << toranj << "," << nivoOvlasti << "\n";
        dat.close();
    } else {
        cerr << "Greška pri otvaranju datoteke!\n";
    }
}

void KontrolorLeta::PrikaziSveKontrolore() {
    ifstream dat("kontrolori.txt");
    string linija;
    cout << "--- Popis kontrolora leta ---\n";

    while (getline(dat, linija)) {
        stringstream ss(linija);
        string oib, ime, smjena, toranj, ovlasti;

        getline(ss, oib, ',');
        getline(ss, ime, ',');
        getline(ss, smjena, ',');
        getline(ss, toranj, ',');
        getline(ss, ovlasti, ',');

        cout << "OIB: " << oib
                  << " | Ime: " << ime
                  << " | Smjena: " << smjena
                  << " | Toranj: " << toranj
                  << " | Nivo ovlasti: " << ovlasti << endl;
    }
}

