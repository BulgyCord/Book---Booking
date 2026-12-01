#pragma once

#include <string>
#include <ostream>
#include <utility>


class Autor {
  std::string nume;
  int anNastere;
public:
// constructor
  Autor(std::string nume_, int anNastere_);

  //getter
  const std::string& getNume() const;

  //operator de afisare << - se face doar cu friend pt atribute private
  friend std::ostream& operator<<(std::ostream& os, const Autor& a);
};