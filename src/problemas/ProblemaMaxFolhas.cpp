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

    usos[raiz] = true;

    vector<double> folhas(notasParaRaiz);

    while (a.getNumArestas() < n - 1)
    {
        Node *vizinho = g.getVizinhos(raiz);

        while (vizinho != nullptr)
        {
            if (!usos[vizinho->vertice] && folhas[vizinho->vertice] > 0)
            {
                a.adicionarAresta(raiz, vizinho->vertice);
                usos[vizinho->vertice] = true;
                folhas[vizinho->vertice]--;
            }
            vizinho = vizinho->proximo;
        }

        folhas[raiz] = 0;

        for (int i = 0; i < folhas.size(); i++)
        {
            for (int j = i + 1; j < folhas.size(); j++)
            {
                if (g.existeAresta(i, j) && folhas[i] != 0 && folhas[j] != 0)
                {
                    if (folhas[i] > 0)
                        folhas[i]--;
                    if (folhas[j] > 0)
                        folhas[j]--;
                }
            }
        }

        raiz = (int)*ListaCandidatos::sortear(folhas, alfa, SentidoNota::Maximizar, rng);
    }

    return a;
}