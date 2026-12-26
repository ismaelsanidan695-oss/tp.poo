// examen.hpp
#pragma once
#include <string>
class Examen {
public:
struct Creneau {
int jour; // 1 = lundi … 6 = samedi
int debutMinutes; // minutes depuis minuit
int dureeMinutes;
[[nodiscard]] constexpr int fin() const { return debutMinutes + dureeMinutes; }
};
/// @throws std::invalid_argument si les données sont invalides
[[nodiscard]] static Examen planifier(std::string codeUE, std::string salle, Creneau 
creneau);
[[nodiscard]] static int nombrePlanifies() { return nombrePlanifies_; }
[[nodiscard]] const std::string& codeUE() const { return codeUE_; }
[[nodiscard]] const std::string& salle() const { return salle_; }
[[nodiscard]] const Creneau& creneau() const { return creneau_; }
friend bool seChevauchent(const Examen& a, const Examen& b) // ami caché
{
return a.salle_ == b.salle_
&& a.creneau_.jour == b.creneau_.jour
&& a.creneau_.debutMinutes < b.creneau_.fin()
&& b.creneau_.debutMinutes < a.creneau_.fin();
}
private:
    Examen(std::string codeUE, std::string salle, Creneau creneau);
inline static int nombrePlanifies_{0};
std::string codeUE_;
std::string salle_;
    Creneau creneau_;
};