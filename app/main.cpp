#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

class Autor {
  std::string nume;
  int anNastere;
public:
/// constructor; move - mutam datele in loc sa le copiem
  Autor(std::string nume_, int anNastere_) : nume(std::move(nume_)), anNastere(anNastere_) {}

  //getter
  const std::string& getNume() const { return nume; }

  //supraincarcare << - se face doar cu friend
  friend std::ostream& operator<<(std::ostream& os, const Autor& a) 
  {
    //exemplific ce face << pentru autor
    os << "Autor{" << a.getNume() << ", n. " << a.anNastere << "}";
    return os;
  }
};

class Editura {
  std::string nume;
  std::string oras;
public:
  Editura(std::string nume_, std::string oras_) : nume(std::move(nume_)), oras(std::move(oras_)) {}
  const std::string& getNume() const { return nume; }
  friend std::ostream& operator<<(std::ostream& os, const Editura& e) {
    os << "Editura{" << e.nume << ", " << e.oras << "}";
    return os;
  }
};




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
/// constructor; move - mutam datele in loc sa le copiem;
  Carte(std::string titlu_, std::string isbn_, Autor autor_, Editura editura_,
        int anPublicare_, std::string gen_, int exemplareTotal_ = 1)
    : titlu(std::move(titlu_)), isbn(std::move(isbn_)), autor(std::move(autor_)),
      editura(std::move(editura_)), anPublicare(anPublicare_), gen(std::move(gen_)),
      exemplareTotal(std::max(1, exemplareTotal_)) {}

  // constructor de copiere (primeste un obiect de tip carte)
  Carte(const Carte& other)
    : titlu(other.titlu), isbn(other.isbn), autor(other.autor), editura(other.editura),
      anPublicare(other.anPublicare), gen(other.gen),
      exemplareTotal(other.exemplareTotal), exemplareImprumutate(other.exemplareImprumutate) {}

  //supraincarcare = -> copiem un obiect de tip carte in obiectul curent
  Carte& operator=(const Carte& other) 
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

  //destructor
  ~Carte() = default;

  //gettteri
  const std::string& getISBN() const { return isbn; }
  const std::string& getGen() const { return gen; }

  //functii
  int disponibile() const { return exemplareTotal - exemplareImprumutate; }

  bool imprumuta() 
  { 
    if (disponibile() <= 0) 
      return false; 
    exemplareImprumutate++; 
    return true; 
  }

  bool returneaza() 
  { 
    if (exemplareImprumutate <= 0) 
      return false; 
    exemplareImprumutate--;
    return true; 
  }

  //supraincarcare << - se face doar cu friend
  friend std::ostream& operator<<(std::ostream& os, const Carte& c) 
  {
    //exemplific ce face << pentru carti
    os << "Carte{\"" << c.titlu << "\" (" << c.isbn << ") " << c.autor << ", " << c.editura
       << ", an=" << c.anPublicare << ", gen=" << c.getGen()
       << ", disp=" << c.disponibile() << "/" << c.exemplareTotal << "}";
    return os;
  }
};






class Cititor {
  int id{};
  std::string nume;
  //stocheaza imprumuturile active (isbn = index, nr. de exemplare = valoare))
  std::unordered_map<std::string,int> active;
  int limita{5}; // 5 = valoare default
  
public:
  //constructor
  Cititor(int id_, std::string nume_, int limita_=5) : id(id_), nume(std::move(nume_)), limita(limita_) {}

  //getter
  int getId() const { return id; }

  //functii
  //cititorul poate nu poate avea mai mult de 5 carti imprumutate activ
  bool poateImprumuta() const 
  { 
    int total = 0;
    //suma nr de exemplare imprumutate
    for (const auto& [isbn, nr] : active) 
    {
      total += nr;
    }
    //daca totalul e mai mic decat limita poate imprumuta  
    return total < limita;
  }

  //nr de exemplare al cartii respective creste
  void imprumuta(const std::string& isbn) { active[isbn]++; }

  
  bool returneaza(const std::string& isbn) 
  {
    //cauta isbn-ul in imprumuturile cititorului
    auto it = active.find(isbn);
    //daca nu gaseste cartea, opreste operatia
    if (it==active.end()) return false;
    //scade nr exemplarelor si elimina inregistrarea daca ajunge la 0
    if (--it->second == 0) active.erase(it);
    return true;
  }

  //supraincarcare operator <<
  friend std::ostream& operator<<(std::ostream& os, const Cititor& c) 
  {
    os << "Cititor{" << c.id << ", " << c.nume << ", active=" << c.active.size() << "}";
    return os;
  }
};




//gestioneaza colectiile de carti si de cititori din biblioteca si coordoneaza imprumuturile
class Biblioteca {
  //pastrez obiectele carte identificate prin isbn
  std::unordered_map<std::string,Carte> carti;
  //la fel iar pt cititor identific prin id 
  std::unordered_map<int,Cititor> cititori;
public:
//adauga in colectii elemente noi 
  void adaugaCarte(const Carte& c) 
  { 
    carti.emplace(c.getISBN(), c);
  }
  void inscrieCititor(const Cititor& c) 
  { 
    cititori.emplace(c.getId(), c); 
  }
//functia de imprumutare
  bool imprumutaCarte(int idCititor, const std::string& isbn) {
    auto itC = cititori.find(idCititor);
    auto itB = carti.find(isbn);
    //daca nu exista carti sau cititori cu id respectiv isbn atunci e fals
    if (itC==cititori.end() || itB==carti.end()) return false;
    //daca cititorul nu poate imprumuta - fals
    if (!itC->second.poateImprumuta()) return false;
    //daca nu sunt carti de imprumutat - fals
    if (!itB->second.imprumuta()) return false;
    //adauga la imprumuturile cititorului 
    itC->second.imprumuta(isbn);
    return true;
  }

  bool returneazaCarte(int idCititor, const std::string& isbn) {
    auto itC = cititori.find(idCititor);
    auto itB = carti.find(isbn);
    if (itC==cititori.end() || itB==carti.end()) return false;
    if (!itC->second.returneaza(isbn)) return false;
    return itB->second.returneaza();
  }
//friend pt operatorul de afisare a numarului de carti si de cititori ai bibliotecii
  friend std::ostream& operator<<(std::ostream& os, const Biblioteca& b) {
    os << "Biblioteca{carti=" << b.carti.size() << ", cititori=" << b.cititori.size() << "}";
    return os;
  }
};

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