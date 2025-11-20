#ifndef PLANLETA_H
#define PLANLETA_H

#include <string>
using namespace std;

class PlanLeta {
private:
    int idPlana;
    int brojLeta; 
    int visina;   
    int brzina;   
    string ruta;  

public:
    PlanLeta(int idPlana = 0, int brojLeta = 0, int visina = 0, int brzina = 0, const string& ruta = "");

    void DodajPlanLeta();
    void PrikaziPlanLeta() const;
	void AzurirajPlanLeta();
	void IzbrisiPlanLeta();

    void SpremiUDatoteku() const;
    static void PrikaziSvePlanove();
};

#endif

