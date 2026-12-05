// Responsável: P3
#include "heuristicas/ListaCandidatos.h"

#include "util/Aleatorio.h"

#include <algorithm>
#include <stdexcept>

std::vector<std::size_t> ListaCandidatos::filtrar(const std::vector<double>& notas,
                                                double alfa, SentidoNota sentido) {
    if (!(alfa >= 0.0 && alfa <= 1.0)) {
        throw std::invalid_argument("Alfa deve estar entre 0 e 1");
    }
    if (notas.empty()) {
        return {};
    }
    const auto [minimo, maximo] = std::minmax_element(notas.begin(), notas.end());
    const bool maximizar = sentido == SentidoNota::Maximizar;
    const double melhor = maximizar ? *maximo : *minimo;
    const double pior = maximizar ? *minimo : *maximo;
    // Interpolação entre os extremos, inclusive quando um deles é negativo.
    const double limite = (1.0 - alfa) * melhor + alfa * pior;

    std::vector<std::size_t> indices;
    for (std::size_t i = 0; i < notas.size(); ++i) {
        const bool elegivel = maximizar ? notas[i] >= limite : notas[i] <= limite;
        if (elegivel || notas[i] == melhor) {
            indices.push_back(i);
        }
    }
    return indices;
}

std::optional<std::size_t> ListaCandidatos::sortear(const std::vector<double>& notas,
                                                   double alfa, SentidoNota sentido,
                                                   Aleatorio& rng) {
    const auto indices = filtrar(notas, alfa, sentido);
    if (indices.empty()) {
        return std::nullopt;
    }
    if (alfa == 0.0 || indices.size() == 1) {
        return indices.front();
    }
    return indices[rng.sortearIndice(indices.size())];
}
