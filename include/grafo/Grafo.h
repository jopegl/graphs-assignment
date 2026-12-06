#ifndef GRAFO_GRAFO_H
#define GRAFO_GRAFO_H

#include <iostream>

// Responsável: P1

struct Node{
    int vertice;
    Node* proximo;

    Node(int vertice){
        this->vertice = vertice;
        this->proximo = nullptr;
    }

};

class Grafo{

private:
    int numVertices;
    int qtdArestas;
    Node** listaAdjacente;

public:
    Grafo(int numVertices);
    ~Grafo();

    bool existeAresta(int vertice1, int vertice2) const;
    void adicionarAresta(int vertice1, int vertice2);
    Node* getVizinhos(int vertice) const;

    int getNumVertices() const;
    int numArestas() const;
    int grau(int vertice) const;
    bool ehConexo() const;
    void DFS(int vertice, bool visitado[]) const;
};

#endif
