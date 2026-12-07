#ifndef UTIL_PARAMETROS_H
#define UTIL_PARAMETROS_H

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string_view>
#include <vector>

enum class Algoritmo
{
    Guloso,
    Randomizado,
    Reativo
};

struct Parametros
{
    std::filesystem::path instancia;
    Algoritmo algoritmo = Algoritmo::Guloso;
    double alfa = 0.0;
    std::vector<double> alfas;
    int iteracoes = 1;
    int tamBloco = 0;
    double delta = 1.0; // delta opcional para reativo
    std::optional<std::uint32_t> semente;
    std::filesystem::path pastaSaida = "resultados";
};

std::string_view nomeAlgoritmo(Algoritmo algoritmo);
Parametros lerParametros(int argc, const char *const argv[]);

#endif // UTIL_PARAMETROS_H