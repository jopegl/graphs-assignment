#ifndef SOLUCAO_VERIFICADOR_H
#define SOLUCAO_VERIFICADOR_H

// Responsável: P2
// TODO: declarar a classe Verificador
#include <string>
#include <vector>
#include "grafo/Grafo.h"
#include "solucao/Arvore.h"

struct ResultadoVerificacao
{
    bool valida;
    int valorRecalculado;
    std::string motivo; // opcional: útil para diagnosticar falhas em test_verificador.cpp
};

class Verificador
{
private:
    static int recalculoDasFolhas(const Arvore &t);
    static bool verificaLacos(const std::vector<Aresta> &arestas);
    static bool dfsEhAciclico(int v, int pai, std::vector<bool> &visitado, const std::vector<std::vector<int>> &adj);
    static bool dfsEhConexo(const std::vector<bool> &visitado);

public:
    static ResultadoVerificacao verificar(const Grafo &g, const Arvore &t, int valorReportado);
};

#endif // SOLUCAO_VERIFICADOR_H
