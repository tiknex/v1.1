/**
 * @file tests.cpp
 * @brief Unit testai klasei Studentas (naudojamas doctest framework'as).
 *
 * Kompiliavimas: g++ tests.cpp zmogus.cpp studentas.cpp funkcijos.cpp -o testai
 * Paleidimas:    .\testai
 */
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN   
#include "doctest.h"

#include <sstream>
#include <vector>
#include <list>
#include <type_traits>
#include "zmogus.h"
#include "studentas.h"
#include "funkcijos.h"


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
    Studentas s("Jonas", "Jonaitis", {8, 9, 7}, 10);
    CHECK(s.galVid() == doctest::Approx(8.5));   
    CHECK(s.galMed() == doctest::Approx(8.5));  

    Studentas t("Petras", "Petraitis", {4, 6}, 10);
    CHECK(t.galVid() == doctest::Approx(6.6667).epsilon(0.001));
    CHECK(t.galMed() == doctest::Approx(6));
}



TEST_CASE("Kopijavimo konstruktorius sukuria atskira kopija") {
    Studentas a("Jonas", "Jonaitis", {8, 9, 7}, 10);
    Studentas b(a);
    CHECK(b.vardas() == a.vardas());
    CHECK(b.pavarde() == a.pavarde());
    CHECK(b.nd() == a.nd());
    CHECK(b.galVid() == a.galVid());
    CHECK(&b != &a);                       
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



TEST_CASE("Ivesties operatorius >> nuskaito studenta is eilutes") {
    std::istringstream eilute("Ona Onaite 10 9 8 7");
    Studentas s;
    eilute >> s;
    CHECK(s.vardas() == "Ona");
    CHECK(s.pavarde() == "Onaite");
    CHECK(s.nd().size() == 3);       
    CHECK(s.egzaminas() == 7);       
}

TEST_CASE("Ivesties operatorius >> atmeta netinkama eilute") {
    std::istringstream eilute("Ona Onaite");   // nera pazymiu
    Studentas s;
    eilute >> s;
    CHECK(eilute.fail());
}

TEST_CASE("Isvesties operatorius << isveda varda, pavarde ir balus") {
    Studentas s("Jonas", "Jonaitis", {8, 9, 7}, 10);
    std::ostringstream os;
    os << s;
    CHECK(os.str().find("Jonas") != std::string::npos);
    CHECK(os.str().find("Jonaitis") != std::string::npos);
    CHECK(os.str().find("8.50") != std::string::npos);
}



TEST_CASE("Zmogus yra abstrakti klase, Studentas - ne") {
    CHECK(std::is_abstract<Zmogus>::value);
    CHECK_FALSE(std::is_abstract<Studentas>::value);
    CHECK(std::is_base_of<Zmogus, Studentas>::value);
}

TEST_CASE("Per Zmogus rodykle galima pasiekti Studenta") {
    Studentas s("Jonas", "Jonaitis", {8, 9, 7}, 10);
    Zmogus* z = &s;
    CHECK(z->vardas() == "Jonas");
    std::ostringstream os;
    z->spausdinti(os);                     
    CHECK(os.str().find("Jonaitis") != std::string::npos);
}


TEST_CASE("yra_vargsiukas: riba yra 5") {
    CHECK(yra_vargsiukas(Studentas("A", "A", {4, 4}, 4)));
    CHECK_FALSE(yra_vargsiukas(Studentas("B", "B", {5, 5}, 5)));
    CHECK_FALSE(yra_vargsiukas(Studentas("C", "C", {9, 10}, 8)));
}

TEST_CASE("Visos 3 strategijos duoda ta pati rezultata (vector ir list)") {
    std::vector<Studentas> pradiniai = {
        Studentas("A", "A", {4, 4}, 4),     
        Studentas("B", "B", {9, 10}, 8),    
        Studentas("C", "C", {2, 3}, 1),     
        Studentas("D", "D", {6, 7}, 6)      
    };

    for (int strategija = 1; strategija <= 3; strategija++) {
        CAPTURE(strategija);                

        std::vector<Studentas> v = pradiniai, v_varg, v_kiet;
        std::vector<Studentas>& vk = padalinti(strategija, v, v_varg, v_kiet);
        CHECK(v_varg.size() == 2);
        CHECK(vk.size() == 2);

        std::list<Studentas> l(pradiniai.begin(), pradiniai.end()), l_varg, l_kiet;
        std::list<Studentas>& lk = padalinti(strategija, l, l_varg, l_kiet);
        CHECK(l_varg.size() == 2);
        CHECK(lk.size() == 2);
    }
}
