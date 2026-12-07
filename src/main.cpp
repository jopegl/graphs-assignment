// Responsável: P3 (integração: P4)
#include "util/Parametros.h"
#include "util/Aleatorio.h"
#include "util/Cronometro.h"
#include "io/LeitorInstancia.h"
#include "io/ImpressorSolucao.h"
#include "io/RegistroCSV.h"
#include "solucao/Verificador.h"
#include "heuristicas/Guloso.h"
#include "heuristicas/GulosoRandomizado.h"
#include "heuristicas/GulosoReativo.h"
#include "problemas/ProblemaMaxFolhas.h"

#include <chrono>
#include <cstdint>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main(int argc, char *argv[])
{
    try
    {
        const auto parametros = lerParametros(argc, argv);
        const uint32_t semente = parametros.semente
                                     ? *parametros.semente
                                     : static_cast<uint32_t>(chrono::duration_cast<chrono::milliseconds>(
                                                                 chrono::system_clock::now().time_since_epoch())
                                                                 .count());
        cout << "Semente: " << semente << endl;

        Aleatorio rng(semente);
        Grafo g = LeitorInstancia::ler(parametros.instancia);
        ProblemaMaxFolhas problema;

        Arvore melhorArvore;
        int melhorValor = 0;
        double mediaValor = 0.0;
        optional<double> melhorAlfa;

        Cronometro cronometro;
        switch (parametros.algoritmo)
        {
        case Algoritmo::Guloso:
        {
            auto r = Guloso::executar(g, problema, rng);
            melhorArvore = r.solucao;
            melhorValor = r.valor;
            mediaValor = r.valor;
            break;
        }
        case Algoritmo::Randomizado:
        {
            auto r = GulosoRandomizado::executar(g, problema, parametros.alfa,
                                                 parametros.iteracoes, rng);
            melhorArvore = r.melhorSolucao;
            melhorValor = r.melhorValor;
            mediaValor = r.mediaValor;
            break;
        }
        case Algoritmo::Reativo:
        {
            auto r = GulosoReativo::executar(g, problema, parametros.alfas,
                                             parametros.iteracoes, parametros.tamBloco,
                                             parametros.delta, rng);
            melhorArvore = r.melhorSolucao;
            melhorValor = r.melhorValor;
            mediaValor = r.mediaValor;
            melhorAlfa = r.melhorAlfa;
            break;
        }
        }
        const double tempo = cronometro.segundos();

        // Verificador independente: confere a árvore e recalcula o valor
        const auto verificacao = Verificador::verificar(g, melhorArvore, melhorValor);

        // Salva a solução no formato do csacademy
        vector<pair<int, int>> arestas;
        for (const Aresta &e : melhorArvore.getArestas())
            arestas.emplace_back(e.u, e.v);

        ostringstream nome;
        nome << parametros.instancia.stem().string() << '_'
             << nomeAlgoritmo(parametros.algoritmo);
        if (parametros.algoritmo == Algoritmo::Randomizado)
            nome << "_alfa" << parametros.alfa;
        nome << '_' << semente << ".txt";
        ImpressorSolucao::salvar(parametros.pastaSaida / "solucoes" / nome.str(),
                                 g.getNumVertices(), arestas);

        // Uma linha no CSV
        RegistroExecucao registro;
        registro.instancia = parametros.instancia.filename().string();
        registro.algoritmo = parametros.algoritmo;
        registro.iteracoes = (parametros.algoritmo == Algoritmo::Guloso) ? 1 : parametros.iteracoes;
        if (parametros.algoritmo == Algoritmo::Randomizado)
            registro.alfa = parametros.alfa;
        if (parametros.algoritmo == Algoritmo::Reativo)
            registro.tamBloco = parametros.tamBloco;
        registro.semente = semente;
        registro.tempoSegundos = tempo;
        registro.melhorValor = melhorValor;
        registro.mediaValor = mediaValor;
        registro.melhorAlfa = melhorAlfa;
        registro.viavel = verificacao.valida;
        RegistroCSV::registrar(parametros.pastaSaida / "execucoes.csv", registro);

        // Resumo na tela
        cout << "Algoritmo: " << nomeAlgoritmo(parametros.algoritmo) << '\n'
             << "Folhas: " << melhorValor << '\n'
             << "Media: " << mediaValor << '\n';
        if (melhorAlfa)
            cout << "Melhor alfa: " << *melhorAlfa << '\n';
        cout << "Tempo (s): " << tempo << '\n'
             << "Viavel: " << (verificacao.valida ? "sim" : "nao") << '\n';

        if (!verificacao.valida)
        {
            cerr << "Solucao invalida: " << verificacao.motivo << '\n';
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