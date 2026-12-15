/**
 * @file zmogus.h
 * @brief Abstrakčios bazinės klasės Zmogus aprašas.
 */
#pragma once
#include <iostream>
#include <string>

/**
 * @brief Abstrakti bazinė klasė, aprašanti žmogų (vardą ir pavardę).
 *
 * Klasė turi grynai virtualų metodą spausdinti(), todėl Zmogus tipo
 * objekto sukurti negalima. Galima kurti tik išvestinių klasių
 * (pvz. Studentas) objektus.
 */
class Zmogus {
protected:
    std::string vardas_;   ///< Žmogaus vardas.
    std::string pavarde_;  ///< Žmogaus pavardė.

public:
    /** @brief Numatytasis konstruktorius: tuščias vardas ir pavardė. */
    Zmogus();

    /**
     * @brief Konstruktorius su vardu ir pavarde.
     * @param vardas  žmogaus vardas
     * @param pavarde žmogaus pavardė
     */
    Zmogus(const std::string& vardas, const std::string& pavarde);

    /**
     * @brief Virtualus destruktorius.
     *
     * Virtualus tam, kad ištrinant objektą per Zmogus* rodyklę
     * būtų iškviestas ir išvestinės klasės destruktorius.
     */
    virtual ~Zmogus();

    /**
     * @brief Kopijavimo konstruktorius.
     * @param kitas žmogus, kurio vardas ir pavardė nukopijuojami
     */
    Zmogus(const Zmogus& kitas);

    /**
     * @brief Kopijavimo priskyrimo operatorius.
     * @param kitas žmogus, kurio duomenys priskiriami
     * @return nuoroda į šį objektą
     */
    Zmogus& operator=(const Zmogus& kitas);

    /** @brief Grąžina vardą. */
    inline const std::string& vardas() const { return vardas_; }

    /** @brief Grąžina pavardę. */
    inline const std::string& pavarde() const { return pavarde_; }

    /**
     * @brief Grynai virtualus metodas: išveda objektą į srautą.
     *
     * Dėl šio metodo (= 0) Zmogus yra abstrakti klasė.
     * Kiekviena išvestinė klasė privalo jį realizuoti.
     * @param os srautas, į kurį išvedama (pvz. std::cout arba failas)
     */
    virtual void spausdinti(std::ostream& os) const = 0;
};
