Proiect POO – Cinematograf

Descriere:
Proiectul simulează gestionarea biletelor unui cinematograf. Programul permite adăugarea, afișarea, căutarea, modificarea și ștergerea biletelor, precum și calcularea unor statistici.

Clase utilizate:
Bilet – clasa de bază, conține codul, numele filmului și prețul biletului.
BiletStandard – clasă derivată din Bilet.
BiletVIP – clasă derivată din Bilet.
Cinema – gestionează colecția de bilete folosind un vector.
Relațiile dintre clase: BiletStandard și BiletVIP moștenesc clasa Bilet, iar Cinema conține vectorul de bilete.

Funcționalități:
1.Afișarea biletelor.
2.Adăugarea unui bilet.
3.Căutarea unui bilet după cod.
4.Modificarea unui bilet.
5.Ștergerea unui bilet.
6.Calcularea statisticilor.
7.Citirea datelor din fișierul date.in.
8.Salvarea raportului în fișierul raport.out.
9.Datele inițiale sunt citite din fișierul date.in.

Compilare și rulare:
Proiectul este scris în C++.

Compilare:
g++ main.cpp -o cinematograf

Rulare:
./cinematograf

Exemplu de meniu:

===== MENIU CINEMATOGRAF =====
1. Afisare bilete
2. Adaugare bilet
3. Cautare bilet
4. Modificare bilet
5. Stergere bilet
6. Statistici
0. Iesire
