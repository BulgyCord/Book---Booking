#pragma once

#include <string>
#include <ostream>

#include "Autor.h"
#include "Editura.h"

class Carte {
  std::string titlu;
  std::string isbn; // nr de identificare
  Autor autor;  //variabila de tipul unei clase facute deja
  Editura editura;
  int anPublicare;
  std::string gen;
  int exemplareTotal{1}; // valoare default 1
  int exemplareImprumutate{0};

public:
// constructor;
  Carte(std::string titlu_, std::string isbn_, Autor autor_, Editura editura_,
        int anPublicare_, std::string gen_, int exemplareTotal_ = 1);

  // constructor de copiere (primeste un obiect de tip carte)
  Carte(const Carte& other);

  //supraincarcare = -> copiem un obiect de tip carte in obiectul curent
  Carte& operator=(const Carte& other);

  //destructor
  ~Carte() = default;

  //gettteri
  const std::string& getISBN() const;
  const std::string& getGen() const;
  const std::string& getTitlu() const;

  //functii
  int disponibile() const;

  bool imprumuta();

  bool returneaza();

  //operator de afisare << - se face cu friend
  friend std::ostream& operator<<(std::ostream& os, const Carte& c);
};