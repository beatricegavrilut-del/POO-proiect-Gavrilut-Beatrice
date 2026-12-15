#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

class Bilet {
private:
    int cod;
    string film;
    double pret;
    static int nrBilete;

public:
    Bilet() {
        cod = 0;
        film = "Necunoscut";
        pret = 0;
        nrBilete++;
    }

    Bilet(int cod, string film, double pret) {
        this->cod = cod;
        this->film = film;
        this->pret = pret;
        nrBilete++;
    }

    Bilet(const Bilet& b) {
        cod = b.cod;
        film = b.film;
        pret = b.pret;
        nrBilete++;
    }

    ~Bilet() {
        cout << "Bilet distrus!" << endl;
    }

    int getCod() {
        return cod;
    }

    string getFilm() {
        return film;
    }

    double getPret() {
        return pret;
    }

    void setCod(int cod) {
        if (cod > 0)
            this->cod = cod;
    }

    void setFilm(string film) {
        if (film != "")
            this->film = film;
    }

    void setPret(double pret) {
        if (pret >= 0)
            this->pret = pret;
    }

   void afiseaza() {
        cout << "Cod: " << cod << endl;
        cout << "Film: " << film << endl;
        cout << "Pret: " << pret << " lei" << endl;
    }


    void afiseaza(int detalii) {
        afiseaza();
        if (detalii == 1)
            cout << "Bilet cinematograf" << endl;
    }

    static int getNrBilete() {
        return nrBilete;
    }
};

class BiletStandard : public Bilet {
public:
    BiletStandard(int cod, string film, double pret) : Bilet(cod, film, pret) {}

    void afiseaza() {
        cout << "BILET STANDARD" << endl;
        Bilet::afiseaza();
    }
};

class BiletVIP : public Bilet {
public:
    BiletVIP(int cod, string film, double pret) : Bilet(cod, film, pret) {}

    void afiseaza() {
        cout << "BILET VIP" << endl;
        Bilet::afiseaza();
    }
};

class Cinema {
private:
    vector<Bilet> bilete;

public:
    void adaugaBilet(Bilet b) {
        bilete.push_back(b);
    }

    void afiseazaBilete() {
        for (int i = 0; i < bilete.size(); i++) {
            bilete[i].afiseaza();
        }
    }

void citesteDinFisier() {
    ifstream fin("date.in");

    if (!fin) {
        cout << "Fisierul nu a putut fi deschis!" << endl;
        return;
    }

    int cod;
    string film;
    double pret;

    while (fin >> cod >> film >> pret) {
        Bilet b(cod, film, pret);
        adaugaBilet(b);
    }

    fin.close();
}

void cautaBilet(int codCautat) {
    for (int i = 0; i < bilete.size(); i++) {
        if (bilete[i].getCod() == codCautat) {
            bilete[i].afiseaza();
            return;
        }
    }
    cout << "Biletul nu a fost gasit!" << endl;
}
void modificaBilet(int codCautat) {
    for (int i = 0; i < bilete.size(); i++) {
        if (bilete[i].getCod() == codCautat) {
            string filmNou;
            double pretNou;

            cout << "Noul nume al filmului: ";
            cin >> filmNou;

            cout << "Noul pret: ";
            cin >> pretNou;

            bilete[i].setFilm(filmNou);
            bilete[i].setPret(pretNou);

            cout << "Bilet modificat!" << endl;
            return;
        }
    }

    cout << "Biletul nu a fost gasit!" << endl;
}

void stergeBilet(int codCautat) {
        for (int i = 0; i < bilete.size(); i++) {
        int codBilet = bilete[i].getCod();

        if (codBilet == codCautat) {
            bilete.erase(bilete.begin() + i);
            cout << "Bilet sters!" << endl;
            return;
        }
    }

    cout << "Biletul nu a fost gasit!" << endl;
}
void statistici() {
    double total = 0;
    for (int i = 0; i < bilete.size(); i++) {
        total = total + bilete[i].getPret();
    }

    cout << "Numar bilete: " << bilete.size() << endl;
    cout << "Incasari totale: " << total << " lei" << endl;
}

};

int Bilet::nrBilete = 0;

int main() {

    Bilet b1(1, "Avatar", 25);
    b1.afiseaza();
    cout << "Numar bilete create: " << Bilet::getNrBilete() << endl;
    return 0;
}



