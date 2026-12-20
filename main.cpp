#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

struct Provim {
    string lenda;
    int diteMbetur;     // Sa dite kane mbetur deri ne provim
    int veshtiresia;    // Nga 1 (lehte) deri ne 5 (shume veshtire)
    double oreTotale;   // Sa ore ne total duhen per t'u pergatitur
};

int lexoInt(const string& mesazhi, int minVal, int maxVal) {
    int vlera;
    while (true) {
        cout << mesazhi;
        if (cin >> vlera && vlera >= minVal && vlera <= maxVal) {
            return vlera;
        }
        cout << "Hyrje e pavlefshme! Jep nje numer nga " << minVal << " ne " << maxVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double lexoDoublePozitiv(const string& mesazhi) {
    double vlera;
    while (true) {
        cout << mesazhi;
        if (cin >> vlera && vlera > 0.0) {
            return vlera;
        }
        cout << "Hyrje e pavlefshme! Jep nje numer me te madh se 0.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void shtoProvim(vector<Provim>& provimet) {
    Provim p;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nEmri i lendes: ";
    getline(cin, p.lenda);
    if (p.lenda.empty()) {
        p.lenda = "Pa emer";
    }

    p.diteMbetur = lexoInt("Sa dite kane mbetur deri ne provim? ", 0, 3650);
    p.veshtiresia = lexoInt("Veshtiresia (1 - shume lehte, 5 - shume veshtire): ", 1, 5);
    p.oreTotale = lexoDoublePozitiv("Sa ore ne total mendon qe te duhen per mesim? ");

    provimet.push_back(p);
    cout << "Provimi u shtua me sukses!\n";
}

void shfaqPlanin(const vector<Provim>& provimet) {
    if (provimet.empty()) {
        cout << "\nNuk ke shtuar ende asnje provim.\n";
        return;
    }

    cout << "\n=== PLANI YT I MESIMIT ===\n";
    cout << left << setw(20) << "Lenda"
         << setw(10) << "Dite"
         << setw(14) << "Veshtiresia"
         << setw(14) << "Ore Totale"
         << "Ore/Dite\n";
    cout << "---------------------------------------------------------------------\n";

    double totalOreDitore = 0.0;
    int urgjente = 0;

    for (const auto& p : provimet) {
        double oreNeDite = (p.diteMbetur > 0)
            ? (p.oreTotale / p.diteMbetur)
            : p.oreTotale;
        totalOreDitore += oreNeDite;

        cout << left << setw(20) << p.lenda
             << setw(10) << p.diteMbetur
             << setw(14) << (to_string(p.veshtiresia) + "/5")
             << setw(14) << fixed << setprecision(1) << p.oreTotale
             << fixed << setprecision(1) << oreNeDite << " ore/dite";

        if (oreNeDite > 4.0) {
            cout << " [URGENT!]";
            urgjente++;
        } else if (oreNeDite > 2.0) {
            cout << " (Mesatarisht!)";
        }
        cout << endl;
    }

    cout << "---------------------------------------------------------------------\n";
    cout << "Provime gjithsej: " << provimet.size()
         << " | Urgjente: " << urgjente
         << " | Ore totale ne dite: " << fixed << setprecision(1) << totalOreDitore << " ore\n";
}

int kerkoPrioritetin(const vector<Provim>& provimet) {
    if (provimet.empty()) {
        return -1;
    }

    int indeksiMax = 0;
    double scoreMax = -1.0;

    for (size_t i = 0; i < provimet.size(); i++) {
        double diteEfektive = (provimet[i].diteMbetur > 0)
            ? static_cast<double>(provimet[i].diteMbetur)
            : 0.5;
        double score = (provimet[i].veshtiresia * 2.0) / diteEfektive;

        if (score > scoreMax) {
            scoreMax = score;
            indeksiMax = static_cast<int>(i);
        }
    }

    return indeksiMax;
}

int main() {
    vector<Provim> provimet;
    int zgjedhja;

    do {
        cout << "\n1. Shto provim\n";
        cout << "2. Shfaq planin e mesimit\n";
        cout << "3. Shfaq provimin me prioritet me te larte\n";
        cout << "0. Dil\n";
        zgjedhja = lexoInt("Zgjedhja juaj: ", 0, 3);

        if (zgjedhja == 1) {
            shtoProvim(provimet);
        } else if (zgjedhja == 2) {
            shfaqPlanin(provimet);
        } else if (zgjedhja == 3) {
            int idx = kerkoPrioritetin(provimet);
            if (idx == -1) {
                cout << "\nNuk ke shtuar ende asnje provim.\n";
            } else {
                cout << "\nPrioriteti me i larte: " << provimet[idx].lenda
                     << " (" << provimet[idx].diteMbetur << " dite mbetur)\n";
            }
        }
    } while (zgjedhja != 0);

    cout << "Dalje nga programi.\n";
    
    return 0;
}