#include "CitireDate.h"
#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>

// Citeste autori dintr-un fisier JSON
std::vector<Autor> CitesteAutori(const std::string& caleFisier)
{   
    // Vector pentru a stoca autorii cititi
    std::vector<Autor> autori;

    // Deschide fisierul JSON
    std::ifstream fisier(caleFisier);
    
    // Verifica daca fisierul a fost deschis cu succes
    if (!fisier.is_open()) 
    {
        throw std::runtime_error("Nu s a putut deschide fisierul: " + caleFisier);
    }

    // Parseaza continutul fisierului JSON
    nlohmann::json date = nlohmann::json::parse(fisier);
    
    // Verifica daca datele sunt un array de autori
    if (!date.is_array()) 
        throw std::runtime_error("Format JSON invalid: se asteapta un array de autori");
    // Itereaza prin fiecare autor din array    
    for (const auto& autorJson : date) {
        // Verifica daca campurile necesare exista si sunt de tipul corect
        if (!autorJson.contains("nume") || !autorJson.contains("anNastere")) 
        {  // Arunca o exceptie daca lipsesc campuri
            throw std::runtime_error("Format JSON invalid: lipsesc campuri pentru autor");
        }
        // Verifica tipurile de date ale campurilor
        if (!autorJson["nume"].is_string() || !autorJson["anNastere"].is_number_integer()) 
        {   // Arunca o exceptie daca tipurile de date sunt incorecte
            throw std::runtime_error("Format JSON invalid: tipuri de date incorecte pentru autor");
        }
        // Creeaza un obiect Autor si il adauga in vector
        std::string nume = autorJson["nume"];
        // Converteste anNastere la int
        int anNastere = autorJson["anNastere"];

        // Adauga autorul in vector
        autori.emplace_back(nume, anNastere);
    }
    return autori;
}