#include "experimentos/Consolidacao.h"
#include "experimentos/Execucao.h"
#include "experimentos/Experimentos.h"
#include "io/LeitorInstancia.h"
#include "problemas/ProblemaMaxFolhas.h"
#include "util/Parametros.h"

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

int main(int argc, char *argv[])
{
    try
    {
        // Modo experimentos: ./bin/arvore --experimentos [instancia1 instancia2 ...]
        if (argc >= 2 && string(argv[1]) == "--experimentos")
        {
            ConfigExperimentos config;
            for (int i = 2; i < argc; i++)
                config.instancias.emplace_back(argv[i]);
            return Experimentos::rodar(config);
        }

        // Modo consolidação: ./bin/arvore --consolidar
        // Lê resultados/execucoes.csv e gera as tabelas em resultados/tabelas/
        if (argc >= 2 && string(argv[1]) == "--consolidar")
        {
            ConfigConsolidacao config;
            return Consolidacao::gerar(config);
        }

        // Modo normal: uma execução de um algoritmo em uma instância
        const auto parametros = lerParametros(argc, argv);
        const uint32_t semente = parametros.semente
                                     ? *parametros.semente
                                     : static_cast<uint32_t>(chrono::duration_cast<chrono::milliseconds>(
                                                                 chrono::system_clock::now().time_since_epoch())
                                                                 .count());
        cout << "Semente: " << semente << endl;

        Grafo g = LeitorInstancia::ler(parametros.instancia);
        ProblemaMaxFolhas problema;

        ConfigExecucao config;
        config.algoritmo = parametros.algoritmo;
        config.alfa = parametros.alfa;
        config.alfas = parametros.alfas;
        config.iteracoes = parametros.iteracoes;
        config.tamBloco = parametros.tamBloco;
        config.delta = parametros.delta;
        config.semente = semente;

        const ResumoExecucao r =
            Execucao::executar(g, problema, parametros.instancia, config, parametros.pastaSaida);

        // Resumo na tela
        cout << "Algoritmo: " << nomeAlgoritmo(parametros.algoritmo) << '\n'
             << "Folhas: " << r.melhorValor << '\n'
             << "Media: " << r.mediaValor << '\n';
        if (r.melhorAlfa)
            cout << "Melhor alfa: " << *r.melhorAlfa << '\n';
        cout << "Tempo (s): " << r.tempoSegundos << '\n'
             << "Viavel: " << (r.viavel ? "sim" : "nao") << '\n';

        if (!r.viavel)
        {
            cerr << "Solucao invalida: " << r.motivo << '\n';
            return 3;
        }
        return 0;
    }
    catch (const invalid_argument &erro)
    {
        cerr << erro.what() << '\n';
        return 2;
    }
    catch (const exception &erro)
    {
        cerr << "Erro: " << erro.what() << '\n';
        return 1;
    }
}