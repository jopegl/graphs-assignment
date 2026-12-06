// Responsável: P1
#include "heuristicas/Guloso.h"
#include "util/Cronometro.h"
using namespace std;

ResultadoGuloso Guloso::executar(const Grafo& grafo, const Problema& problema, Aleatorio& numeroAleatorio){
    Cronometro cronometro;
    Arvore solucao = problema.construir(grafo, 0.0, numeroAleatorio);
    int valor = problema.avaliar(solucao);
    double tempoSegundos = cronometro.segundos();

    return {solucao, valor, tempoSegundos};
}

ResultadoGuloso Guloso::executar(const Grafo& grafo, const Problema& problema){
    Aleatorio numeroAleatorio(0);
    return executar(grafo, problema, numeroAleatorio);
}