#ifndef HEURISTICAS_GULOSO_H
#define HEURISTICAS_GULOSO_H

#include "grafo/Grafo.h"
#include "solucao/Arvore.h"
#include "heuristicas/Problema.h"
#include "util/Aleatorio.h"
// Responsável: P1
// TODO: declarar a classe Guloso

struct ResultadoGuloso{
    Arvore solucao;
    int valor = 0;
    double tempoSegundos = 0.0;
};


class Guloso{

public:
    static ResultadoGuloso executar(const Grafo& g, const Problema& problema, Aleatorio& numeroAleatorio);
    static ResultadoGuloso executar(const Grafo& g, const Problema& problema);
};

#endif // HEURISTICAS_GULOSO_H
