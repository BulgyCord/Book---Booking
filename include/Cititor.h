#pragma once

#include <string>
#include <ostream>
#include <unordered_map>
#include <utility>

class Cititor {
  int id{};
  std::string nume;
  //stocheaza imprumuturile active (isbn = cheie, nr. de exemplare = valoare))
  std::unordered_map<std::string,int> active;
  int limita{5}; // 5 = valoare default
  
public:
  //constructor
  Cititor(int id_, std::string nume_, int limita_=5);

  //getter
  int getId() const;

  //functii
  //cititorul nu poate avea mai mult de 5 carti imprumutate activ 
  bool poateImprumuta() const;

  //nr de exemplare al cartii respective creste
  void imprumuta(const std::string& isbn);

  
  bool returneaza(const std::string& isbn);

  //supraincarcare operator <<
  friend std::ostream& operator<<(std::ostream& os, const Cititor& c);
};