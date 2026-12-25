#ifdef AVEC_SWAP
  #include "tableau_notes_swap.hpp"   // partie B
#else
  #include "tableau_notes.hpp"        // partie A
#endif
#include <cassert>
#include <iostream>
#include <type_traits>
#include <vector>

static_assert(std::is_copy_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_assignable_v<TableauNotes>);

int main() {
    TableauNotes a{3};
    a.modifier(0, 12.5);

    // Copie : les deux objets sont indépendants
    TableauNotes b{a};
    b.modifier(0, 8.0);
    assert(a.note(0) == 12.5 && b.note(0) == 8.0);

    // Affectation par copie
    TableauNotes c{1};
    c = a;
    assert(c.taille() == 3 && c.note(0) == 12.5);

    // Auto-affectation (la référence évite un avertissement)
    TableauNotes& ref = c;
    c = ref;
    assert(c.taille() == 3 && c.note(0) == 12.5);

    // Déplacement
    TableauNotes d{std::move(a)};
    assert(d.note(0) == 12.5 && a.taille() == 0);

    // Affectation par déplacement
    TableauNotes e{1};
    e = std::move(d);
    assert(e.note(0) == 12.5);

    // Auto-affectation par déplacement
    TableauNotes& ref_e = e;
    e = std::move(ref_e);
    assert(e.taille() == 3 && e.note(0) == 12.5);

    // Destruction d'un objet déplacé
    {
        TableauNotes f{5};
        TableauNotes g{std::move(f)};
    }

    // Un objet déplacé peut recevoir une nouvelle valeur
    a = e;
    assert(a.note(0) == 12.5);

    // std::vector avec réallocations
    std::vector<TableauNotes> v;
    for (int i = 0; i < 20; ++i) {
        v.push_back(TableauNotes{4});
        v.back().modifier(0, i);
    }
    for (int i = 0; i < 20; ++i) assert(v[i].note(0) == i);

    std::cout << "Tous les tests sont passes\n";
}
