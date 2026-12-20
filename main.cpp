
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

struct Provim {
    string lenda;
    int diteMbetur;
    int veshtiresia;
    double oreTotale;
};

void shtoProvim(vector<Provim>& provimet) {
    Provim p;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nEmri i lendes: ";
    getline(cin, p.lenda);

    cout << "Sa dite kane mbetur deri ne provim? ";
    cin >> p.diteMbetur;

    cout << "Veshtiresia (1-5): ";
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

    cout << "\n=== PLANI YT I MESIMIT ===\n";

    cout << left << setw(20) << "Lenda"
         << setw(12) << "Dite"
         << setw(14) << "Veshtiresia"
         << "Ore/Dite te rekomanduara\n";

    cout << "-------------------------------------------------------------\n";

    for (const auto& p : provimet) {
        double oreNeDite = (p.diteMbetur > 0)
            ? (p.oreTotale / p.diteMbetur)
            : p.oreTotale;

        cout << left << setw(20) << p.lenda
             << setw(12) << p.diteMbetur
             << setw(14) << (to_string(p.veshtiresia) + "/5")
             << fixed << setprecision(1)
             << oreNeDite << " ore/dite";

        if (oreNeDite > 4.0) {
            cout << " [URGENT!]";
        }

        cout << endl;
    }
}

// BLENDIN HAXHIU - Priority calculation
int kerkoPrioritetin(const vector<Provim>& provimet) {
    if (provimet.empty()) {
        return -1;
    }

    int indeksiMax = 0;
    double scoreMax = -1;

    for (size_t i = 0; i < provimet.size(); i++) {
        double score = (provimet[i].veshtiresia * 2.0) /
            (provimet[i].diteMbetur > 0
            ? provimet[i].diteMbetur : 0.5);

        if (score > scoreMax) {
            scoreMax = score;
            indeksiMax = i;
        }
    }

    return indeksiMax;
}

