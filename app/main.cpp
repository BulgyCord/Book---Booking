#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include "Autor.h"
#include "Editura.h"
#include "Carte.h"
#include "Cititor.h"
#include "Biblioteca.h"
#include "CitireDate.h"
#include <exception>


// ====================== MAIN ======================
int main() {
    // Citirea autorilor si editurilor din fisierele JSON
    std::vector<Autor> autori;
    std::vector<Editura> edituri;
    std::vector<Cititor> cititori;
    std::vector<Carte> carti;

    // Citirea datelor din fisierele JSON si tratarea exceptiilor
    try
    {
        autori = CitesteAutori("assets/autori.json");
        edituri = CitesteEdituri("assets/edituri.json");
        cititori = CitesteCititori("assets/cititori.json");
        carti = CitesteCarti("assets/carti.json", autori, edituri);

        // Afisarea autorilor si editurilor citite
        for (const auto& autor : autori) 
        {
            std::cout << autor << '\n';
        }
        for (const auto& editura : edituri) 
        {
            std::cout << editura << '\n';
        }
        for (const auto& cititor : cititori) 
        {
            std::cout << cititor << '\n';
        }
        for (const auto& carte : carti) 
        {
            std::cout << carte << '\n';
        }
    }
    // Tratarea exceptiilor aruncate de functiile de citire
    catch (const std::exception& eroare)
    {   // Afisarea mesajului de eroare 
        std::cerr << eroare.what() << '\n';
        return 1;
    }

    if (autori.empty()) 
    {
        std::cerr << "Nu s-au gasit autori in fisierul JSON.\n";
        return 1;
    }

    if (edituri.empty()) 
    {
        std::cerr << "Nu s-au gasit edituri in fisierul JSON.\n";
        return 1;
    }

    if (cititori.empty()) 
    {
        std::cerr << "Nu s-au gasit cititori in fisierul JSON.\n";
        return 1;
    }

    if (carti.empty()) 
    {
        std::cerr << "Nu s-au gasit carti in fisierul JSON.\n";
        return 1;
    }

    Autor a1 = autori.front();
    Editura e1 = edituri.front();
    Carte c1{"Luceafarul","978-1",a1,e1,1883,"poezie",3};
    Cititor ct1 = cititori.front();

    Biblioteca b;

    // Adauga cartile in biblioteca
    for (const auto& carte : carti)
        {
            b.adaugaCarte(carte);
        }
    // Adauga cititorii in biblioteca
    for (const auto& cititor : cititori)
    {
        b.inscrieCititor(cititor);
    }

    std::cout << a1 << "\n" << e1 << "\n" << c1 << "\n" << ct1 << "\n" << b << "\n";

    std::cout << (b.imprumutaCarte(100,"978-1") ? "Imprumut reusit" : "Esuat") << "\n";
    std::cout << (b.imprumutaCarte(100,"978-1") ? "Imprumut reusit" : "Esuat") << "\n";
    std::cout << (b.imprumutaCarte(100,"978-1") ? "Imprumut reusit" : "Esuat") << "\n";
    std::cout << (b.returneazaCarte(101,"978-1") ? "Returnare reusita" : "Esuat") << "\n";
    std::cout << (b.returneazaCarte(100,"978-1") ? "Returnare reusita" : "Esuat") << "\n";
    

    return 0;
}