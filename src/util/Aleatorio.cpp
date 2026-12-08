
#include "util/Aleatorio.h"

#include <cmath>
#include <random>
#include <stdexcept>

using namespace std;

Aleatorio::Aleatorio(std::uint32_t semente) { gerador.seed(semente); }

int Aleatorio::sortearInteiro(int min, int max)
{
    std::uniform_int_distribution<int> sorteador(min, max);
    return sorteador(gerador);
}

std::size_t Aleatorio::sortearIndice(std::size_t quantidade)
{
    if (quantidade == 0)
    {
        throw std::invalid_argument("O sorteio exige pelo menos um candidato");
    }
    std::uniform_int_distribution<std::size_t> sorteador(0, quantidade - 1);
    return sorteador(gerador);
}

std::size_t Aleatorio::sortearIndicePonderado(const std::vector<double> &pesos)
{
    double soma = 0.0;
    for (const double peso : pesos)
    {
        if (!std::isfinite(peso) || peso < 0.0)
        {
            throw std::invalid_argument("Os pesos do sorteio devem ser finitos e não negativos");
        }
        soma += peso;
    }
    if (!std::isfinite(soma) || soma == 0.0)
    {
        throw std::invalid_argument("A soma dos pesos deve ser positiva e finita");
    }
    std::discrete_distribution<std::size_t> sorteador(pesos.begin(), pesos.end());
    return sorteador(gerador);
}