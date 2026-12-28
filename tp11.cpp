
// matrice.cpp
#include "matrice.hpp"
#include <format>
#include <ostream>
#include <stdexcept>
Matrice::Matrice(std::size_t lignes, std::size_t colonnes, double valeur)
: lignes_{lignes}, colonnes_{colonnes}, valeurs_(lignes * colonnes, valeur)
{
}
Matrice::Matrice(std::initializer_list<std::initializer_list<double>> lignes)
: lignes_{lignes.size()},
colonnes_{lignes.size() == 0 ? 0 : lignes.begin()->size()}
{
valeurs_.reserve(lignes_ * colonnes_);
for (const auto& ligne : lignes) {
if (ligne.size() != colonnes_) {
throw std::invalid_argument("Matrice : toutes les lignes doivent avoir la même longueur"); 
}
valeurs_.insert(valeurs_.end(), ligne.begin(), ligne.end());
}
}
void Matrice::verifierMemesDimensions(const Matrice& autre) const
{
if (lignes_ != autre.lignes_ || colonnes_ != autre.colonnes_) {
throw std::invalid_argument(std::format("Matrice : dimensions incompatibles ({}x{} et {}x{})",lignes_, colonnes_, autre.lignes_,autre.colonnes_));
}
}
Matrice& Matrice::operator+=(const Matrice& autre)
{
    verifierMemesDimensions(autre);
for (std::size_t k{0}; k < valeurs_.size(); ++k) {
valeurs_[k] += autre.valeurs_[k];
}
return *this;
}
Matrice& Matrice::operator-=(const Matrice& autre)
{
    verifierMemesDimensions(autre);
for (std::size_t k{0}; k < valeurs_.size(); ++k) {
valeurs_[k]-= autre.valeurs_[k];
}
return *this;
}
Matrice& Matrice::operator*=(double k)
{
for (double& v : valeurs_) {
        v *= k;
}
return *this;
}
Matrice operator*(const Matrice& a, const Matrice& b)
{
if (a.colonnes_ != b.lignes_) {
throw std::invalid_argument(std::format("Produit impossible : {}x{} par {}x{}",
                                                a.lignes_, a.colonnes_, b.lignes_,
b.colonnes_));
}
    Matrice r(a.lignes_, b.colonnes_); // parenthèses : pas le constructeur à liste
for (std::size_t i{0}; i < a.lignes_; ++i) {
for (std::size_t j{0}; j < b.colonnes_; ++j) {
double somme{0.0};
for (std::size_t k{0}; k < a.colonnes_; ++k) {
                somme += a(i, k) * b(k, j);
}
            r(i, j) = somme;
}
}
return r;
}
Matrice Matrice::transposee() const
{
    Matrice t(colonnes_, lignes_);
for (std::size_t i{0}; i < lignes_; ++i) {
for (std::size_t j{0}; j < colonnes_; ++j) {
            t(j, i) = (*this)(i, j);
}
}
return t;
}
std::ostream& operator<<(std::ostream& flux, const Matrice& m)
{
for (std::size_t i{0}; i < m.lignes_; ++i) {
for (std::size_t j{0}; j < m.colonnes_; ++j) {
            flux << std::format("{:8.2f}", m(i, j));
}
        flux << '\n';
}
return flux;
}
// main.cpp
#include "matrice.hpp"
#include <iostream>
int main()
{
const Matrice notes{
{12.0, 15.0, 9.0}, // étudiant 1
{14.0, 11.0, 16.0}, // étudiant 2
{8.0, 10.0, 12.0}, // étudiant 3
{17.0, 13.5, 15.0}, // étudiant 4
};
const Matrice coefficients{{4.0}, {3.0}, {2.0}}; // matrice colonne 3 x 1
constexpr double sommeCoefficients = 4.0 + 3.0 + 2.0;
const Matrice moyennes = (notes * coefficients) * (1.0 / sommeCoefficients);
std::cout << "Notes :\n" << notes
<< "Moyennes pondérées :\n" << moyennes;
}