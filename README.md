## v1.1: struct pakeista į class

### Kas pasikeitė

- `struct Studentas` pakeista į **`class Studentas`** (`studentas.h`, `studentas.cpp`).
- Duomenys (`vardas_`, `pavarde_`, `nd_`, `egzaminas_`) yra **private**, todėl nuskaičius jų pakeisti iš išorės negalima. Prie jų prieinama per `const` get'erius: `vardas()`, `pavarde()`, `nd()`, `egzaminas()`, `galVid()`, `galMed()`.
- Klasė turi:
  - **default konstruktorių** – sukurtas tuščias objektas iškart turi apibrėžtas reikšmes (anksčiau su `struct` laukai galėjo turėti „šiukšles“),
  - **konstruktorių su duomenimis** – naudojamas įvedant studentą ranka,
  - **konstruktorių iš srauto** – kreipiasi į `readStudent()`,
  - **destruktorių**,
  - **`readStudent(std::istream&)`** – nuskaito studentą iš failo eilutės.
- Galutinis balas (vidurkis ir mediana) apskaičiuojamas **vieną kartą**, kai studentas nuskaitomas, nes duomenys po to nesikeičia.
- Palyginimo funkcijos (`palygintiPagalPazymi`, `palygintiPagalVarda`, `palygintiPagalPavarde`) perkeltos į `studentas.h`, todėl visas darbo su studentu interfeisas yra vienoje vietoje.

### Kompiliavimas

Dabar programa turi tris `.cpp` failus:

```
g++ main.cpp studentas.cpp funkcijos.cpp -o studentai
```

arba su `make` / `cmake`, kaip aprašyta skyriuje „Įdiegimas ir paleidimas“.

### Testavimo sąlygos

- CPU: Intel Core i5-13420H, RAM: 16 GB, SSD 500 GB
- Kompiliatorius: g++ (MSYS2 UCRT64)
- Konteineris: `std::vector`, 3 dalijimo strategija, rūšiavimas pagal pažymį
- Kiekvienas laikas yra **3 testų vidurkis** (meniu 8 punktas), naudojant tuos pačius anksčiau sugeneruotus failus

### Struct ir class palyginimas su optimizavimo flag'ais

#### 100 000 įrašų (laikai sekundėmis)

| Versija | Flag'as | Nuskaitymas | Padalinimas | Rūšiavimas | Išvedimas | Iš viso |
|---|---|---:|---:|---:|---:|---:|
| struct | -O1 | 0.1741 | 0.0070 | 0.0525 | 0.0805 | 0.3140 |
| struct | -O2 | 0.1652 | 0.0061 | 0.0482 | 0.0730 | 0.2926 |
| struct | -O3 | 0.1587 | 0.0062 | 0.0396 | 0.0749 | 0.2794 |
| class | -O1 | 0.1665 | 0.0154 | 0.0422 | 0.0624 | 0.2866 |
| class | -O2 | 0.1662 | 0.0147 | 0.0397 | 0.0640 | 0.2847 |
| class | -O3 | 0.1654 | 0.0145 | 0.0392 | 0.0597 | 0.2788 |

#### 1 000 000 įrašų (laikai sekundėmis)

| Versija | Flag'as | Nuskaitymas | Padalinimas | Rūšiavimas | Išvedimas | Iš viso |
|---|---|---:|---:|---:|---:|---:|
| struct | -O1 | 0.4634 | 0.0781 | 0.3947 | 0.6500 | 1.5863 |
| struct | -O2 | 0.4336 | 0.0726 | 0.3951 | 0.6382 | 1.5396 |
| struct | -O3 | 0.4360 | 0.0734 | 0.3222 | 0.6575 | 1.4892 |
| class | -O1 | 0.3240 | 0.0669 | 0.2437 | 0.6133 | 1.2480 |
| class | -O2 | 0.3170 | 0.0676 | 0.2301 | 0.6053 | 1.2200 |
| class | -O3 | 0.3154 | 0.0656 | 0.2129 | 0.6119 | 1.2058 |

#### .exe failo dydis

| Versija | -O1 | -O2 | -O3 |
|---|---:|---:|---:|
| struct | 170 170 B | 162 960 B | 175 742 B |
| class | 144 618 B | 142 062 B | 145 359 B |

### Išvados

