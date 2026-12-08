#ifndef EXPERIMENTOS_CONSOLIDACAO_H
#define EXPERIMENTOS_CONSOLIDACAO_H

#include <filesystem>

struct ConfigConsolidacao
{
    std::filesystem::path csv = "resultados/execucoes.csv";
    std::filesystem::path referencia = "instancias/literatura/referencia.csv";
    std::filesystem::path pastaSaida = "resultados/tabelas";
    int sementesEsperadas = 10;
};

class Consolidacao
{
public:
    static int gerar(const ConfigConsolidacao &config);
};

#endif