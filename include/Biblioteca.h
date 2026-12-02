#pragma once

#include <string>
#include <ostream>
#include <unordered_map>
#include <vector>

#include "Carte.h"
#include "Cititor.h"

//gestioneaza colectiile de carti si de cititori din biblioteca si coordoneaza imprumuturile
class Biblioteca {
  //pastrez obiectele carte identificate prin isbn
  std::unordered_map<std::string,Carte> carti;
  //la fel iar pt cititor identific prin id 
  std::unordered_map<int,Cititor> cititori;

public:
//adauga in colectii elemente noi 
  void adaugaCarte(const Carte& c);
  void inscrieCititor(const Cititor& c);

  std::vector<Carte> cautaDupaTitlu(const std::string& fragment) const;

//functia de imprumutare
  bool imprumutaCarte(int idCititor, const std::string& isbn);

  bool returneazaCarte(int idCititor, const std::string& isbn);
//friend pt operatorul de afisare a numarului de carti si de cititori ai bibliotecii
  friend std::ostream& operator<<(std::ostream& os, const Biblioteca& b);
};