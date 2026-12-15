/**
 * @file funkcijos.h
 * @brief Pagalbinės funkcijos: failų skaitymas ir rašymas, generavimas,
 *        studentų dalijimas į vargšiukus ir kietiakius, rūšiavimas.
 */
#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <list>
#include <iterator>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include "studentas.h"
using namespace std;

/**
 * @brief Nuskaito studentus iš failo į konteinerį.
 *
 * Pirma failo eilutė (antraštė) praleidžiama. Prieš skaitant konteineris išvalomas.
 * @tparam Konteineris std::vector<Studentas> arba std::list<Studentas>
 * @param studentai konteineris, į kurį dedami studentai
 * @param failo_pavadinimas skaitomo failo pavadinimas
 */
template <typename Konteineris>
void nuskaityti_is_failo(Konteineris& studentai, string failo_pavadinimas){
    studentai.clear();
    ifstream failas(failo_pavadinimas);
    if(!failas){
        cout<<"Nepavyko atidaryti failo"<<endl;
        return;
    }

    string eilute;
    getline(failas, eilute);

    while(getline(failas, eilute)){
        istringstream ss(eilute);
        Studentas A;
        if(ss >> A){               // perdengtas ivesties operatorius >>
            studentai.push_back(A);
        }

    }

    failas.close();
}
/**
 * @brief Įrašo studentų sąrašą į failą (naudojama, kai studentų per daug rodyti ekrane).
 * @tparam Konteineris std::vector<Studentas> arba std::list<Studentas>
 * @param studentai įrašomi studentai
 * @param isvesties_failas rezultatų failo pavadinimas
 */
template <typename Konteineris>
void rasyti_i_faila_pagal_pavarde(Konteineris& studentai, string isvesties_failas){
    ofstream failas(isvesties_failas);
    if(!failas){
        cout<<"Nepavyko sukurti failo"<<endl;
        return;
    }
    failas<<left<<setw(20)<<"Vardas"<<setw(20)<<"Pavarde"<<setw(18)<<"Galutinis(vid.)"<<"Galutinis(med.)"<<"\n";
    failas<<string(76, '-')<<"\n";

    for(auto& s : studentai){
        failas<<s<<"\n";          // perdengtas isvesties operatorius <<
    }

    failas.close();
    cout<<"Rezultatai issaugoti i faila: "<<isvesties_failas<<endl;
}

/**
 * @brief Sugeneruoja failą su atsitiktiniais studentais (15 ND ir egzaminas).
 * @param studentu_kiekis kiek studentų sugeneruoti
 * @param failo_pavadinimas kuriamo failo pavadinimas
 */
void generuoti_faila(int studentu_kiekis, string failo_pavadinimas);
/**
 * @brief Patikrina, ar studentas yra vargšiukas.
 * @param s tikrinamas studentas
 * @return true, jei galutinis balas (vidurkis) mažesnis už 5.0
 */
bool yra_vargsiukas(const Studentas& s);
/**
 * @brief 1 strategija: studentai nukopijuojami į du naujus konteinerius.
 *
 * Bendrame konteineryje studentai lieka, todėl kiekvienas studentas
 * atmintyje yra du kartus.
 * @tparam Konteineris std::vector<Studentas> arba std::list<Studentas>
 * @param studentai bendras konteineris (nekeičiamas)
 * @param vargsiukai čia dedami vargšiukai
 * @param kietiakiai čia dedami kietiakiai
 */
template <typename Konteineris>
void strategija_1(Konteineris& studentai, Konteineris& vargsiukai, Konteineris& kietiakiai){
    vargsiukai.clear();
    kietiakiai.clear();
    for(auto& s : studentai){
        if(yra_vargsiukas(s)){
            vargsiukai.push_back(s);
        } else {
            kietiakiai.push_back(s);
        }
    }
}
/**
 * @brief 2 strategija: vargšiukai perkeliami į naują konteinerį ir po vieną ištrinami iš bendro.
 *
 * Po šios funkcijos bendrame konteineryje lieka tik kietiakiai.
 * Su std::vector tai lėta, nes kiekvienas erase() pastumia likusius elementus.
 * @tparam Konteineris std::vector<Studentas> arba std::list<Studentas>
 * @param studentai bendras konteineris (jame lieka kietiakiai)
 * @param vargsiukai čia perkeliami vargšiukai
 */
