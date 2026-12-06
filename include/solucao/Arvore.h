#ifndef SOLUCAO_ARVORE_H
#define SOLUCAO_ARVORE_H

// Responsável: P2
// TODO: declarar a classe Arvore
#include <vector>

struct Aresta
{
    int u;
    int v;
};
class Arvore
{

private:
    int numVertices;
    std::vector<int> grau;
    std::vector<Aresta> arestas;

public:
    Arvore();
    Arvore(int n);
    void adicionarAresta(int u, int v);
    int getGrauVertice(int v) const;
    int getNumVertices() const;
    int getNumArestas() const;
    const std::vector<Aresta> &getArestas() const;
};

#endif // SOLUCAO_ARVORE_H