- **Class versija greitesnė**: su 1 000 000 įrašų ji visais flag'ais buvo apie **19–21 %** greitesnė nei struct. Labiausiai pagreitėjo **nuskaitymas** (apie 0.44 s → 0.32 s) ir **rūšiavimas** (apie 0.32–0.39 s → 0.21–0.24 s). Tai lėmė ne pats perėjimas prie klasės, o du realizacijos pakeitimai: `readStudent()` skaito pažymius tiesiai kaip skaičius (struct versijoje eilutė pirma buvo skaidoma į žodžius, o paskui kiekvienas verčiamas su `stoi`), o galutinis balas klasėje apskaičiuojamas vieną kartą, kai struct versijoje jis buvo skaičiuojamas iš naujo kiekviename palyginime rūšiuojant.
- Su 100 000 įrašų skirtumas mažas (apie 0–9 %). Class versijoje padalinimas truko kiek ilgiau (apie 0.015 s ir 0.006 s), bet dėl tokių mažų laikų bendram rezultatui tai beveik neturi įtakos.
- **Optimizavimo flag'ai**: kuo aukštesnis lygis, tuo programa šiek tiek greitesnė (-O3 greičiausias abiem versijoms), bet skirtumai nedideli: tarp -O1 ir -O3 apie 3–11 %. Daugiausia laimi rūšiavimas.
- **.exe dydis**: mažiausias su **-O2**, didžiausias su **-O3**, nes -O3 agresyviau „išskleidžia“ kodą (inline, ciklų išskleidimas), kad veiktų greičiau. Class versijos `.exe` apie 13–17 % mažesnis nei struct.

## v1.2: „Rule of three“ ir įvesties/išvesties operatoriai

### „Rule of three“ (trijų metodų taisyklė)

Jei klasė turi savo destruktorių, ji turi turėti ir kopijavimo konstruktorių bei kopijavimo priskyrimo operatorių. Visi trys realizuoti `Studentas` klasėje (`studentas.h`, `studentas.cpp`):

| Metodas | Deklaracija | Kada iškviečiamas | Ką daro |
|---|---|---|---|
| Destruktorius | `~Studentas()` | kai objektas sunaikinamas (pvz. išėjus iš funkcijos) | išvalo pažymių sąrašą |
| Kopijavimo konstruktorius | `Studentas(const Studentas& kitas)` | kuriant **naują** objektą kaip kito kopiją: `Studentas B(A);`, `Studentas B = A;`, `vector.push_back(A)` | nukopijuoja visus duomenis į naują objektą |
| Kopijavimo priskyrimo operatorius | `Studentas& operator=(const Studentas& kitas)` | priskiriant **jau esamam** objektui: `C = A;` | perrašo duomenis; apsaugotas nuo priskyrimo sau (`A = A`); grąžina `*this`, todėl veikia ir `C = B = A;` |

### Perdengti įvesties ir išvesties operatoriai

| Operatorius | Pavyzdys | Ką daro |
|---|---|---|
| `>>` (įvestis) | `cin >> A;`, `failas >> A;` | nuskaito vieną eilutę formatu `vardas pavarde nd1 nd2 ... egzaminas`. Paskutinis skaičius yra egzaminas, likę – namų darbai. Tuščios eilutės praleidžiamos, o netinkama eilutė (pvz. be pažymių) nustato srauto klaidos būseną |
| `<<` (išvestis) | `cout << A;`, `failas << A;` | išveda vardą, pavardę, galutinį balą pagal vidurkį ir pagal medianą (2 skaičiai po kablelio). Srauto nustatymai atstatomi, todėl kitų išvedimų formatas nepasikeičia |

### Kaip programoje naudojami operatoriai

**Duomenų įvestis:**
- **Rankiniu būdu** (meniu 1 → 1): vartotojas vienoje eilutėje įveda `Jonas Jonaitis 8 9 7 10 9`, ir studentas nuskaitomas su `cin >> A`.
- **Automatiniu būdu** (meniu 1 → 2): įvedamas vardas, pavardė ir namų darbų kiekis, o pažymiai sugeneruojami atsitiktinai. Objektas priskiriamas su `operator=`: `A = Studentas(vardas, pavarde, nd, egz);`.
- **Iš failo** (meniu 5, 6, 7, 8): kiekviena failo eilutė nuskaitoma su `ss >> A`.

**Duomenų išvestis:**
- **Į ekraną** (meniu 2): `cout << s << &s` – studento duomenys ir jo adresas atmintyje.
- **Į failą** (meniu 2, kai studentų > 100; meniu 6, 7, 8): `failas << s` į `rezultatai.txt`, `vargsiukai.txt`, `kietiakiai.txt`, `galutinis.txt`.

### Demonstracija (meniu 9)

9 meniu punktas parodo visų metodų veikimą:

1. `>>` nuskaito studentą `A` iš teksto eilutės.
2. **Kopijavimo konstruktorius**: `Studentas B(A);` – `B` turi tuos pačius duomenis, bet **kitą adresą atmintyje**.
3. **Kopijavimo priskyrimo operatorius**: `C` iš pradžių yra kitas studentas, o po `C = A;` jo duomenys tampa tokie patys kaip `A`, bet adresas lieka tas pats.
4. **Priskyrimas sau**: `A = A` duomenų nesugadina.
5. `<<` išveda `A`, `B` ir `C` į failą `demo.txt`.
6. Išėjus iš funkcijos, objektai sunaikinami ir iškviečiamas **destruktorius**.

![Rule of three demonstracija](img/1.2_9.png)

![Studento įvedimas ranka su >>](img/v1.2_1.png)

