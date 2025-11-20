#include "ZracnaLuka.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdio> 
using namespace std;

ZracnaLuka::ZracnaLuka(const string& icao, const string& naziv,
                       const string& grad, const string& drzava)
    : oznakaICAO(icao), naziv(naziv), grad(grad), drzava(drzava) {}

void ZracnaLuka::DodajZracnuLuku() {
    cout << "Unesi ICAO oznaku: ";
    getline(cin >> ws, oznakaICAO);
    cout << "Unesi naziv zracne luke: ";
    getline(cin, naziv);
    cout << "Unesi grad: ";
    getline(cin, grad);
    cout << "Unesi drzavu: ";
    getline(cin, drzava);

    SpremiUDatoteku();
}

void ZracnaLuka::AzurirajZracnuLuku() {
    string trazenaOznaka;
    cout << "Unesi ICAO oznaku zracne luke za azuriranje: ";
    getline(cin >> ws, trazenaOznaka);

    ifstream ulaz("zracne_luke.txt");
    ofstream izlaz("temp.txt");
    bool pronadena = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string icaoStr, nazivStr, gradStr, drzavaStr;

        getline(ss, icaoStr, ',');
        getline(ss, nazivStr, ',');
        getline(ss, gradStr, ',');
        getline(ss, drzavaStr, ',');

        if (icaoStr == trazenaOznaka) {
            pronadena = true;
            cout << "Unesi novi naziv: ";
            getline(cin, naziv);
            cout << "Unesi novi grad: ";
            getline(cin, grad);
            cout << "Unesi novu drzavu: ";
            getline(cin, drzava);

            izlaz << icaoStr << "," << naziv << "," << grad << "," << drzava << "\n";
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("zracne_luke.txt");
    rename("temp.txt", "zracne_luke.txt");

    if (pronadena)
        cout << "Zracna luka azurirana.\n";
    else
        cout << "Nema zracne luke s tom ICAO oznakom.\n";
}

void ZracnaLuka::IzbrisiZracnuLuku() {
    string trazenaOznaka;
    cout << "Unesi ICAO oznaku zracne luke za brisanje: ";
    getline(cin >> ws, trazenaOznaka);

    ifstream ulaz("zracne_luke.txt");
    ofstream izlaz("temp.txt");
    bool obrisana = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string icaoStr;
        getline(ss, icaoStr, ',');

        if (icaoStr == trazenaOznaka) {
            obrisana = true;
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("zracne_luke.txt");
    rename("temp.txt", "zracne_luke.txt");

    if (obrisana)
        cout << "Zracna luka obrisana.\n";
    else
        cout << "Nema zracne luke s tom ICAO oznakom.\n";
}


void ZracnaLuka::PrikaziZracnuLuku() const {
    cout << "Zracna luka " << naziv
         << " | ICAO: " << oznakaICAO
         << " | Grad: " << grad
         << " | Drzava: " << drzava << endl;
}

void ZracnaLuka::SpremiUDatoteku() const {
    ofstream dat("zracne_luke.txt", ios::app);
    if (dat.is_open()) {
        dat << oznakaICAO << "," << naziv << "," << grad << "," << drzava << "\n";
        dat.close();
    } else {
        cerr << "Greska pri otvaranju datoteke!" << endl;
    }
}

void ZracnaLuka::PrikaziSveZracneLuke() {
    ifstream dat("zracne_luke.txt");
    string linija;
    cout << "--- Popis zracnih luka ---\n";

    while (getline(dat, linija)) {
        stringstream ss(linija);
        string icao, naziv, grad, drzava;

        getline(ss, icao, ',');
        getline(ss, naziv, ',');
        getline(ss, grad, ',');
        getline(ss, drzava, ',');

        cout << "ICAO: " << icao
             << " | Naziv: " << naziv
             << " | Grad: " << grad
             << " | Drzava: " << drzava << endl;
    }
}

