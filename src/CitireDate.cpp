#include "CitireDate.h"
#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <algorithm>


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
        // Verifica daca limita este specificata si este de tipul corect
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

std::vector<Carte> CitesteCarti(
    const std::string& caleFisier,
    const std::vector<Autor>& autori,
    const std::vector<Editura>& edituri
) 
{
    std::vector<Carte> carti;

    nlohmann::json date = CitesteListaJSON(caleFisier);

    for (const auto& carteJson : date) 
    {
        if (!carteJson.contains("titlu") || !carteJson.contains("isbn") ||
            !carteJson.contains("autor") || !carteJson.contains("editura") ||
            !carteJson.contains("anPublicare") || !carteJson.contains("gen") ||
            !carteJson.contains("exemplareTotal")) 
        {
            throw std::runtime_error("Format JSON invalid: lipsesc campuri pentru carte");
        }

        if (!carteJson["titlu"].is_string() || !carteJson["isbn"].is_string() ||
            !carteJson["autor"].is_string() || !carteJson["editura"].is_string() ||
            !carteJson["anPublicare"].is_number_integer() || !carteJson["gen"].is_string() ||
            !carteJson["exemplareTotal"].is_number_integer()) 
        {
            throw std::runtime_error("Format JSON invalid: tipuri de date incorecte pentru carte");
        }

        std::string titlu = carteJson["titlu"];
        std::string isbn = carteJson["isbn"];
        std::string numeAutor = carteJson["autor"];
        std::string numeEditura = carteJson["editura"];
        int anPublicare = carteJson["anPublicare"];
        std::string gen = carteJson["gen"];
        int exemplareTotal = carteJson["exemplareTotal"];

        // Cauta autorul si editura in listele existente
        auto itAutor = std::find_if(autori.begin(), autori.end(),
        //Cauta autorul in lista de autori dupa nume
            [&numeAutor](const Autor& a) { return a.getNume() == numeAutor; });
        
        auto itEditura = std::find_if(edituri.begin(), edituri.end(),
        //Cauta editura in lista de edituri dupa nume
            [&numeEditura](const Editura& e) { return e.getNume() == numeEditura; });

        if (itAutor == autori.end () || itEditura == edituri.end()) 
        {
            throw std::runtime_error("Autor sau editura nu exista pentru cartea: " + titlu);
        }

        carti.emplace_back(titlu, isbn, *itAutor, *itEditura, anPublicare, gen, exemplareTotal);
        
    }
    
    return carti;
}