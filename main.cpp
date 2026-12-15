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
    string tip;
    static int nrBilete;

public:
    Bilet() {
        cod = 0;
        film = "Necunoscut";
        pret = 0;
        tip = "Standard";
        nrBilete++;
    }

    Bilet(int cod, string film, double pret) {
        this->cod = cod;
        this->film = film;
        this->pret = pret;
        tip = "Standard";
        nrBilete++;
    }

    Bilet(const Bilet& b) {
        cod = b.cod;
        film = b.film;
        pret = b.pret;
        tip = b.tip;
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

    string getTip() {
        return tip;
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
        cout << "Tip: " << tip << endl;
    }


    void afiseaza(int detalii) {
        afiseaza();
        if (detalii == 1)
            cout << "Bilet cinematograf" << endl;
    }

    void setTip(string tip) {
        if (tip == "Standard" || tip == "VIP")
            this->tip = tip;
    }

    static int getNrBilete() {
        return nrBilete;
    }
};

class BiletStandard : public Bilet {
public:
    BiletStandard(int cod, string film, double pret) : Bilet(cod, film, pret) {
        setTip("Standard");
}

    void afiseaza() {
        cout << "BILET STANDARD" << endl;
        Bilet::afiseaza();
    }
};

class BiletVIP : public Bilet {
public:
    BiletVIP(int cod, string film, double pret) : Bilet(cod, film, pret) {
        setTip("VIP");
    }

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
    for (int i = 0; i < bilete.size(); i++) {
        if (bilete[i].getCod() == b.getCod()) {
            cout << "Exista deja un bilet cu acest cod!" << endl;
            return;
        }
    }

    bilete.push_back(b);
    cout << "Bilet adaugat!" << endl;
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
    string film, tip;
    double pret;

    while (fin >> cod >> film >> pret >> tip) {
        Bilet b(cod, film, pret);
        b.setTip(tip);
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

void salveazaRaport() {
    ofstream fout("raport.out");

    for (int i = 0; i < bilete.size(); i++) {
        fout << "Cod: " << bilete[i].getCod() << endl;
        fout << "Film: " << bilete[i].getFilm() << endl;
        fout << "Pret: " << bilete[i].getPret() << " lei" << endl;
        fout << "Tip: " << bilete[i].getTip() << endl;
        fout << "-------------------" << endl;
    }

    fout.close();
    cout << "Raport salvat!" << endl;
}
};

int Bilet::nrBilete = 0;

int main() {
    Cinema c;
    c.citesteDinFisier();

    int optiune;

    do {
        cout << "\n===== MENIU CINEMATOGRAF =====" << endl;
        cout << "1. Afisare bilete" << endl;
        cout << "2. Adaugare bilet" << endl;
        cout << "3. Cautare bilet" << endl;
        cout << "4. Modificare bilet" << endl;
        cout << "5. Stergere bilet" << endl;
        cout << "6. Statistici" << endl;
        cout << "0. Iesire" << endl;

        cout << "Alege optiunea: ";
        cin >> optiune;

        switch (optiune) {
            case 1:
                c.afiseazaBilete();
                break;

            case 2: {
                int cod;
                string film, tip;
                double pret;
                cout << "Cod: ";
                cin >> cod;
                cout << "Film: ";
                cin >> film;
                cout << "Pret: ";
                cin >> pret;
                cout << "Tip (Standard/VIP): ";
                cin >> tip;
                if (cod > 0 && pret >= 0 && (tip == "Standard" || tip == "VIP")) {
                    Bilet b(cod, film, pret);
                    b.setTip(tip);
                    c.adaugaBilet(b);
                } else {
                    cout << "Date invalide!" << endl;
                }
                
                break;
            }

            case 3: {
                int cod;
                cout << "Codul biletului cautat: ";
                cin >> cod;
                c.cautaBilet(cod);
                break;
            }

            case 4: {
                int cod;
                cout << "Codul biletului de modificat: ";
                cin >> cod;
                c.modificaBilet(cod);
                break;
            }

            case 5: {
                int cod;
                cout << "Codul biletului de sters: ";
                cin >> cod;
                c.stergeBilet(cod);
                break;
            }

            case 6:
                c.statistici();
                break;

            case 0:
                c.salveazaRaport();
                cout << "La revedere!" << endl;
                break;

            default:
                cout << "Optiune invalida!" << endl;
        }

    } while (optiune != 0);

    return 0;
}



