#include "PlanLeta.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdio>
using namespace std;

PlanLeta::PlanLeta(int idPlana, int brojLeta, int visina, int brzina, const string& ruta)
    : idPlana(idPlana), brojLeta(brojLeta), visina(visina), brzina(brzina), ruta(ruta) {}

void PlanLeta::DodajPlanLeta() {
    cout << "Unesi ID plana: ";
    cin >> idPlana;
    cout << "Unesi broj leta: ";
    cin >> brojLeta;
    cout << "Unesi visinu leta (u stopama): ";
    cin >> visina;
    cout << "Unesi brzinu krstarenja (u km/h): ";
    cin >> brzina;
    cin.ignore();
    cout << "Unesi rutu (opis): ";
    getline(cin, ruta);

    SpremiUDatoteku();
}


void PlanLeta::AzurirajPlanLeta() {
    int trazeniID;
    cout << "Unesi ID plana za azuriranje: ";
    cin >> trazeniID;
    cin.ignore();

    ifstream ulaz("planovi_leta.txt");
    ofstream izlaz("temp.txt");
    bool pronaden = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string idStr, brojStr, visinaStr, brzinaStr, rutaStr;

        getline(ss, idStr, ',');
        getline(ss, brojStr, ',');
        getline(ss, visinaStr, ',');
        getline(ss, brzinaStr, ',');
        getline(ss, rutaStr, ',');

        int id;
        stringstream ssID(idStr);
        ssID >> id;

        if (id == trazeniID) {
            pronaden = true;
            cout << "Unesi novi broj leta: ";
            cin >> brojLeta;
            cout << "Unesi novu visinu (ft): ";
            cin >> visina;
            cout << "Unesi novu brzinu (km/h): ";
            cin >> brzina;
            cin.ignore();
            cout << "Unesi novu rutu: ";
            getline(cin, ruta);

            izlaz << id << "," << brojLeta << "," << visina << "," << brzina << "," << ruta << "\n";
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("planovi_leta.txt");
    rename("temp.txt", "planovi_leta.txt");

    if (pronaden)
        cout << "Plan leta uspjesno azuriran.\n";
    else
        cout << "Plan nije pronaden.\n";
}

void PlanLeta::IzbrisiPlanLeta() {
    int trazeniID;
    cout << "Unesi ID plana za brisanje: ";
    cin >> trazeniID;
    cin.ignore();

    ifstream ulaz("planovi_leta.txt");
    ofstream izlaz("temp.txt");
    bool obrisan = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string idStr;
        getline(ss, idStr, ',');

        int id;
        stringstream ssID(idStr);
        ssID >> id;

        if (id == trazeniID) {
            obrisan = true;
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("planovi_leta.txt");
    rename("temp.txt", "planovi_leta.txt");

    if (obrisan)
        cout << "Plan leta uspjesno obrisan.\n";
    else
        cout << "Plan nije pronaden.\n";
}

void PlanLeta::PrikaziPlanLeta() const {
    cout << "Plan ID: " << idPlana
         << " | Broj leta: " << brojLeta
         << " | Visina: " << visina << " ft"
         << " | Brzina: " << brzina << " km/h"
         << " | Ruta: " << ruta << endl;
}

void PlanLeta::SpremiUDatoteku() const {
    ofstream dat("planovi_leta.txt", ios::app);
    if (dat.is_open()) {
        dat << idPlana << "," << brojLeta << "," << visina << "," << brzina << "," << ruta << "\n";
        dat.close();
    } else {
        cerr << "Greska pri otvaranju datoteke!" << endl;
    }
}

void PlanLeta::PrikaziSvePlanove() {
    ifstream dat("planovi_leta.txt");
    string linija;
    cout << "--- Popis planova leta ---\n";

    while (getline(dat, linija)) {
        stringstream ss(linija);
        string id, broj, visinaStr, brzinaStr, ruta;

        getline(ss, id, ',');
        getline(ss, broj, ',');
        getline(ss, visinaStr, ',');
        getline(ss, brzinaStr, ',');
        getline(ss, ruta, ',');

        cout << "Plan ID: " << id
             << " | Broj leta: " << broj
             << " | Visina: " << visinaStr << " ft"
             << " | Brzina: " << brzinaStr << " km/h"
             << " | Ruta: " << ruta << endl;
    }
}

