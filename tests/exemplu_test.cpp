// Main ships no test framework on purpose: plain assert / static_assert only.
// Full framework examples live on tests/gtest and tests/Boost-ext-ut branches.

// assert() disappears when NDEBUG is defined (Release, RelWithDebInfo): the
// binary would exit 0 having checked nothing, and CI would call that a pass.
// Keep the checks on in every build type.
#undef NDEBUG
#include <cassert>
#include <stdexcept>

#include "Example.h"      // the library under test; include/ comes from oop
#include "Autor.h"
#include "Editura.h"
#include "Carte.h"
#include "Biblioteca.h"

static_assert(Example::limit > 0, "the invariant below assumes a positive limit");

// checked through the public interface only: the helper behind the invariant is
// file-local in src/Example.cpp and cannot even be named here
int main() {
    Example e;
    assert(e.value() == 0);

    e.add(7);
    assert(e.value() == 7);
    e.add(-7);
    assert(e.value() == 0);

    bool threw = false;
    try {
        e.add(-1);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw && "add() must refuse to go below 0");
    assert(e.value() == 0 && "a failed call leaves the object untouched");

    threw = false;
    try {
        e.add(Example::limit + 1);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw && "add() must refuse to go above limit");

    threw = false;
    try {
        Example broken{Example::limit + 1};
        (void) broken;
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw && "the constructor must not hand out a broken object either");


    // Pregatim datele pentru test.
    Autor a1{"Mihai Eminescu", 1850};
    Autor a2{"Ion Creanga", 1837};
    Editura e1{"Junimea", "Iasi"};

    Carte c1{"Luceafarul", "978-1", a1, e1, 1883, "poezie", 3};
    Carte c2{"Amintiri din copilarie", "978-2", a2, e1, 1881, "proza", 5};

    Biblioteca b;
    b.adaugaCarte(c1);
    b.adaugaCarte(c2);

    // Verificam ca gasim cartea potrivita.
    const auto rezultate = b.cautaDupaTitlu("Amintiri");

    assert(rezultate.size() == 1);
    assert(rezultate.front().getISBN() == "978-2");

    // Un titlu inexistent nu produce rezultate.
    assert(b.cautaDupaTitlu("Titlu inexistent").empty());

    // O cautare goala returneaza toate cartile.
    assert(b.cautaDupaTitlu("").size() == 2);

    return 0;
}
