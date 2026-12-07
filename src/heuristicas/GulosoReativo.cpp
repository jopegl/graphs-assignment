#include "heuristicas/GulosoReativo.h"
#include <cmath>
#include <stdexcept>

using namespace std;

ResultadoReativo GulosoReativo::executar(const Grafo &g, const Problema &problema, const vector<double> &alfas, int numIter, int tamBloco, double delta, Aleatorio &rng)
{
    if (alfas.empty())
        throw invalid_argument("Lista de alfas nao pode ser vazia");
    if (numIter <= 0)
        throw invalid_argument("Numero de iteracoes deve ser maior que 0");
    if (tamBloco <= 0)
        throw invalid_argument("Tamanho do bloco deve ser maior que 0");
    if (!(delta >= 1.0))
        throw invalid_argument("Delta deve ser maior ou igual a 1");
    for (double a : alfas)
    {
        if (a < 0.0 || a > 1.0)
            throw invalid_argument("Alfa deve estar entre 0 e 1");
    }

    int tamAlfas = alfas.size();

    vector<double> probabilidades(tamAlfas, 1.0 / tamAlfas);
    vector<double> somaValores(tamAlfas);
    vector<int> vezesUsado(tamAlfas);

    double somaTotal = 0;
    bool temMelhor = false;

    ResultadoReativo resultado;

    for (int i = 0; i < numIter; i++)
    {
        int alfa_escolhido = sortearAlfa(probabilidades, rng);

        Arvore arvore = problema.construir(g, alfas[alfa_escolhido], rng);
        int valor = problema.avaliar(arvore);

        somaValores[alfa_escolhido] += valor;
        vezesUsado[alfa_escolhido]++;

        somaTotal += valor;

        if (!temMelhor || problema.melhor(valor, resultado.melhorValor))
        {
            resultado.melhorSolucao = arvore;
            resultado.melhorValor = valor;
            resultado.melhorAlfa = alfas[alfa_escolhido];
            temMelhor = true;
        }

        if ((i + 1) % tamBloco == 0)
            atualizarProbabilidades(probabilidades, somaValores, vezesUsado, resultado.melhorValor, delta);
    }

    resultado.mediaValor = somaTotal / numIter;

    return resultado;
}

int GulosoReativo::sortearAlfa(const vector<double> &probabilidades, Aleatorio &rng)
{
    return (int)rng.sortearIndicePonderado(probabilidades);
}

void GulosoReativo::atualizarProbabilidades(vector<double> &probabilidades, const vector<double> &somaValores, const vector<int> &vezesUsado, int valor, double delta)
{
    int k = probabilidades.size();
    vector<double> notas(k);

    double somaNotas = 0.0;

    for (int i = 0; i < k; i++)
    {
        if (vezesUsado[i] == 0)
        {
            notas[i] = 1.0;
        }
        else
        {
            double media = somaValores[i] / vezesUsado[i];
            notas[i] = pow(media / valor, delta);
        }

        somaNotas += notas[i];
    }

    for (int i = 0; i < k; i++)
    {
        probabilidades[i] = notas[i] / somaNotas;
    }
}