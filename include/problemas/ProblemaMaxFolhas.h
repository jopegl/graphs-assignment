#ifndef PROBLEMAS_PROBLEMAMAXFOLHAS_H
#define PROBLEMAS_PROBLEMAMAXFOLHAS_H

// Responsável: P4 (construtivo do tema A: árvore geradora com máximo de folhas)

#include <string>

#include "heuristicas/Problema.h"
#include "grafo/Grafo.h"
#include "solucao/Arvore.h"
#include "util/Aleatorio.h"
#include "heuristicas/ListaCandidatos.h"

class ProblemaMaxFolhas : public Problema
{
public:
    int avaliar(const Arvore &t) const override;

    bool melhor(int a, int b) const override;

    Arvore construir(const Grafo &g, double alfa, Aleatorio &rng) const override;

    std::string nome() const override;
};

#endif