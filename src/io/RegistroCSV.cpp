
#include "io/RegistroCSV.h"

#include <ctime>
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace
{
    constexpr std::string_view cabecalho =
        "data_hora,instancia,algoritmo,alfa,iteracoes,tam_bloco,semente,tempo_s,"
        "melhor_valor,media_valor,melhor_alfa,viavel\n";

    void escreverCampo(std::ostream &saida, std::string_view valor)
    {
        if (valor.find_first_of(",\"\r\n") == std::string_view::npos)
        {
            saida << valor;
            return;
        }
        saida << '"';
        for (const char caractere : valor)
        {
            if (caractere == '"')
            {
                saida << '"';
            }
            saida << caractere;
        }
        saida << '"';
    }

    template <typename Valor>
    void escreverCampo(std::ostream &saida, const std::optional<Valor> &valor)
    {
        if (valor)
        {
            saida << *valor;
        }
    }
} // namespace

void RegistroCSV::registrar(const std::filesystem::path &caminho,
                            const RegistroExecucao &execucao)
{
    const std::time_t instante = std::chrono::system_clock::to_time_t(execucao.dataHora);
    std::tm dataHora{};
    if (gmtime_r(&instante, &dataHora) == nullptr)
    {
        throw std::runtime_error("Não foi possível converter a data da execução");
    }
    std::ostringstream linha;
    linha.imbue(std::locale::classic());
    linha << std::setprecision(std::numeric_limits<double>::max_digits10)
          << std::put_time(&dataHora, "%Y-%m-%dT%H:%M:%SZ") << ',';
    escreverCampo(linha, execucao.instancia);
    linha << ',' << nomeAlgoritmo(execucao.algoritmo) << ',';
    if (execucao.algoritmo == Algoritmo::Randomizado)
    {
        escreverCampo(linha, execucao.alfa);
    }
    linha << ',' << execucao.iteracoes << ',';
    if (execucao.algoritmo == Algoritmo::Reativo)
    {
        escreverCampo(linha, execucao.tamBloco);
    }
    linha << ',' << execucao.semente << ',' << execucao.tempoSegundos << ','
          << execucao.melhorValor << ',' << execucao.mediaValor << ',';
    if (execucao.algoritmo == Algoritmo::Reativo)
    {
        escreverCampo(linha, execucao.melhorAlfa);
    }
    linha << ',' << (execucao.viavel ? 1 : 0) << '\n';

    if (caminho.has_parent_path())
    {
        std::filesystem::create_directories(caminho.parent_path());
    }
    std::ofstream arquivo(caminho, std::ios::app);
    if (!arquivo)
    {
        throw std::runtime_error("Não foi possível abrir o CSV " + caminho.string());
    }
    if (std::filesystem::file_size(caminho) == 0)
    {
        arquivo << cabecalho;
    }
    arquivo << linha.str();
    arquivo.close();
    if (!arquivo)
    {
        throw std::runtime_error("Falha ao registrar a execução em " + caminho.string());
    }
}
