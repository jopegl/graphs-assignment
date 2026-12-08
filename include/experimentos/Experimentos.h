#ifndef EXPERIMENTOS_EXPERIMENTOS_H
#define EXPERIMENTOS_EXPERIMENTOS_H

#include <cstdint>
#include <filesystem>
#include <vector>

struct ConfigExperimentos
{
    std::vector<std::filesystem::path> instancias; // vazio = conjunto padrão
    std::vector<double> alfas = {0.02, 0.05, 0.1}; // os 3 alfas do grupo
    std::vector<std::uint32_t> sementes = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int iteracoesRandomizado = 30; // mínimo da especificação
    int iteracoesReativo = 300;    // mínimo da especificação
    int tamBloco = 30;             // entre 30 e 50
    double delta = 1.0;            // expoente do reativo
    std::filesystem::path pastaSaida = "resultados";
};

class Experimentos
{
public:
    static int rodar(ConfigExperimentos config);

    static std::vector<std::filesystem::path> instanciasPadrao();
};

#endif // EXPERIMENTOS_EXPERIMENTOS_H