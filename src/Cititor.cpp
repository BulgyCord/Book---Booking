#include "Cititor.h"
#include <utility>
#include <stdexcept>

//constructor definit in fisierul cpp
Cititor::Cititor(int id_, std::string nume_, int limita_) : id(id_), nume(std::move(nume_)), limita(limita_) 
{
      if (limita_ < 0)
      {
        throw std::invalid_argument(
            "Limita de imprumut nu poate fi negativa."
        );
      }
}

//getter definit in fisierul cpp
int Cititor::getId() const { return id; }

  //functii
  //cititorul nu poate avea mai mult de 5 carti imprumutate activ 
  bool Cititor::poateImprumuta() const 
  { 
    int total = 0;
    //suma nr de exemplare imprumutate
    for (const auto& [isbn, nr] : active) 
    {
      total += nr;
    }
    //daca totalul e mai mic decat limita poate imprumuta  
    return total < limita;
  }

    //nr de exemplare al cartii respective creste
  void Cititor::imprumuta(const std::string& isbn) 
  { 
    active[isbn]++;
 }

   bool Cititor::returneaza(const std::string& isbn) 
  {
    //cauta isbn-ul in imprumuturile cititorului
    auto it = active.find(isbn);
    //daca nu gaseste cartea, opreste operatia
    if (it==active.end()) return false;
    //scade nr exemplarelor si elimina inregistrarea daca ajunge la 0
    if (--it->second == 0) active.erase(it);
    return true;
  }

  std::ostream& operator<<(std::ostream& os, const Cititor& c) 
  {
    os << "Cititor{" << c.id << ", " << c.nume << ", active=" << c.active.size() << "}";
    return os;
  }