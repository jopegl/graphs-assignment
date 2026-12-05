#ifndef HEURISTICAS_GULOSOREATIVO_H
#define HEURISTICAS_GULOSOREATIVO_H

#include <vector>

#include "grafo/Grafo.h"
#include "solucao/Arvore.h"
#include "heuristicas/Problema.h"
#include "util/Aleatorio.h"


struct ResultadoReativo {
    Arvore melhorSolucao;
    int melhorValor = 0;
    double mediaValor = 0;
    double melhorAlfa = 0;
};

class GulosoReativo {

    private:
    static int sortearAlfa(std::vector<double> probabilidades, Aleatorio &rng);
    static void atualizarProbabilidades(
        std::vector<double> &probabilidades,
        const std::vector<double> &somaValores,
        const std::vector<int> &vezesUsado,
        int melhorValor,
        bool maximizacao
    );


    public: 
    static ResultadoReativo executar(
        Grafo &g,
        Problema &problema, 
        std::vector<double> alfas,
        int numIter,
        int tamBloco,
        Aleatorio &rng
    );

};

#endif 
