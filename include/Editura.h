#pragma once

#include <string>
#include <ostream>

class Editura {
  std::string nume;
  std::string oras;
public:
  Editura(std::string nume_, std::string oras_);

  const std::string& getNume() const;
  
  friend std::ostream& operator<<(std::ostream& os, const Editura& e);
};