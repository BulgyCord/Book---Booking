#include "Biblioteca.h"

void Biblioteca::adaugaCarte(const Carte& c) 
  { 
    carti.emplace(c.getISBN(), c);
  }
  void Biblioteca::inscrieCititor(const Cititor& c) 
  { 
    cititori.emplace(c.getId(), c); 
  }
//functia de imprumutare
  bool Biblioteca::imprumutaCarte(int idCititor, const std::string& isbn) {
    auto itC = cititori.find(idCititor);
    auto itB = carti.find(isbn);
    //daca nu exista carti sau cititori cu id respectiv isbn atunci e fals
    if (itC==cititori.end() || itB==carti.end()) return false;
    //daca cititorul nu poate imprumuta - fals
    if (!itC->second.poateImprumuta()) return false;
    //daca nu sunt carti de imprumutat - fals
    if (!itB->second.imprumuta()) return false;
    //adauga la imprumuturile cititorului 
    itC->second.imprumuta(isbn);
    return true;
  }

  bool Biblioteca::returneazaCarte(int idCititor, const std::string& isbn) {
    auto itC = cititori.find(idCititor);
    auto itB = carti.find(isbn);
    if (itC==cititori.end() || itB==carti.end()) return false;
    if (!itC->second.returneaza(isbn)) return false;
    return itB->second.returneaza();
  }
//friend pt operatorul de afisare a numarului de carti si de cititori ai bibliotecii
  std::ostream& operator<<(std::ostream& os, const Biblioteca& b) {
    os << "Biblioteca{carti=" << b.carti.size() << ", cititori=" << b.cititori.size() << "}";
    return os;
  }