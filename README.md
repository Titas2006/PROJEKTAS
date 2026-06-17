# Krepsinio zaideju statistikos valdymo sistema

## Projekto tikslas

Sukurti C++ konsoline programa, kuri leidzia valdyti krepsinio zaideju statistikos duomenis, pritaikant strukturinio programavimo principus: kintamuosius, salyginius sakinius, ciklus, funkcijas, strukturas, `vector` kolekcija ir darba su tekstiniais failais.

## Pasirinktos temos aprasymas

Pasirinkta tema - sporto zaideju statistikos valdymas. Programa skirta saugoti ir tvarkyti krepsinio zaideju duomenis: zaidejo ID, varda ir pavarde, komanda, suzaistu rungtyniu skaiciu, pelnytus taskus, rezultatyvius perdavimus ir atkovotus kamuolius.

Si tema pasirinkta todel, kad sporto statistika yra aiski, praktiska ir tinkama duomenu apdorojimui: galima prideti, perziureti, redaguoti, salinti, filtruoti, rikiuoti zaidejus ir skaiciuoti statistinius rodiklius.

## Programos funkcionalumas

Programa turi meniu principu veikiancia konsoline vartotojo sasaja. Vartotojas gali pasirinkti norima veiksma pagal meniu numeri.

Igyvendintos CRUD operacijos:

- **Create** - naujo zaidejo pridejimas;
- **Read** - visu zaideju arba vieno zaidejo pagal ID perziura;
- **Update** - esamo zaidejo duomenu redagavimas;
- **Delete** - zaidejo pasalinimas pagal ID.

## Papildomos funkcijos

Programoje igyvendintos daugiau nei 2 papildomos duomenu apdorojimo funkcijos:

1. **Paieska pagal varda arba pavarde** - vartotojas gali ivesti vardo ar pavardes fragmenta ir rasti atitinkamus zaidejus.
2. **Filtravimas pagal komanda** - galima parodyti tik pasirinktos komandos zaidejus.
3. **Rikiavimas pagal tasku vidurki** - zaidejai surikiuojami pagal tasku vidurki per rungtynes nuo didziausio iki maziausio.
4. **Statistikos skaiciavimas** - programa apskaiciuoja bendra zaideju skaiciu, bendra tasku skaiciu, vidurkius ir geriausia tasku vidurki turinti zaideja.
5. **Ataskaitos generavimas** - programa sukuria `ataskaita.txt` faila su pagrindiniais rezultatais.

## Naudojami failai

- `main.cpp` - pagrindinis programos kodas.
- `zaidejai.txt` - pradinis duomenu failas. Jame yra 15 zaideju ir ju statistikos irasu.
- `ataskaita.txt` - programos sugeneruojamas rezultatu failas. Jis atsiranda pasirinkus meniu punkta „Sugeneruoti ataskaita i faila“.

Duomenys faile `zaidejai.txt` saugomi strukturiniu tekstiniu formatu, naudojant kabliataski `;` kaip skyrikli.

Failo eilutes formatas:

```text
ID;Vardas Pavarde;Komanda;Rungtynes;Taskai;Rezultatyvus perdavimai;Atkovoti kamuoliai
```

Pavyzdys:

```text
1;Mantas Kalnietis;Kauno Zalgiris;28;310;145;82
```

## Programos paleidimo instrukcija

### Paleidimas naudojant g++

1. Atsisiusti arba nukopijuoti projekto failus i viena aplanka.
2. Isitikinti, kad tame paciame aplanke yra failai `main.cpp` ir `zaidejai.txt`.
3. Terminale atsidaryti projekto aplanka.
4. Sukompiliuoti programa:

```bash
g++ main.cpp -o programa
```

5. Paleisti programa:

```bash
./programa
```

Windows aplinkoje paleidimas gali atrodyti taip:

```bash
g++ main.cpp -o programa.exe
programa.exe
```

### Paleidimas naudojant Code::Blocks arba Visual Studio Code

1. Sukurti nauja C++ projekta arba atidaryti projekto aplanka.
2. Prideti `main.cpp` faila.
3. Isitikinti, kad `zaidejai.txt` yra tame paciame aplanke, is kurio paleidziama programa.
4. Paspausti **Build** ir **Run**.

## Programoje panaudotos konstrukcijos

Programoje panaudota:

- kintamieji ir pagrindiniai duomenu tipai: `int`, `double`, `string`, `bool`;
- salyginiai sakiniai: `if`, `else`;
- pasirinkimo sakinys: `switch`;
- ciklai: `for`, `while`, `do-while`;
- funkcijos, pvz. `loadPlayersFromFile`, `savePlayersToFile`, `addPlayer`, `updatePlayer`, `deletePlayer`;
- vartotojo sukurta struktura `struct Player`;
- duomenu kolekcija `vector<Player>`;
- duomenu nuskaitymas is failo naudojant `ifstream`;
- duomenu irasymas i faila naudojant `ofstream`.

## Projekto struktura

```text
krepsinio_statistika_cpp_project/
│
├── main.cpp
├── zaidejai.txt
└── README.md
```

