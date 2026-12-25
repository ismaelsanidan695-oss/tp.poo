#include "chronometre.hpp"
#include "tableau_notes.hpp"
#include <vector>

int main() {
#ifdef AVEC_VECTOR
    Chronometre c{"std::vector<double>"};
    std::vector<std::vector<double>> v;
    for (int i = 0; i < 1000; ++i) v.push_back(std::vector<double>(10'000));
#else
    Chronometre c{"TableauNotes"};
    std::vector<TableauNotes> v;
    for (int i = 0; i < 1000; ++i) v.push_back(TableauNotes{10'000});
#endif
}
