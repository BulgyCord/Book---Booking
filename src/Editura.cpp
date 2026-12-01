#include "Editura.h"
#include <utility>

Editura::Editura(std::string nume_, std::string oras_) : nume(std::move(nume_)), oras(std::move(oras_)) {}
const std::string& Editura::getNume() const 
    {
     return nume;
     }
std::ostream& operator<<(std::ostream& os, const Editura& e) 
    {
    os << "Editura{" << e.nume << ", " << e.oras << "}";
    return os;
    }