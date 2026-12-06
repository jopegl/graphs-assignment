#include "problemas/ProblemaMaxFolhas.h"

using namespace std;

Arvore ProblemaMaxFolhas::construir(const Grafo &g, double alfa, Aleatorio &rng) const
{
    int n = g.getNumVertices();

    Arvore a = Arvore(n);

    vector<bool> usos(n, false);

    vector<double> notasParaRaiz(n);

    for (int i = 0; i < n; i++)
    {
        notasParaRaiz[i] = g.grau(i);
    }

    int raiz = (int)*ListaCandidatos::sortear(notasParaRaiz, alfa, SentidoNota::Maximizar, rng);

    int nosPreenchidos = 0;
    usos[raiz] = true;

    vector<int> folhas(n);

    while (nosPreenchidos < n)
    {
        nosPreenchidos += 1;
        Node *vizinho = g.getVizinhos(raiz);

        while (vizinho != nullptr)
        {
            folhas.push_back(vizinho->vertice);
            usos[vizinho->vertice];
            nosPreenchidos++;
            notasParaRaiz[vizinho->vertice]--;
            vizinho = vizinho->proximo;
        }

        for (int i = 0; i < folhas.size(); i++)
        {
            for (int j = i + 1; j < folhas.size(); j++)
            {
                if (g.existeAresta(i, j))
                {
                    notasParaRaiz[i]--;
                    notasParaRaiz[j]--;
                }
            }
        }

        raiz = (int)*ListaCandidatos::sortear(notasParaRaiz, alfa, SentidoNota::Maximizar, rng);
    }
}