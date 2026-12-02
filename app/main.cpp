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















// ====================== MAIN ======================
int main() {
  Autor a1{"Mihai Eminescu",1850};
  Editura e1{"Junimea","Iasi"};
  Carte c1{"Luceafarul","978-1",a1,e1,1883,"poezie",3};

  Cititor ct1{100, "Ana Pop", 2};
  Cititor ct2{101,"Ion Ionescu"};

  Biblioteca b;
  b.adaugaCarte(c1);
  b.inscrieCititor(ct1);
  b.inscrieCititor(ct2);

  std::cout << a1 << "\n" << e1 << "\n" << c1 << "\n" << ct1 << "\n" << b << "\n";

  std::cout << (b.imprumutaCarte(100,"978-1") ? "Imprumut reusit" : "Esuat") << "\n";
  std::cout << (b.imprumutaCarte(100,"978-1") ? "Imprumut reusit" : "Esuat") << "\n";
  std::cout << (b.imprumutaCarte(100,"978-1") ? "Imprumut reusit" : "Esuat") << "\n";
  std::cout << (b.returneazaCarte(101,"978-1") ? "Returnare reusita" : "Esuat") << "\n";
  std::cout << (b.returneazaCarte(100,"978-1") ? "Returnare reusita" : "Esuat") << "\n";
  

  return 0;
}