#include "problemas/ProblemaMaxFolhas.h"
#include "heuristicas/ListaCandidatos.h"

#include <stdexcept>
#include <vector>

using namespace std;

string ProblemaMaxFolhas::nome() const
{
    return "MaxFolhas";
}

bool ProblemaMaxFolhas::melhor(int a, int b) const
{
    return a > b;
}

int ProblemaMaxFolhas::avaliar(const Arvore &t) const
{
    int folhas = 0;
    for (int v = 0; v < t.getNumVertices(); v++)
    {
        if (t.getGrauVertice(v) == 1)
            folhas++;
    }
    return folhas;
}

void ProblemaMaxFolhas::marcar(int u, const Grafo &g, vector<bool> &usos,
                               vector<int> &fora, int &cobertos)
{
    usos[u] = true;
    cobertos++;
    for (Node *p = g.getVizinhos(u); p != nullptr; p = p->proximo)
        fora[p->vertice]--;
}

void ProblemaMaxFolhas::expandir(int v, const Grafo &g, Arvore &a, vector<bool> &usos,
                                 vector<int> &fora, int &cobertos)
{
    for (Node *p = g.getVizinhos(v); p != nullptr; p = p->proximo)
    {
        int u = p->vertice;
        if (!usos[u])
        {
            a.adicionarAresta(v, u);
            marcar(u, g, usos, fora, cobertos);
        }
    }
}

Arvore ProblemaMaxFolhas::construir(const Grafo &g, double alfa, Aleatorio &rng) const
{
    int n = g.getNumVertices();
    Arvore a(n);
    if (n <= 1)
        return a;

    vector<bool> usos(n, false); // quem já está na árvore
    vector<int> fora(n);         // fora[v] = vizinhos de v ainda fora da árvore
    for (int v = 0; v < n; v++)
        fora[v] = g.grau(v);
    int cobertos = 0; // quantos vértices já estão na árvore

    // raiz escolhida ponderada pelo grau
    vector<double> notasParaRaiz(n);
    for (int v = 0; v < n; v++)
        notasParaRaiz[v] = g.grau(v);
    int raiz = (int)*ListaCandidatos::sortear(notasParaRaiz, alfa, SentidoNota::Maximizar, rng);

    marcar(raiz, g, usos, fora, cobertos);
    expandir(raiz, g, a, usos, fora, cobertos);

    // escolhe podnerado por vizinhos nao visitados os vertices
    while (cobertos < n)
    {
        vector<int> candidatos;
        vector<double> notas;
        for (int v = 0; v < n; v++)
        {
            if (usos[v] && fora[v] > 0)
            {
                candidatos.push_back(v);
                notas.push_back(fora[v]);
            }
        }
        if (candidatos.empty())
            throw runtime_error("Grafo desconexo: nao existe arvore geradora");

        size_t pos = *ListaCandidatos::sortear(notas, alfa, SentidoNota::Maximizar, rng);
        expandir(candidatos[pos], g, a, usos, fora, cobertos);
    }

    return a;
}