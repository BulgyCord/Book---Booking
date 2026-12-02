#include "Carte.h"
#include <algorithm>
#include <utility>
#include <stdexcept>

//constructorul este definit in fisierul cpp; move - mutam datele in loc sa le copiem;
Carte::Carte(std::string titlu_, std::string isbn_, Autor autor_, Editura editura_,int anPublicare_, std::string gen_, int exemplareTotal_)
    : titlu(std::move(titlu_)), isbn(std::move(isbn_)), autor(std::move(autor_)),
      editura(std::move(editura_)), anPublicare(anPublicare_), gen(std::move(gen_)),
      exemplareTotal(exemplareTotal_) 
      {
        if (exemplareTotal_ < 0) 
        {
            throw std::invalid_argument("Numarul total de exemplare nu poate fi negativ.");
        }
      }

//constructor de copiere definit in fisierul cpp
Carte::Carte(const Carte& other)
    : titlu(other.titlu), isbn(other.isbn), autor(other.autor), editura(other.editura),
      anPublicare(other.anPublicare), gen(other.gen),
      exemplareTotal(other.exemplareTotal), exemplareImprumutate(other.exemplareImprumutate) {}

//supraincarcare = -> copiem un obiect de tip carte in obiectul curent
Carte& Carte::operator=(const Carte& other) 
  {
    if (this != &other) 
    {
      titlu = other.titlu;
      isbn = other.isbn;
      autor = other.autor;
      editura = other.editura;
      anPublicare = other.anPublicare;
      gen = other.gen;
      exemplareTotal = other.exemplareTotal;
      exemplareImprumutate = other.exemplareImprumutate;
    }
    return *this;
  }
//getteri definiti in fisierul cpp
  const std::string& Carte::getISBN() const { return isbn; }
  const std::string& Carte::getGen() const { return gen; }
  const std::string& Carte::getTitlu() const { return titlu; }

//functii definiti in fisierul cpp
  int Carte::disponibile() const { return exemplareTotal - exemplareImprumutate; }
  bool Carte::imprumuta() 
  { 
    if (disponibile() <= 0) 
      return false; 
    exemplareImprumutate++; 
    return true; 
  }

  bool Carte::returneaza() 
  { 
    if (exemplareImprumutate <= 0) 
      return false; 
    exemplareImprumutate--;
    return true; 
  }
 
std::ostream&operator<<(std::ostream& os, const Carte& c) 
  {
    //exemplific ce face << pentru carti
    os << "Carte{\"" << c.titlu << "\" (" << c.isbn << ") " << c.autor << ", " << c.editura
       << ", an=" << c.anPublicare << ", gen=" << c.getGen()
       << ", disp=" << c.disponibile() << "/" << c.exemplareTotal << "}";
    return os;
  }