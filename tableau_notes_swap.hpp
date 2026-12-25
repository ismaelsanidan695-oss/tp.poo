#pragma once
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

class TableauNotes {
public:
    explicit TableauNotes(std::size_t n)
        : taille_{n}, notes_{new double[n]{}} {}

    ~TableauNotes() { delete[] notes_; }

    TableauNotes(const TableauNotes& autre)
        : taille_{autre.taille_}, notes_{new double[autre.taille_]} {
        std::copy_n(autre.notes_, taille_, notes_);
    }

    TableauNotes(TableauNotes&& autre) noexcept
        : taille_{std::exchange(autre.taille_, 0)},
          notes_{std::exchange(autre.notes_, nullptr)} {}

    // Un seul opérateur, pour la copie ET le déplacement
    TableauNotes& operator=(TableauNotes autre) noexcept {
        swap(*this, autre);
        return *this;
    }

    friend void swap(TableauNotes& a, TableauNotes& b) noexcept {
        using std::swap;
        swap(a.taille_, b.taille_);
        swap(a.notes_, b.notes_);
    }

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
