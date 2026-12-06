// Responsável: P2
#include "solucao/Verificador.h"

ResultadoVerificacao Verificador::verificar(const Grafo &g, const Arvore &t, int valorReportado)
{

    // Arvore Valida?:
    // 1. NumArestas = |V| - 1?
    if (t.getNumArestas() != g.getNumVertices() - 1 || t.getNumVertices() == 0)
        return {false, 0, "Não cumpri os requisitos minimos de uma arvore (vertices-1 arestas)"};

    // 2. validar numVertices e existencia das arestas em G
    if (t.getNumVertices() != g.getNumVertices())
    {
        return {false, 0, "Não cumpri os requisitos minimos de uma arvore geradora (conter todos os vertices do Grafo G)"};
    }

    for (const Aresta &a : t.getArestas())
    {
        if (!g.existeAresta(a.u, a.v))
        {
            return {false, 0, "Não cumpri os requisitos minimos de uma arvore geradora (Todas as arestas da Arvore devem estar presentes no Grafo)"};
        }
    }

    // 3. Arvore não possui laços
    bool temLaco = verificaLacos(t.getArestas());
    if (temLaco)
        return {false, 0, "Não cumpri os requisitos minimos de uma arvores (Possui laços)"};

    // 4. possui ciclos?
    std::vector<bool> visitado(t.getNumVertices(), false);

    std::vector<std::vector<int>> adj(t.getNumVertices());

    for (const Aresta &aresta : t.getArestas())
    {
        int u = aresta.u;
        int v = aresta.v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    bool ehAciclico = dfsEhAciclico(0, -1, visitado, adj);
    if (!ehAciclico)
        return {false, 0, "Não cumpri os requisitos minimos de uma arvores (contém ciclos)"};

    // 5. é conexo?:
    bool ehConexo = dfsEhConexo(visitado);
    if (!ehConexo)
        return {false, 0, "Não cumpri os requisitos minimos de uma arvores (Não é conexo)"};

    // 6. recontagem das Folhas:
    int numFolhas = recalculoDasFolhas(t);

    if (numFolhas == valorReportado)
        return {true, numFolhas, "Arvore Valida, e os valores reportados e recalculados são iguais"};
    else
        return {false, numFolhas, "Arvore Valida, mas os valores reportados e recalculados não são iguais"};
}

int Verificador::recalculoDasFolhas(const Arvore &t)
{
    std::vector<int> grauLocal(t.getNumVertices(), 0);
    for (const Aresta &a : t.getArestas())
    {
        grauLocal[a.u]++;
        grauLocal[a.v]++;
    }

    int numFolhas = 0;
    for (int i = 0; i < t.getNumVertices(); i++)
    {
        if (grauLocal[i] == 1)
            numFolhas++;
    }

    return numFolhas;
}

bool Verificador::verificaLacos(const std::vector<Aresta> &arestas)
{
    for (const Aresta &a : arestas)
    {
        if (a.u == a.v)
            return true;
    }
    return false;
}

bool Verificador::dfsEhAciclico(int v, int pai, std::vector<bool> &visitado, const std::vector<std::vector<int>> &adj)
{
    visitado[v] = true;
    for (int w : adj[v])
    {
        if (!visitado[w])
        {
            if (!dfsEhAciclico(w, v, visitado, adj))
                return false;
        }
        else if (w != pai)
            return false;
    }
    return true;
}

bool Verificador::dfsEhConexo(const std::vector<bool> &visitado)
{
    for (int i = 0; i < visitado.size(); i++)
    {
        if (!visitado[i])
            return false;
    }
    return true;
}
