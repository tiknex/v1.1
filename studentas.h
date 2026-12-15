/**
 * @file studentas.h
 * @brief Klasės Studentas (išvestinės iš Zmogus) aprašas.
 */
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "zmogus.h"

/**
 * @brief Studentas: išvestinė (derived) klasė iš Zmogus.
 *
 * Vardas ir pavardė paveldimi iš Zmogus, o čia saugomi namų darbų
 * ir egzamino pažymiai bei galutiniai balai. Galutiniai balai
 * apskaičiuojami vieną kartą, kai nustatomi pažymiai.
 *
 * Klasė realizuoja trijų metodų taisyklę (kopijavimo konstruktorius,
 * kopijavimo priskyrimo operatorius, destruktorius) ir perdengtus
 * įvesties (>>) bei išvesties (<<) operatorius.
 */
class Studentas : public Zmogus {
private:
    std::vector<int> nd_;   
    int egzaminas_;         
    double galVid_;         
    double galMed_;         

    /** @brief Apskaičiuoja galVid_ ir galMed_ iš nd_ ir egzaminas_. */
    void skaiciuotiGalutinius();

public:
    /** @brief Numatytasis konstruktorius: be pažymių, galutiniai balai lygūs 0. */
    Studentas();

    /**
     * @brief Konstruktorius su visais duomenimis.
     * @param vardas    studento vardas
     * @param pavarde   studento pavardė
     * @param nd        namų darbų pažymiai
     * @param egzaminas egzamino pažymys
     */
    Studentas(const std::string& vardas, const std::string& pavarde,
              const std::vector<int>& nd, int egzaminas);

    /**
     * @brief Konstruktorius, nuskaitantis studentą iš srauto.
     * @param is srautas formatu: vardas pavarde nd1 nd2 ... egzaminas
     */
    Studentas(std::istream& is);

    /** @brief Destruktorius: išvalo pažymių sąrašą. */
    ~Studentas();

    /**
     * @brief Kopijavimo konstruktorius (trijų metodų taisyklė).
     *
     * Pirma nukopijuojama Zmogus dalis (vardas, pavardė), tada studento duomenys.
     * @param kitas studentas, kuris kopijuojamas
     */
    Studentas(const Studentas& kitas);

    /**
     * @brief Kopijavimo priskyrimo operatorius (trijų metodų taisyklė).
     *
     * Turi apsaugą nuo priskyrimo sau (A = A).
     * @param kitas studentas, kurio duomenys priskiriami
     * @return nuoroda į šį objektą (kad veiktų C = B = A)
     */
    Studentas& operator=(const Studentas& kitas);

    /**
     * @brief Įvesties operatorius: nuskaito vieną studento eilutę.
     *
     * Formatas: vardas pavarde nd1 nd2 ... egzaminas. Tuščios eilutės praleidžiamos.
     * @param is srautas (pvz. std::cin arba failas)
     * @param s  studentas, į kurį įrašomi duomenys
     * @return tas pats srautas
     */
    friend std::istream& operator>>(std::istream& is, Studentas& s);

    /**
     * @brief Išvesties operatorius: išveda vardą, pavardę ir galutinius balus.
     * @param os srautas (pvz. std::cout arba failas)
     * @param s  išvedamas studentas
     * @return tas pats srautas
     */
    friend std::ostream& operator<<(std::ostream& os, const Studentas& s);

    /** @brief Grąžina namų darbų pažymius. */
    inline const std::vector<int>& nd() const { return nd_; }
    /** @brief Grąžina egzamino pažymį. */
    inline int egzaminas() const { return egzaminas_; }
    /** @brief Grąžina galutinį balą pagal vidurkį. */
    inline double galVid() const { return galVid_; }
    /** @brief Grąžina galutinį balą pagal medianą. */
    inline double galMed() const { return galMed_; }

    /**
     * @brief Nuskaito studento duomenis iš srauto.
     * @param is srautas formatu: vardas pavarde nd1 nd2 ... egzaminas
     * @return tas pats srautas (jei duomenys netinkami, nustatomas failbit)
     */
    std::istream& readStudent(std::istream& is);

    /**
     * @brief Realizuoja Zmogus grynai virtualų metodą.
     *
     * Dėl šio metodo Studentas nebėra abstrakti klasė.
     * @param os srautas, į kurį išvedamas studentas
     */
    void spausdinti(std::ostream& os) const override;
};

/**
 * @brief Palygina studentus pagal galutinį balą (vidurkį).
 * @return true, jei a balas mažesnis už b
 */
bool palygintiPagalPazymi(const Studentas& a, const Studentas& b);

/**
 * @brief Palygina studentus pagal vardą.
 * @return true, jei a vardas abėcėlėje eina pirmiau
 */
bool palygintiPagalVarda(const Studentas& a, const Studentas& b);

/**
 * @brief Palygina studentus pagal pavardę.
 * @return true, jei a pavardė abėcėlėje eina pirmiau
 */
bool palygintiPagalPavarde(const Studentas& a, const Studentas& b);
