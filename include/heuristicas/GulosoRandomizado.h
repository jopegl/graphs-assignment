#ifndef HEURISTICAS_GULOSORANDOMIZADO_H
#define HEURISTICAS_GULOSORANDOMIZADO_H

#include "grafo/Grafo.h"
#include "solucao/Arvore.h"
#include "heuristicas/Problema.h"
// Responsável: P2
// TODO: declarar a classe GulosoRandomizado
struct ResultadoRandomizado
{
    Arvore melhorSolucao;
    int melhorValor;
    double mediaValor;
};

class GulosoRandomizado
{
public:
    static ResultadoRandomizado executar(
        const Grafo &g,
        const Problema &problema,
        double alfa,
        int numIter,
        Aleatorio &rng);
};

#endif // HEURISTICAS_GULOSORANDOMIZADO_H
