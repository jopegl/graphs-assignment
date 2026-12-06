// Responsável: P1
#include "grafo/Grafo.h"
#include <stdexcept>
using namespace std;

Grafo::Grafo(int numVertices)
{
    if (numVertices <= 0)
    {
        throw invalid_argument("Número de vértices inválido.");
    }

    this->numVertices = numVertices;
    this->qtdArestas = 0;

    listaAdjacente = new Node *[numVertices];

    for (int i = 0; i < numVertices; i++)
    {
        listaAdjacente[i] = nullptr;
    }
}

Grafo::~Grafo()
{
    for (int i = 0; i < numVertices; i++)
    {
        Node *atual = listaAdjacente[i];

        while (atual != nullptr)
        {
            Node *temp = atual;
            atual = atual->proximo;
            delete temp;
        }
    }
    delete[] listaAdjacente;
}

bool Grafo::existeAresta(int vertice1, int vertice2) const
{
    if (vertice1 < 0 || vertice1 >= numVertices || vertice2 < 0 || vertice2 >= numVertices)
    {
        return false;
    }

    Node *atual = listaAdjacente[vertice1];

    while (atual != nullptr)
    {
        if (atual->vertice == vertice2)
        {
            return true;
        }
        atual = atual->proximo;
    }

    return false;
}

void Grafo::adicionarAresta(int vertice1, int vertice2)
{
    if (vertice1 < 0 || vertice1 >= numVertices || vertice2 < 0 || vertice2 >= numVertices || vertice1 == vertice2)
    {
        throw invalid_argument("Não é possível adicionar aresta para esses vértices.");
    }

    if (existeAresta(vertice1, vertice2))
    {
        return;
    }

    Node *no1 = new Node(vertice2);
    no1->proximo = listaAdjacente[vertice1];
    listaAdjacente[vertice1] = no1;

    Node *no2 = new Node(vertice1);
    no2->proximo = listaAdjacente[vertice2];
    listaAdjacente[vertice2] = no2;

    qtdArestas++;
}

int Grafo::getNumVertices() const
{
    return numVertices;
}

int Grafo::numArestas() const
{
    return qtdArestas;
}

int Grafo::grau(int vertice) const
{
    if (vertice < 0 || vertice >= numVertices)
    {
        throw invalid_argument("Vértice inválido.");
    }

    int contador = 0;
    Node *atual = listaAdjacente[vertice];
    while (atual != nullptr)
    {
        contador++;
        atual = atual->proximo;
    }

    return contador;
}

bool Grafo::ehConexo() const
{
    bool *visitado = new bool[numVertices]();
    DFS(0, visitado);

    bool conexo = true;
    for (int i = 0; i < numVertices; i++)
    {
        if (!visitado[i])
        {
            conexo = false;
            break;
        }
    }

    delete[] visitado;
    return conexo;
}

Node *Grafo::getVizinhos(int vertice) const
{
    if (vertice < 0 || vertice >= numVertices)
    {
        throw invalid_argument("Vértice inválido.");
    }

    return listaAdjacente[vertice];
}

void Grafo::DFS(int vertice, bool visitado[]) const
{
    if (vertice < 0 || vertice >= numVertices)
    {
        throw invalid_argument("Vértice inválido.");
    }

    visitado[vertice] = true;

    Node *atual = listaAdjacente[vertice];

    while (atual != nullptr)
    {
        int vizinho = atual->vertice;

        if (!visitado[vizinho])
        {
            DFS(vizinho, visitado);
        }

        atual = atual->proximo;
    }
}