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