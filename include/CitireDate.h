#pragma once

#include <string>
#include <vector>

#include "Autor.h"
#include "Editura.h"
#include "Cititor.h"
#include "Carte.h"

std::vector<Autor> CitesteAutori(const std::string& caleFisier);
std::vector<Editura> CitesteEdituri(const std::string& caleFisier);
std::vector<Cititor> CitesteCititori(const std::string& caleFisier);
std::vector<Carte> CitesteCarti(
    const std::string& caleFisier,
    const std::vector<Autor>& autori,
    const std::vector<Editura>& edituri
);