template <typename Konteineris>
void strategija_2(Konteineris& studentai, Konteineris& vargsiukai){
    vargsiukai.clear();
    auto it = studentai.begin();
    while(it != studentai.end()){
        if(yra_vargsiukas(*it)){
            vargsiukai.push_back(*it);
            it = studentai.erase(it);
        } else {
            ++it;
        }
    }
}
/**
 * @brief 3 strategija: 2 strategija su efektyviais algoritmais (std::vector).
 *
 * std::stable_partition sustato kietiakius į priekį, vargšiukus į galą,
 * tada visi vargšiukai perkeliami ir ištrinami vienu kartu.
 * @tparam Konteineris std::vector<Studentas>
 * @param studentai bendras konteineris (jame lieka kietiakiai)
 * @param vargsiukai čia perkeliami vargšiukai
 */
template <typename Konteineris>
void strategija_3(Konteineris& studentai, Konteineris& vargsiukai){
    vargsiukai.clear();
    auto riba = stable_partition(studentai.begin(), studentai.end(),
                          [](const Studentas& s){ return !yra_vargsiukas(s); });
    vargsiukai.assign(make_move_iterator(riba), make_move_iterator(studentai.end()));
    studentai.erase(riba, studentai.end());
}
/**
 * @brief 3 strategija std::list: vargšiukai perkabinami su splice(), nieko nekopijuojant.
 * @param studentai bendras sąrašas (jame lieka kietiakiai)
 * @param vargsiukai čia perkeliami vargšiukai
 */
void strategija_3(list<Studentas>& studentai, list<Studentas>& vargsiukai);
/**
 * @brief Paleidžia pasirinktą dalijimo strategiją.
 * @tparam Konteineris std::vector<Studentas> arba std::list<Studentas>
 * @param strategija 1, 2 arba 3
 * @param studentai bendras konteineris
 * @param vargsiukai konteineris vargšiukams
 * @param kietiakiai konteineris kietiakiams (naudojamas tik 1 strategijoje)
 * @return nuoroda į konteinerį, kuriame po padalinimo yra kietiakiai
 */
template <typename Konteineris>
Konteineris& padalinti(int strategija, Konteineris& studentai, Konteineris& vargsiukai, Konteineris& kietiakiai){
    if(strategija == 1){
        strategija_1(studentai, vargsiukai, kietiakiai);
        return kietiakiai;
    }
    if(strategija == 2){
        strategija_2(studentai, vargsiukai);
    } else {
        strategija_3(studentai, vargsiukai);
    }
    return studentai;
}
/**
 * @brief Įrašo studentus (vardas, pavardė, galutiniai balai) į failą.
 * @tparam Konteineris std::vector<Studentas> arba std::list<Studentas>
 * @param studentai įrašomi studentai
 * @param isvesties_failas rezultatų failo pavadinimas
 */
template <typename Konteineris>
void rasyti_i_faila_pagal_pazymi(Konteineris& studentai, string isvesties_failas){
    ofstream failas(isvesties_failas);
    if(!failas){
        cout<<"Nepavyko sukurti failo"<<endl;
        return;
    }
    failas<<left<<setw(20)<<"Vardas"<<setw(20)<<"Pavarde"<<setw(18)<<"Galutinis(vid.)"<<"Galutinis(med.)"<<"\n";
    failas<<string(76, '-')<<"\n";

    for(auto& s : studentai){
        failas<<s<<"\n";          // perdengtas isvesties operatorius <<
    }
    failas.close();
}
/**
 * @brief Surūšiuoja studentų vektorių (naudojamas std::sort).
 * @param studentai rūšiuojami studentai
 * @param budas 1 - pagal pažymį, 2 - pagal vardą, 3 - pagal pavardę
 */
void rusiuoti(vector<Studentas>& studentai, int budas);
 
/**
 * @brief Surūšiuoja studentų sąrašą (naudojamas list::sort, nes std::sort su list neveikia).
 * @param studentai rūšiuojami studentai
 * @param budas 1 - pagal pažymį, 2 - pagal vardą, 3 - pagal pavardę
 */
void rusiuoti(list<Studentas>& studentai, int budas);
