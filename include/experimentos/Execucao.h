#ifndef EXPERIMENTOS_EXECUCAO_H
#define EXPERIMENTOS_EXECUCAO_H

// Responsável: P4
// Uma execução completa de um algoritmo em uma instância: roda o algoritmo,
// mede o tempo, passa a solução no verificador, salva a árvore e grava uma
// linha no CSV. Usada pelo main (uma execução) e pelos experimentos (várias).

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "grafo/Grafo.h"
#include "heuristicas/Problema.h"
#include "util/Parametros.h"

struct ConfigExecucao
{
    Algoritmo algoritmo = Algoritmo::Guloso;
    double alfa = 0.0;         // randomizado
    std::vector<double> alfas; // reativo
    int iteracoes = 1;         // randomizado e reativo
    int tamBloco = 0;          // reativo
    double delta = 1.0;        // reativo
    std::uint32_t semente = 0;
};

struct ResumoExecucao
{
    int melhorValor = 0;
    double mediaValor = 0.0;
    std::optional<double> melhorAlfa; // só no reativo
    double tempoSegundos = 0.0;       // tempo só do algoritmo
    bool viavel = false;
    std::string motivo; // preenchido pelo verificador se for inviável
};

class Execucao
{
public:
    static ResumoExecucao executar(const Grafo &g,
                                   const Problema &problema,
                                   const std::filesystem::path &instancia,
                                   const ConfigExecucao &config,
                                   const std::filesystem::path &pastaSaida);
};

#endif // EXPERIMENTOS_EXECUCAO_H