#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

class IRezervare {
public:
    virtual int calculeazaDurata() const = 0;
    virtual double calculeazaPret() const = 0;
    virtual string getTip() const = 0;
    virtual ~IRezervare() {}
};

class Rezervare : public IRezervare {
protected:
    string numeClient;
    string dataOra;
    int nrPersoane;
public:
    Rezervare(string nume, string data, int nr) : numeClient(nume), dataOra(data), nrPersoane(nr) {}
    string getNume() const { return numeClient; }
    string getData() const { return dataOra; }
    int getNrPers() const { return nrPersoane; }
};

class RezervareZilnica : public Rezervare {
public:
    RezervareZilnica(string n, string d, int p) : Rezervare(n, d, p) {}
    string getTip() const override { return "Zilnica"; }
    int calculeazaDurata() const override { return 2; }
    double calculeazaPret() const override { 
        if (nrPersoane <= 2) return 50.0;
        return 50.0 + (nrPersoane - 2) * 20.0;
    }
};

class RezervareEvenimentSpecial : public Rezervare {
public:
    RezervareEvenimentSpecial(string n, string d, int p) : Rezervare(n, d, p) {}
    string getTip() const override { return "Special"; }
    int calculeazaDurata() const override { return 5; }
    double calculeazaPret() const override { 
        return 200.0 + (calculeazaDurata() - 4) * 50.0; 
    }
};

class RezervareGrupMare : public Rezervare {
public:
    RezervareGrupMare(string n, string d, int p) : Rezervare(n, d, p) {}
    string getTip() const override { return "Grup"; }
    int calculeazaDurata() const override { return 3; }
    double calculeazaPret() const override { 
        double pret = 500.0;
        if (nrPersoane > 20) pret += (nrPersoane - 20) * 10.0;
        return pret;
    }
};

class RezervareVIP : public Rezervare {
public:
    RezervareVIP(string n, string d, int p) : Rezervare(n, d, p) {}
    string getTip() const override { return "VIP"; }
    int calculeazaDurata() const override { return 4; }
    double calculeazaPret() const override { return 1000.0; }
};


void creazaFisier(string numeFisier) {
    ofstream f(numeFisier);
    if (f.is_open()) {
        f << "Zilnica TudorPopescu 2025-02-27_19:00 4" << endl;
        f << "Special VasileIon 2025-03-01_18:00 12" << endl;
        f << "Grup ElenaRadu 2025-03-05_14:00 25" << endl;
        f << "VIP MariaIonescu 2025-03-10_20:00 5" << endl;
        f.close();
        cout << "Fisierul " << numeFisier << " a fost creat cu succes.\n";
    }
}

int main() {
    string numeFisier = "rezervari.txt";
    
    creazaFisier(numeFisier);

    vector<Rezervare*> lista;
    ifstream fisier(numeFisier);

    if (!fisier) {
        cout << "Eroare la deschiderea fisierului pentru citire!" << endl;
        return 1;
    }

    string tip, nume, data;
    int nr;

    while (fisier >> tip >> nume >> data >> nr) {
        if (tip == "Zilnica") lista.push_back(new RezervareZilnica(nume, data, nr));
        else if (tip == "Special") lista.push_back(new RezervareEvenimentSpecial(nume, data, nr));
        else if (tip == "Grup") lista.push_back(new RezervareGrupMare(nume, data, nr));
        else if (tip == "VIP") lista.push_back(new RezervareVIP(nume, data, nr));
    }
    fisier.close();

    cout << "\nTIP\t\tCLIENT\t\tPERS.\tPRET TOTAL\n" << endl;

    for (size_t i = 0; i < lista.size(); i++) {
        cout << lista[i]->getTip() << "\t\t";
        cout << lista[i]->getNume() << "\t";
        cout << lista[i]->getNrPers() << "\t";
        cout << lista[i]->calculeazaPret() << " lei" << endl;
    }

    for (size_t i = 0; i < lista.size(); i++) {
        delete lista[i];
    }

    return 0;
}