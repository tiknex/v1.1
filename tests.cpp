/**
 * @file tests.cpp
 * @brief Unit testai klasei Studentas (naudojamas doctest framework'as).
 *
 * Kompiliavimas: g++ tests.cpp zmogus.cpp studentas.cpp funkcijos.cpp -o testai
 * Paleidimas:    .\testai
 */
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN   // doctest pats sukuria main() funkcija
#include "doctest.h"

#include <sstream>
#include <vector>
#include <list>
#include <type_traits>
#include "zmogus.h"
#include "studentas.h"
#include "funkcijos.h"

// ===== Konstruktoriai ir galutinio balo skaiciavimas =====

TEST_CASE("Numatytasis konstruktorius sukuria tuscia studenta") {
    Studentas s;
    CHECK(s.vardas() == "");
    CHECK(s.pavarde() == "");
    CHECK(s.nd().empty());
    CHECK(s.galVid() == 0);
    CHECK(s.galMed() == 0);
}

TEST_CASE("Konstruktorius su duomenimis issaugo varda, pavarde ir pazymius") {
    Studentas s("Jonas", "Jonaitis", {8, 9, 7}, 10);
    CHECK(s.vardas() == "Jonas");
    CHECK(s.pavarde() == "Jonaitis");
    CHECK(s.nd().size() == 3);
    CHECK(s.egzaminas() == 10);
}

TEST_CASE("Galutinis balas: vidurkis ir mediana") {
    // pazymiai 8, 9, 7 ir egzaminas 10 -> visi kartu: 7 8 9 10
    Studentas s("Jonas", "Jonaitis", {8, 9, 7}, 10);
    CHECK(s.galVid() == doctest::Approx(8.5));   // (8+9+7+10)/4
    CHECK(s.galMed() == doctest::Approx(8.5));   // (8+9)/2

    // nelyginis pazymiu skaicius: 4, 6 ir egzaminas 10 -> 4 6 10
    Studentas t("Petras", "Petraitis", {4, 6}, 10);
    CHECK(t.galVid() == doctest::Approx(6.6667).epsilon(0.001));
    CHECK(t.galMed() == doctest::Approx(6));
}

// ===== Triju metodu taisykle =====

TEST_CASE("Kopijavimo konstruktorius sukuria atskira kopija") {
    Studentas a("Jonas", "Jonaitis", {8, 9, 7}, 10);
    Studentas b(a);
    CHECK(b.vardas() == a.vardas());
    CHECK(b.pavarde() == a.pavarde());
    CHECK(b.nd() == a.nd());
    CHECK(b.galVid() == a.galVid());
    CHECK(&b != &a);                       // skirtingi objektai atmintyje
}

TEST_CASE("Kopijavimo priskyrimo operatorius perraso duomenis") {
    Studentas a("Jonas", "Jonaitis", {8, 9, 7}, 10);
    Studentas c("Petras", "Petraitis", {4, 5}, 3);
    c = a;
    CHECK(c.vardas() == "Jonas");
    CHECK(c.pavarde() == "Jonaitis");
    CHECK(c.galVid() == a.galVid());
}

TEST_CASE("Priskyrimas sau (A = A) nesugadina duomenu") {
    Studentas a("Jonas", "Jonaitis", {8, 9, 7}, 10);
    Studentas& nuoroda = a;
    a = nuoroda;
    CHECK(a.vardas() == "Jonas");
    CHECK(a.nd().size() == 3);
    CHECK(a.galVid() == doctest::Approx(8.5));
}
