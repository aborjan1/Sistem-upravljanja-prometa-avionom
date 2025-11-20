#include "Avion.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdio>

using namespace std;

Avion::Avion(int id, const string& model, int kapacitet, bool status)
    : id(id), model(model), kapacitet(kapacitet), status(status) {}

void Avion::DodajAvion() {
    cout << "Unesi ID aviona: ";
    cin >> id;
    cin.ignore();
    cout << "Unesi model: ";
    getline(cin, model);
    cout << "Unesi kapacitet: ";
    cin >> kapacitet;
    cout << "Status (1 = aktivan, 0 = neaktivan): ";
    cin >> status;

    SpremiUDatoteku();
}
void Avion::AzurirajAvion() {
    int trazeniID;
    cout << "Unesi ID aviona za azuriranje: ";
    cin >> trazeniID;
    cin.ignore();

    ifstream ulaz("avioni.txt");
    ofstream izlaz("temp.txt");
    bool pronaden = false;

    string linija;
    while (getline(ulaz, linija)) {
        stringstream ss(linija);
        string idStr, modelStr, kapacitetStr, statusStr;

        getline(ss, idStr, ',');
        getline(ss, modelStr, ',');
        getline(ss, kapacitetStr, ',');
        getline(ss, statusStr, ',');

        int id;
        stringstream ssID(idStr);
        ssID >> id;

        if (id == trazeniID) {
            pronaden = true;
            cout << "Unesi novi model: ";
            getline(cin, model);
            cout << "Unesi novi kapacitet: ";
            cin >> kapacitet;
            cout << "Status (1 = aktivan, 0 = neaktivan): ";
            cin >> status;

            izlaz << id << "," << model << "," << kapacitet << "," << status << "\n";
        } else {
            izlaz << linija << "\n";
        }
    }

    ulaz.close();
    izlaz.close();

    remove("avioni.txt");
    rename("temp.txt", "avioni.txt");

    if (pronaden)
        cout << "Avion uspjesno azuriran.\n";
    else
        cout << "Avion s tim ID-om nije pronaden.\n";
}

void Avion::IzbrisiAvion() {
    int trazeniID;
    cout << "Unesi ID aviona za brisanje: ";
    cin >> trazeniID;
    cin.ignore();

    ifstream ulaz("avioni.txt");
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

    remove("avioni.txt");
    rename("temp.txt", "avioni.txt");

    if (obrisan)
        cout << "Avion uspjesno obrisan.\n";
    else
        cout << "Avion s tim ID-om nije pronaden.\n";
}
void Avion::PrikaziAvion() const {
    cout << "Avion ID: " << id
         << " | Model: " << model
         << " | Kapacitet: " << kapacitet
         << " | Status: " << (status ? "Aktivan" : "Neaktivan") << endl;
}

void Avion::SpremiUDatoteku() const {
    ofstream dat("avioni.txt", ios::app);
    if (dat.is_open()) {
        dat << id << "," << model << "," << kapacitet << "," << status << "\n";
        dat.close();
    } else {
        cerr << "Greska pri otvaranju datoteke!" << endl;
    }
}

void Avion::PrikaziSveAvione() {
    ifstream dat("avioni.txt");
    string linija;
    cout << "--- Popis aviona ---\n";

    while (getline(dat, linija)) {
        stringstream ss(linija);
        string id, model, kapacitet, statusStr;

        getline(ss, id, ',');
        getline(ss, model, ',');
        getline(ss, kapacitet, ',');
        getline(ss, statusStr, ',');

        cout << "ID: " << id
             << " | Model: " << model
             << " | Kapacitet: " << kapacitet
             << " | Status: " << (statusStr == "1" ? "Aktivan" : "Neaktivan") << endl;
    }
}

