#include <cstddef>
#include <print>
#include <vector>

int main()
{
    std::vector<double> notes;
    for (int i{0}; i < 10; ++i) {
        notes.push_back(10.0 + i);
        std::println("taille {:>2}, capacite {:>2}", notes.size(), notes.capacity());
    }
    std::println("element[3] = {}", notes[3]);

    std::vector<double> copie = notes;
    std::println("copie[3] = {}", copie[3]);
    copie[3] = 99.0;
    std::println("apres modif copie : notes[3] = {}, copie[3] = {}", notes[3], copie[3]);
}
