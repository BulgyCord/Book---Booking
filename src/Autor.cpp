#include "Autor.h"

//constructorul este definit in fisierul cpp
Autor::Autor(std::string nume_, int anNastere_) : nume(std::move(nume_)), anNastere(anNastere_) {}

//getter definit in fisierul cpp
const std::string& Autor::getNume() const 
{
     return nume; 
}

std::ostream& operator<<(std::ostream& os, const Autor& a)
{
    //exemplific ce face << pentru autor
    os << "Autor{" << a.getNume() << ", n. " << a.anNastere << "}";
    return os;
}