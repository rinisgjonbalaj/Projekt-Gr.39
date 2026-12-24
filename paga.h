#ifndef PAGA_H
#define PAGA_H

#include <string>
using namespace std;

// ---- Konstantet (mund t'i ndryshosh lehtë këtu) ----
const int MAX_PUNETORE = 50;       // sa punëtorë mund të ruajmë
const int ORET_NORMALE = 160;      // orët normale në muaj
const double SHTESA_ORET = 1.5;    // orët shtesë paguhen 1.5 herë më shumë
const double KONTRIBUTI = 0.05;    // kontributi pensional 5%

// Një punëtor
struct Punetori {
    string emri;
    string pozita;
    int oret;            // orët e punuara në muaj
    double pagaPerOre;   // paga për një orë (EUR)
    double bonusi;       // bonusi mujor (EUR), 0 nëse nuk ka
};

// ---- punetoret.cpp (Pjesa 2) ----
string lexoRresht();
string lexoTekst();
bool lexoNumerTePlote(int& numri);
bool lexoNumer(double& numri);
void shtoPunetorin(Punetori punetoret[], int& numri);
int kerkoPunetorin(const Punetori punetoret[], int numri, string emri);
void ndryshoPunetorin(Punetori punetoret[], int numri);
void fshijPunetorin(Punetori punetoret[], int& numri);
void shfaqPunetorin(const Punetori& p);

// ---- llogaritjet.cpp (Pjesa 3) ----
double llogaritBruto(const Punetori& p);
double llogaritKontributin(double bruto);
double llogaritTatimin(double bruto);
double llogaritNeto(const Punetori& p);

// ---- raportet.cpp (Pjesa 4) ----
void shfaqTabelen(const Punetori punetoret[], int numri);
void shfaqStatistikat(const Punetori punetoret[], int numri);
void renditPunetoret(Punetori punetoret[], int numri);
void shfaqMbiMesataren(const Punetori punetoret[], int numri);

#endif
