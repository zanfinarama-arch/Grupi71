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

void kerkoPrioritetin(const vector<Provim>& provimet) {
    if (provimet.empty()) {
        cout << "\nNuk ka te dhena.\n";
        return;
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

    cout << "\n>>> Lenda me prioritetin ME TE LARTE eshte: "
         << provimet[indeksiMax].lenda
         << " (" << provimet[indeksiMax].diteMbetur
         << " dite mbetur, veshtiresia "
         << provimet[indeksiMax].veshtiresia << "/5)\n";
}



int main() {
    vector<Provim> provimet;
    int zgjedhja = -1;

    do {
        cout << "\n=== SMART EXAM PLANNER ===\n";
        cout << "1. Shto nje provim\n";
        cout << "2. Shfaq planin ditor te mesimit\n";
        cout << "3. Trego cila lende eshte prioriteti #1\n";
        cout << "0. Dil\n";

        cout << "Zgjedhja: ";

        // Validimi i hyrjes se perdoruesit
        if (!(cin >> zgjedhja)) {
            if (cin.eof()) {
                return 0;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Gabim! Vendosni nje numer nga 0 deri ne 3.\n";

            zgjedhja = -1;
            continue;
        }

        switch (zgjedhja) {
            case 1:
                shtoProvim(provimet);
                break;

            case 2:
                shfaqPlanin(provimet);
                break;

            case 3:
                kerkoPrioritetin(provimet);
                break;

            case 0:
                cout << "Suksese ne provime!\n";
                break;

            default:
                cout << "Zgjedhje e gabuar.\n";
        }

    } while (zgjedhja != 0);

    return 0;
}