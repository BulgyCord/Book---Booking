#include "CitireDate.h"
#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>


//Functie ajutatoare pentru citirea listei de date dintr-un fisier JSON
namespace{
    nlohmann::json CitesteListaJSON(const std::string& caleFisier)
    {
        // Deschide fisierul JSON
        std::ifstream fisier(caleFisier);
        
        // Verifica daca fisierul a fost deschis cu succes
        if (!fisier.is_open()) 
        {
            throw std::runtime_error("Nu s a putut deschide fisierul: " + caleFisier);
        }

        // Parseaza continutul fisierului JSON
        nlohmann::json date = nlohmann::json::parse(fisier);
        
        // Verifica daca datele sunt un array
        if (!date.is_array()) 
        {
            throw std::runtime_error("Fisierul JSON trebuie sa contina o lista.");
        }
        return date;
    }
}

// Citeste autori dintr-un fisier JSON
std::vector<Autor> CitesteAutori(const std::string& caleFisier)
{   
    // Vector pentru a stoca autorii cititi
    std::vector<Autor> autori;

    // Verifica daca fisierul respecta conditiile functiei ajutatoare (citeste si verifica daca fisierul are o lista JSON valida)
    nlohmann::json date = CitesteListaJSON(caleFisier);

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


// Citeste edituri dintr-un fisier JSON
std::vector<Editura> CitesteEdituri(const std::string& caleFisier)
{
    std::vector<Editura> edituri;

    nlohmann::json date = CitesteListaJSON(caleFisier);
    
    // Itereaza prin fiecare editura din array
    for (const auto& edituraJson : date) {

        // Verifica daca campurile necesare exista si sunt de tipul corect
        if (!edituraJson.contains("nume") || !edituraJson.contains("oras")) 
        {
            throw std::runtime_error("Format JSON invalid: lipsesc campuri pentru editura");
        }
        // Verifica tipurile de date ale campurilor
        if (!edituraJson["nume"].is_string() || !edituraJson["oras"].is_string()) 
        {
            throw std::runtime_error("Format JSON invalid: tipuri de date incorecte pentru editura");
        }

        // Creeaza un obiect Editura si il adauga in vector
        std::string nume = edituraJson["nume"];
        std::string oras = edituraJson["oras"];

        edituri.emplace_back(nume, oras);
    }
    return edituri;
}

std::vector<Cititor> CitesteCititori(const std::string& caleFisier)
{
    std::vector<Cititor> cititori;

    nlohmann::json date = CitesteListaJSON(caleFisier);
    
    // Itereaza prin fiecare cititor din array
    for (const auto& cititorJson : date) {

        // Verifica daca campurile necesare exista si sunt de tipul corect
        if (!cititorJson.contains("id") || !cititorJson.contains("nume")) 
        {
            throw std::runtime_error("Format JSON invalid: lipsesc campuri pentru cititor");
        }
        // Verifica tipurile de date ale campurilor
        if (!cititorJson["id"].is_number_integer() || !cititorJson["nume"].is_string()) 
        {
            throw std::runtime_error("Format JSON invalid: tipuri de date incorecte pentru cititor");
        }

        // Creeaza un obiect Cititor si il adauga in vector
        int id = cititorJson["id"];
        std::string nume = cititorJson["nume"];
        if(cititorJson.contains("limita")) 
        {
            if (!cititorJson["limita"].is_number_integer()) 
            {
                throw std::runtime_error("Format JSON invalid: tip de date incorect pentru limita cititorului");
            }
            int limita = cititorJson["limita"];
            cititori.emplace_back(id, nume, limita);
        } 
        else 
        {
            cititori.emplace_back(id, nume);
        }
    }
    return cititori;
}