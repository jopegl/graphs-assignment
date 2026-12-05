#ifndef IO_REGISTROCSV_H
#define IO_REGISTROCSV_H

#include "util/Parametros.h"

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>

struct RegistroExecucao {
    std::chrono::system_clock::time_point dataHora = std::chrono::system_clock::now();
    std::string instancia;
    Algoritmo algoritmo = Algoritmo::Guloso;
    std::optional<double> alfa;
    int iteracoes = 1;
    std::optional<int> tamBloco;
    std::uint32_t semente = 0;
    double tempoSegundos = 0.0;
    int melhorValor = 0;
    double mediaValor = 0.0;
    std::optional<double> melhorAlfa;
    bool viavel = false;
};

class RegistroCSV {
  public:
    static void registrar(const std::filesystem::path& caminho, const RegistroExecucao& execucao);
};

#endif // IO_REGISTROCSV_H

