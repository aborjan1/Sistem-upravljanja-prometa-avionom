#include <iostream>
#include "Pilot.h"
#include "KontrolorLeta.h"
#include "Putnik.h"
#include "Avion.h"
#include "ZracnaLuka.h"
#include "Pista.h"
#include "Let.h"
#include "PlanLeta.h"
#include "Rezervacija.h"
using namespace std;

int main() {
    int izbor;
    do {
        cout << "\n--- Dodavanje i prikaz objekata ---\n";
        cout << "1. Dodaj pilota\n";
        cout << "2. Prikazi sve pilote\n";
        cout << "3. Dodaj kontrolora leta\n";
        cout << "4. Prikazi sve kontrolore\n";
        cout << "5. Dodaj putnika\n";
        cout << "6. Prikazi sve putnike\n";
        cout << "7. Dodaj avion\n";
		cout << "8. Prikazi sve avione\n";
		cout << "9. Dodaj zracnu luku\n";
		cout << "10. Prikazi sve zracne luke\n";
		cout << "11. Dodaj pistu\n";
		cout << "12. Prikazi sve piste\n";
		cout << "13. Dodaj let\n";
		cout << "14. Prikazi sve letove\n";
		cout << "15. Dodaj plan leta\n";
		cout << "16. Prikazi sve planove leta\n";
		cout << "17. Dodaj rezervaciju\n";
		cout << "18. Prikazi sve rezervacije\n";
		
		cout << "\n--- Azuriranje i brisanje objekata ---\n";
		cout << "19. Azuriraj pilota\n";
		cout << "20. Izbrisi pilota\n";
		cout << "21. Azuriraj kontrolora leta\n";
		cout << "22. Izbrisi kontrolora leta\n";
		cout << "23. Azuriraj putnika\n";
		cout << "24. Izbrisi putnika\n";
		cout << "25. Azuriraj avion\n";
		cout << "26. Izbrisi avion\n";
		cout << "27. Azuriraj zracnu luku\n";
		cout << "28. Izbrisi zracnu luku\n";
		cout << "29. Azuriraj pistu\n";
		cout << "30. Izbrisi pistu\n";
		cout << "31. Azuriraj let\n";
		cout << "32. Izbrisi let\n";
		cout << "35. Otkazi rezervaciju\n";
		
		cout << "\n--- Posebne metode objekata ---\n";
		cout << "36. Ispisi certifikate pilota\n";
		cout << "37. Evidentiraj sate leta pilotu\n";
		cout << "38. Dodijeli pistu letovima\n";
		cout << "39. Evidentiraj povredu pravila\n";


        cout << "0. Izlaz\n";
        cout << "Odabir: ";
        cin >> izbor;

        switch (izbor) {
            case 1: {
                Pilot p;
                p.DodajZaposlenika();
                break;
            }
            case 2:
                Pilot::PrikaziSvePilote();
                break;
            case 3: {
    			KontrolorLeta k;
			    k.DodajZaposlenika();
			    break;
			}
			case 4:
			    KontrolorLeta::PrikaziSveKontrolore();
			    break;
			case 5: {
                Putnik putnik;
                putnik.DodajPutnika();
                break;
            }
            case 6:
                Putnik::PrikaziSvePutnike();
                break;
            case 7: {
			    Avion a;
			    a.DodajAvion();
			    break;
			}
			case 8:
			    Avion::PrikaziSveAvione();
			    break;
			case 9: {
			    ZracnaLuka zl;
			    zl.DodajZracnuLuku();
			    break;
			}
			case 10:
		    ZracnaLuka::PrikaziSveZracneLuke();
		    break;
			case 11: {
			    Pista p;
			    p.DodajPistu();
			    break;
			}
			case 12:
			    Pista::PrikaziSvePiste();
			    break;
			case 13: {
			    Let l;
			    l.DodajLet();
			    break;
			}
			case 14:
			    Let::PrikaziSveLetove();
			    break;
			case 15: {
			    PlanLeta pl;
			    pl.DodajPlanLeta();
			    break;
			}
			case 16:
			    PlanLeta::PrikaziSvePlanove();
			    break;
			case 17: {
			    Rezervacija r;
			    r.DodajRezervaciju();
			    break;
			}
			case 18:
			    Rezervacija::PrikaziSveRezervacije();
			    break;

			case 19: {
			    Pilot p;
			    p.AzurirajZaposlenika();
			    break;
			}
			case 20: {
			    Pilot p;
			    p.IzbrisiZaposlenika();
			    break;
			}
			case 21: {
			    KontrolorLeta k;
			    k.AzurirajZaposlenika();
			    break;
			}
			case 22: {
			    KontrolorLeta k;
			    k.IzbrisiZaposlenika();
			    break;
			}
			case 23: {
			    Putnik p;
			    p.AzurirajPutnika();
			    break;
			}
			case 24: {
			    Putnik p;
			    p.IzbrisiPutnika();
			    break;
			}
			case 25: {
			    Avion a;
			    a.AzurirajAvion();
			    break;
			}
			case 26: {
			    Avion a;
			    a.IzbrisiAvion();
			    break;
			}		
			case 27: {
			    ZracnaLuka zl;
			    zl.AzurirajZracnuLuku();
			    break;
			}
			case 28: {
			    ZracnaLuka zl;
			    zl.IzbrisiZracnuLuku();
			    break;
			}
			case 29: {
			    Pista p;
			    p.AzurirajPistu();
			    break;
			}
			case 30: {
			    Pista p;
			    p.IzbrisiPistu();
			    break;
			}
			case 31: {
			    Let l;
			    l.AzurirajLet();
			    break;
			}
			case 32: {
			    Let l;
			    l.IzbrisiLet();
			    break;
			}
			case 35: {
			    Rezervacija r;
			    r.OtkaziRezervaciju();
			    break;
			}
			case 36: {
			    Pilot p;
			    p.IspisiCertifikatePilota();
			    break;
			}
			case 37: {
			    Pilot p;
			    p.EvidentirajSatePilota();
			    break;
			}
			case 38: {
			    KontrolorLeta k;
			    int brojLeta;
			    string oznakaPiste;
			
			    cout << "Unesi broj leta: ";
			    cin >> brojLeta;
			
			    cout << "Unesi oznaku piste: ";
			    cin >> oznakaPiste;
			
			    k.DodijeliPistu(brojLeta, oznakaPiste);  // Pozivamo metodu za dodjelu piste
			    break;
			}
			
			case 39: {
			    KontrolorLeta k;
			    k.EvidentirajPovreduPravila();
			    break;
			}

            case 0:
                std::cout << "Izlaz iz programa.\n";
                break;
            default:
                std::cout << "Nepostojeca opcija.\n";
        }
        system("pause");
    } while (izbor != 0);

    return 0;
}

