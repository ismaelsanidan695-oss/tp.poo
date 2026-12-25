#pragma once
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

// Pour la partie C :
//   -DSANS_NOEXCEPT    : déplacement sans noexcept
//   -DSANS_DEPLACEMENT : aucune opération de déplacement déclarée
#ifdef SANS_NOEXCEPT
  #define NX
#else
  #define NX noexcept
#endif

class TableauNotes {
public:
    explicit TableauNotes(std::size_t n)
        : taille_{n}, notes_{new double[n]{}} {}

    ~TableauNotes() { delete[] notes_; }

    TableauNotes(const TableauNotes& autre)
        : taille_{autre.taille_}, notes_{new double[autre.taille_]} {
        std::copy_n(autre.notes_, taille_, notes_);
    }

    TableauNotes& operator=(const TableauNotes& autre) {
        if (this != &autre) {
            double* copie = new double[autre.taille_]; // peut lever : *this intact
            std::copy_n(autre.notes_, autre.taille_, copie);
            delete[] notes_;
            notes_ = copie;
            taille_ = autre.taille_;
        }
        return *this;
    }

#ifndef SANS_DEPLACEMENT
    TableauNotes(TableauNotes&& autre) NX
        : taille_{std::exchange(autre.taille_, 0)},
          notes_{std::exchange(autre.notes_, nullptr)} {}

    TableauNotes& operator=(TableauNotes&& autre) NX {
        if (this != &autre) {
            delete[] notes_;
            notes_ = std::exchange(autre.notes_, nullptr);
            taille_ = std::exchange(autre.taille_, 0);
        }
        return *this;
    }
#endif

    std::size_t taille() const noexcept { return taille_; }
    double note(std::size_t i) const { verifier(i); return notes_[i]; }
    void modifier(std::size_t i, double v) { verifier(i); notes_[i] = v; }

private:
    void verifier(std::size_t i) const {
        if (i >= taille_) throw std::out_of_range{"indice invalide"};
    }
    std::size_t taille_;   // déclaré avant notes_ : initialisé en premier
    double* notes_;
};
