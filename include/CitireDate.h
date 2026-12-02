#pragma once

#include <string>
#include <vector>

#include "Autor.h"
#include "Editura.h"
#include "Cititor.h"

std::vector<Autor> CitesteAutori(const std::string& caleFisier);
std::vector<Editura> CitesteEdituri(const std::string& caleFisier);
std::vector<Cititor> CitesteCititori(const std::string& caleFisier);