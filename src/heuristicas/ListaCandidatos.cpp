// Responsável: P3
#include "heuristicas/ListaCandidatos.h"

#include "util/Aleatorio.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

using namespace std;

vector<size_t> ListaCandidatos::filtrar(const vector<double> &notas,
                                        double alfa, SentidoNota sentido)
{
    if (!(alfa >= 0.0 && alfa <= 1.0))
    {
        throw invalid_argument("Alfa deve estar entre 0 e 1");
    }
    if (notas.empty())
    {
        return {};
    }

    vector<size_t> lc(notas.size());
    for (size_t i = 0; i < lc.size(); ++i)
    {
        lc[i] = i;
    }
    const bool maximizar = sentido == SentidoNota::Maximizar;
    stable_sort(lc.begin(), lc.end(), [&](size_t a, size_t b)
                { return maximizar ? notas[a] > notas[b] : notas[a] < notas[b]; });

    const double produto = alfa * static_cast<double>(lc.size());
    const size_t k = max<size_t>(
        1, static_cast<size_t>(ceil(produto - 1e-9)));
    lc.resize(min(k, lc.size()));
    return lc;
}

optional<size_t> ListaCandidatos::sortear(const vector<double> &notas,
                                          double alfa, SentidoNota sentido,
                                          Aleatorio &rng)
{
    const auto indices = filtrar(notas, alfa, sentido);
    if (indices.empty())
    {
        return nullopt;
    }
    if (alfa == 0.0 || indices.size() == 1)
    {
        return indices.front();
    }
    return indices[rng.sortearIndice(indices.size())];
}