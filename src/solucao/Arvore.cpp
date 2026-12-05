// Responsável: P2
#include "solucao/Arvore.h"
#include <stdexcept>

// TODO: implementar
Arvore::Arvore() { this->numVertices = 0; }

Arvore::Arvore(int n)
{
    if (n < 0)
        throw std::out_of_range("Indice Invalido para num de vertices");
    this->numVertices = n;
    this->grau.assign(n, 0);
    this->arestas = {};
}

void Arvore::adicionarAresta(int u, int v)
{

    if ((u < 0 || u >= this->numVertices) || (v < 0 || v >= this->numVertices))
        throw std::out_of_range("Indice dos Vertices estão fora do limite (0 a n)");

    Aresta aresta = {u, v};
    this->arestas.push_back(aresta);

    this->grau[u]++;
    this->grau[v]++;
}

int Arvore::getGrauVertice(int v) const
{
    if (v < 0 || v >= this->numVertices)
        throw std::out_of_range("Indice dos Vertice esta fora do limite (0 a n)");

    return this->grau[v];
}

int Arvore::getNumVertices() const
{
    return this->numVertices;
}

int Arvore::getNumArestas() const
{
    return this->arestas.size();
}

const std::vector<Aresta> &Arvore::getArestas() const
{
    return this->arestas;
}
