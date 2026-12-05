// Responsável: P3
#include "heuristicas/ListaCandidatos.h"
#include "util/Aleatorio.h"

#include <cassert>
#include <cstddef>
#include <stdexcept>
#include <vector>

int main() {
    using Indices = std::vector<std::size_t>;
    const auto minimizar = SentidoNota::Minimizar;
    const auto maximizar = SentidoNota::Maximizar;
    const std::vector<double> notas{6, 2, 4, 10, 2, 8};

    assert((ListaCandidatos::filtrar(notas, 0.0, minimizar) == Indices{1, 4}));
    assert((ListaCandidatos::filtrar(notas, 0.25, minimizar) == Indices{1, 2, 4}));
    assert((ListaCandidatos::filtrar(notas, 1.0, minimizar) == Indices{0, 1, 2, 3, 4, 5}));
    assert((ListaCandidatos::filtrar(notas, 0.0, maximizar) == Indices{3}));
    assert((ListaCandidatos::filtrar(notas, 0.25, maximizar) == Indices{3, 5}));
    assert((ListaCandidatos::filtrar(notas, 1.0, maximizar) == Indices{0, 1, 2, 3, 4, 5}));
    assert((ListaCandidatos::filtrar({-4, -4}, 0.3, maximizar) == Indices{0, 1}));
    assert(ListaCandidatos::filtrar({}, 0.5, minimizar).empty());

    Aleatorio rng(12345);
    Aleatorio repeticao(12345);
    assert(ListaCandidatos::sortear({}, 0.5, minimizar, rng) == std::nullopt);
    assert(ListaCandidatos::sortear(notas, 0.0, minimizar, rng) == 1);
    assert(ListaCandidatos::sortear({7}, 0.5, maximizar, rng) == 0);
    for (int i = 0; i < 50; ++i) {
        const auto indice = ListaCandidatos::sortear(notas, 0.25, minimizar, rng);
        assert(indice == 1 || indice == 2 || indice == 4);
        assert(indice == ListaCandidatos::sortear(notas, 0.25, minimizar, repeticao));
    }

    bool rejeitouAlfaInvalido = false;
    try {
        ListaCandidatos::filtrar(notas, 1.1, minimizar);
    } catch (const std::invalid_argument&) {
        rejeitouAlfaInvalido = true;
    }
    assert(rejeitouAlfaInvalido);
}
