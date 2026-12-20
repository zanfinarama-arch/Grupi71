#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

struct Provim {
string lenda;
int diteMbetur; // Sa dite kane mbetur deri ne provim
int veshtiresia; // Nga 1 (lehte) deri ne 5 (shume veshtire)
double oreTotale; // Sa ore ne total duhen per t'u pergatitur
};

void shtoProvim(vector<Provim>& provimet) {
Provim p;
cin.ignore();
cout << "\nEmri i lendes: ";
getline(cin, p.lenda);
cout << "Sa dite kane mbetur deri ne provim? ";
cin >> p.diteMbetur;
cout << "Veshtiresia (1 - shume lehte, 5 - shume veshtire): ";
cin >> p.veshtiresia;
cout << "Sa ore ne total mendon qe te duhen per mesim? ";
cin >> p.oreTotale;

provimet.push_back(p);
cout << "Provimi u shtua me sukses!\n";
}

void shfaqPlanin(const vector<Provim>& provimet) {
if (provimet.empty()) {
cout << "\nNuk ke shtuar ende asnje provim.\n";
return;
}
cout << "\n===PLANI YT I MESIMIT ===:\n";
cout << left << setw(20) << "Lenda" 
     << setw(10) << "Dite Mbetur" 
     << setw(14) << "Veshtiresia" 
     << setw(14) << "Ore Totale"
     << "Ore/Dite\n";
cout << "-------------------------------------------------------------\n";

double totalOreDitotr = 0.0;
int urgjente = 0;

for (const auto& p : provimet) {
    double oreNeDite = (p.diteMbetur > 0) ? (p.oreTotale / p.diteMbetur) : p.oreTotale;
    totalOreDitotr += oreNeDite;
    
    cout << left << setw(20) << p.lenda 
         << setw(10) << p.diteMbetur 
         << setw(14) << (to_string(p.veshtiresia) + "/5") 
         << setw(14) << fixed << setprecision(1) << p.oreTotale
         << fixed << setprecision(1) << oreNeDite << "ore/dite";

    if (oreNeDite > 4.0) {
        cout << " (Urgjente!)";
        urgjente++;
    } else if (oreNeDite > 2.0) {
        cout << " (Mesatarisht!)";
    }
    cout << endl;
}
cout << "-------------------------------------------------------------\n";
cout << "Provime gjithsej: " << provimet.size()
     << " |  Urgjente: " << urgjente
     << " |  Ore totale ne dite: " << fixed << setprecision(1) << totalOreDitotr << " ore\n";

}

int main() {
    vector<Provim> provimet;
    int zgjedhja;

    do {
        cout << "\n1. Shto provim\n";
        cout << "2. Shfaq planin e mesimit\n";
        cout << "0. Dil\n";
        cout << "Zgjedhja juaj: ";
        cin >> zgjedhja;

        if (zgjedhja == 1) {
            shtoProvim(provimet);
        } else if (zgjedhja == 2) {
            shfaqPlanin(provimet);
        }
    } while (zgjedhja != 0);

    return 0;
}
