// Responsável: P2
#include "heuristicas/GulosoRandomizado.h"
#include <stdexcept>

ResultadoRandomizado GulosoRandomizado::executar(const Grafo &g,
                                                 const Problema &problema,
                                                 double alfa,
                                                 int numIter,
                                                 Aleatorio &rng)
{
    if (numIter <= 0)
        throw std::invalid_argument("Numero de iterações deve ser maior que 0");

    if (alfa < 0.0 || alfa > 1.0)
        throw std::invalid_argument("Alfa deve estar entre 0 e 1");

    Arvore melhorSolucao;
    int melhorValor = 0;
    double soma = 0.0;

    for (int i = 0; i < numIter; i++)
    {
        Arvore atual = problema.construir(g, alfa, rng);
        int valorAtual = problema.avaliar(atual);

        if (i == 0 || problema.melhor(valorAtual, melhorValor))
        {
            melhorSolucao = atual;
            melhorValor = valorAtual;
        }

        soma += valorAtual;
    }
    double mediaValor = soma / numIter;
    return {melhorSolucao, melhorValor, mediaValor};
}
