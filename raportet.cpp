// Pjesa 4: tabela, statistikat, renditja dhe raporti mbi mesataren
#include <iostream>
#include <iomanip>   // per setw dhe setprecision (formatimi i tabeles)
#include "paga.h"
using namespace std;

void shfaqTabelen(const Punetori punetoret[], int numri) {
    if (numri == 0) {
        cout << "Nuk ka punetore ne liste." << endl;
        return;
    }

    cout << fixed << setprecision(2);   // 2 shifra pas presjes
    cout << left << setw(4) << "Nr" << setw(20) << "Emri" << setw(20) << "Pozita"
         << right << setw(6) << "Ore" << setw(10) << "Bruto" << setw(10) << "Neto" << endl;
    cout << "----------------------------------------------------------------------" << endl;

    for (int i = 0; i < numri; i++) {
        cout << left << setw(4) << (i + 1) << setw(20) << punetoret[i].emri
             << setw(20) << punetoret[i].pozita
             << right << setw(6) << punetoret[i].oret
             << setw(10) << llogaritBruto(punetoret[i])
             << setw(10) << llogaritNeto(punetoret[i]) << endl;
    }
}

void shfaqStatistikat(const Punetori punetoret[], int numri) {
    if (numri == 0) {
        cout << "Nuk ka punetore ne liste." << endl;
        return;
    }

    double totaliBruto = 0;
    double totaliNeto = 0;
    int meIPaguari = 0;
    int meIPaPaguari = 0;

    for (int i = 0; i < numri; i++) {
        totaliBruto = totaliBruto + llogaritBruto(punetoret[i]);
        totaliNeto = totaliNeto + llogaritNeto(punetoret[i]);

        if (llogaritNeto(punetoret[i]) > llogaritNeto(punetoret[meIPaguari])) {
            meIPaguari = i;
        }
        if (llogaritNeto(punetoret[i]) < llogaritNeto(punetoret[meIPaPaguari])) {
            meIPaPaguari = i;
        }
    }

    cout << fixed << setprecision(2);
    cout << "Numri i punetoreve: " << numri << endl;
    cout << "Totali bruto: " << totaliBruto << " EUR" << endl;
    cout << "Totali neto: " << totaliNeto << " EUR" << endl;
    cout << "Paga mesatare neto: " << totaliNeto / numri << " EUR" << endl;
    cout << "Me i paguari: " << punetoret[meIPaguari].emri
         << " (" << llogaritNeto(punetoret[meIPaguari]) << " EUR)" << endl;
    cout << "Me pak i paguari: " << punetoret[meIPaPaguari].emri
         << " (" << llogaritNeto(punetoret[meIPaPaguari]) << " EUR)" << endl;
}

// Rendit punëtorët nga paga neto më e lartë te më e ulëta (bubble sort)
void renditPunetoret(Punetori punetoret[], int numri) {
    for (int i = 0; i < numri - 1; i++) {
        for (int j = 0; j < numri - 1 - i; j++) {
            if (llogaritNeto(punetoret[j]) < llogaritNeto(punetoret[j + 1])) {
                // ndërrojmë vendet e dy punëtorëve
                Punetori pjesaPerkohshme = punetoret[j];
                punetoret[j] = punetoret[j + 1];
                punetoret[j + 1] = pjesaPerkohshme;
            }
        }
    }
    cout << "Punetoret u renditen sipas pagave neto." << endl;
}

// Shfaq vetëm punëtorët që kanë pagë neto mbi mesataren
void shfaqMbiMesataren(const Punetori punetoret[], int numri) {
    if (numri == 0) {
        cout << "Nuk ka punetore ne liste." << endl;
        return;
    }

    double totali = 0;
    for (int i = 0; i < numri; i++) {
        totali = totali + llogaritNeto(punetoret[i]);
    }
    double mesatarja = totali / numri;

    cout << fixed << setprecision(2);
    cout << "Paga mesatare neto: " << mesatarja << " EUR" << endl;
    cout << "Punetoret me page mbi mesataren:" << endl;

    int numruesi = 0;
    for (int i = 0; i < numri; i++) {
        if (llogaritNeto(punetoret[i]) > mesatarja) {
            cout << "- " << punetoret[i].emri << " (" << llogaritNeto(punetoret[i]) << " EUR)" << endl;
            numruesi++;
        }
    }
    if (numruesi == 0) {
        cout << "Askush (te gjithe kane te njejten page)." << endl;
    }
}
