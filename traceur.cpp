#include <version>
#ifdef __cpp_lib_print
  #include <print>
  using std::println;
#else   // g++ 13 ou plus ancien : <print> n'existe pas
  #include <format>
  #include <iostream>
  template <class... A>
  void println(std::format_string<A...> f, A&&... a) {
      std::cout << std::format(f, std::forward<A>(a)...) << '\n';
  }
#endif
#include <string>
#include <utility>
#include <vector>

// -DSANS_DEPLACEMENT : comme au TP 8
// -DSANS_NOEXCEPT    : déplacement sans noexcept
#ifdef SANS_NOEXCEPT
  #define NX
#else
  #define NX noexcept
#endif

class Traceur {
public:
    explicit Traceur(std::string nom) : nom_{std::move(nom)} {
        println("  + construction : {}", nom_);
    }
    Traceur(const Traceur& autre) : nom_{autre.nom_} {
        println("  * copie : {}", nom_);
    }
#ifndef SANS_DEPLACEMENT
    Traceur(Traceur&& autre) NX : nom_{std::move(autre.nom_)} {
        autre.nom_ = "(déplacé)";
        println("  ~ déplacement : {}", nom_);
    }
#endif
    ~Traceur() { println("  - destruction : {}", nom_); }
private:
    std::string nom_;
};

int main() {
    println("--- Variante 1 ---");
    {
        std::vector<Traceur> v;
        v.push_back(Traceur{"A"});
        v.push_back(Traceur{"B"});
        v.push_back(Traceur{"C"});
    }
    println("--- Variante 2 ---");
    {
        std::vector<Traceur> v;
        v.reserve(3);
        v.push_back(Traceur{"A"});
        v.push_back(Traceur{"B"});
        v.push_back(Traceur{"C"});
    }
    println("--- Variante 3 ---");
    {
        std::vector<Traceur> v;
        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
    }
    println("--- Variante 4 ---");
    {
        std::vector<Traceur> v;
        v.reserve(3);
        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
    }
}
