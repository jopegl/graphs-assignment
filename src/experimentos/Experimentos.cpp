#include "experimentos/Experimentos.h"

#include "experimentos/Execucao.h"
#include "grafo/Grafo.h"
#include "io/LeitorInstancia.h"
#include "problemas/ProblemaMaxFolhas.h"

#include <algorithm>
#include <chrono>
#include <ctime>
#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

namespace
{
    const filesystem::path CASOS = "instancias/literatura/casos";

    vector<filesystem::path> listar(const filesystem::path &pasta, const string &sufixo)
    {
        vector<filesystem::path> arquivos;
        if (!filesystem::is_directory(pasta))
            return arquivos;
        for (const auto &entrada : filesystem::directory_iterator(pasta))
        {
            const string nome = entrada.path().filename().string();
            if (entrada.is_regular_file() && nome.size() >= sufixo.size() &&
                nome.compare(nome.size() - sufixo.size(), sufixo.size(), sufixo) == 0)
                arquivos.push_back(entrada.path());
        }
        sort(arquivos.begin(), arquivos.end());
        return arquivos;
    }

    void guardarCsvAnterior(const filesystem::path &pastaSaida)
    {
        const filesystem::path csv = pastaSaida / "execucoes.csv";
        if (!filesystem::exists(csv))
            return;
        const time_t agora = chrono::system_clock::to_time_t(chrono::system_clock::now());
        ostringstream nome;
        nome << "execucoes_" << put_time(localtime(&agora), "%Y%m%d_%H%M%S") << ".csv";
        filesystem::rename(csv, pastaSaida / nome.str());
        cout << "CSV anterior guardado em " << (pastaSaida / nome.str()).string() << '\n';
    }
}

vector<filesystem::path> Experimentos::instanciasPadrao()
{
    vector<filesystem::path> todas;
    for (const auto &grupo : {listar(CASOS / "Existing_Instances", ".txt"),
                              listar(CASOS / "Arasbaran_Real_Case", ".txt"),
                              listar(CASOS / "New_Large_Scale_Instances", "_d05.txt"),
                              listar(CASOS / "New_Large_Scale_Instances", "_d10.txt"),
                              listar(CASOS / "New_Large_Scale_Instances", "_d20.txt")})
        todas.insert(todas.end(), grupo.begin(), grupo.end());
    return todas;
}

int Experimentos::rodar(ConfigExperimentos config)
{
    if (config.instancias.empty())
        config.instancias = instanciasPadrao();
    if (config.instancias.empty())
    {
        cerr << "Nenhuma instância encontrada em " << CASOS.string() << '\n';
        return 1;
    }

    filesystem::create_directories(config.pastaSaida);
    guardarCsvAnterior(config.pastaSaida);

    // Monta, uma vez, a lista de execuções feitas para cada semente
    vector<ConfigExecucao> execucoes;
    {
        ConfigExecucao guloso;
        guloso.algoritmo = Algoritmo::Guloso;
        execucoes.push_back(guloso);

        for (double alfa : config.alfas)
        {
            ConfigExecucao rand;
            rand.algoritmo = Algoritmo::Randomizado;
            rand.alfa = alfa;
            rand.iteracoes = config.iteracoesRandomizado;
            execucoes.push_back(rand);
        }

        ConfigExecucao reativo;
        reativo.algoritmo = Algoritmo::Reativo;
        reativo.alfas = config.alfas;
        reativo.iteracoes = config.iteracoesReativo;
        reativo.tamBloco = config.tamBloco;
        reativo.delta = config.delta;
        execucoes.push_back(reativo);
    }

    ProblemaMaxFolhas problema;
    const size_t total = config.instancias.size();
    int falhas = 0;
    const auto inicio = chrono::steady_clock::now();

    for (size_t n = 0; n < total; n++)
    {
        const filesystem::path &instancia = config.instancias[n];
        cout << '[' << (n + 1) << '/' << total << "] " << instancia.string() << endl;

        try
        {
            // A instância é lida uma vez e usada em todas as execuções dela
            Grafo g = LeitorInstancia::ler(instancia);

            for (uint32_t semente : config.sementes)
            {
                for (ConfigExecucao exec : execucoes)
                {
                    exec.semente = semente;
                    try
                    {
                        const ResumoExecucao r =
                            Execucao::executar(g, problema, instancia, exec, config.pastaSaida);
                        if (!r.viavel)
                        {
                            falhas++;
                            cerr << "  !! solucao invalida: " << nomeAlgoritmo(exec.algoritmo)
                                 << ", semente " << semente << ": " << r.motivo << '\n';
                        }
                    }
                    catch (const exception &erro)
                    {
                        falhas++;
                        cerr << "  !! falhou: " << nomeAlgoritmo(exec.algoritmo)
                             << ", semente " << semente << ": " << erro.what() << '\n';
                    }
                }
            }
        }
        catch (const exception &erro)
        {
            falhas++;
            cerr << "  !! nao foi possivel ler a instancia: " << erro.what() << '\n';
        }
    }

    const auto segundos =
        chrono::duration_cast<chrono::seconds>(chrono::steady_clock::now() - inicio).count();
    cout << "\nFim em " << segundos << " s. Execucoes com falha: " << falhas << '\n'
         << "Resultados em " << (config.pastaSaida / "execucoes.csv").string() << '\n';
    return falhas == 0 ? 0 : 1;
}