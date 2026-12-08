#include "experimentos/Execucao.h"

#include "heuristicas/Guloso.h"
#include "heuristicas/GulosoRandomizado.h"
#include "heuristicas/GulosoReativo.h"
#include "io/ImpressorSolucao.h"
#include "io/RegistroCSV.h"
#include "solucao/Arvore.h"
#include "solucao/Verificador.h"
#include "util/Aleatorio.h"
#include "util/Cronometro.h"

#include <sstream>
#include <utility>

using namespace std;

ResumoExecucao Execucao::executar(const Grafo &g,
                                  const Problema &problema,
                                  const filesystem::path &instancia,
                                  const ConfigExecucao &config,
                                  const filesystem::path &pastaSaida)
{

    Aleatorio rng(config.semente);

    Arvore melhorArvore;
    ResumoExecucao resumo;

    Cronometro cronometro;
    switch (config.algoritmo)
    {
    case Algoritmo::Guloso:
    {
        auto r = Guloso::executar(g, problema, rng);
        melhorArvore = r.solucao;
        resumo.melhorValor = r.valor;
        resumo.mediaValor = r.valor;
        break;
    }
    case Algoritmo::Randomizado:
    {
        auto r = GulosoRandomizado::executar(g, problema, config.alfa, config.iteracoes, rng);
        melhorArvore = r.melhorSolucao;
        resumo.melhorValor = r.melhorValor;
        resumo.mediaValor = r.mediaValor;
        break;
    }
    case Algoritmo::Reativo:
    {
        auto r = GulosoReativo::executar(g, problema, config.alfas, config.iteracoes,
                                         config.tamBloco, config.delta, rng);
        melhorArvore = r.melhorSolucao;
        resumo.melhorValor = r.melhorValor;
        resumo.mediaValor = r.mediaValor;
        resumo.melhorAlfa = r.melhorAlfa;
        break;
    }
    }
    resumo.tempoSegundos = cronometro.segundos();

    const auto verificacao = Verificador::verificar(g, melhorArvore, resumo.melhorValor);
    resumo.viavel = verificacao.valida;
    resumo.motivo = verificacao.motivo;

    vector<pair<int, int>> arestas;
    for (const Aresta &e : melhorArvore.getArestas())
        arestas.emplace_back(e.u, e.v);

    ostringstream nome;
    nome << instancia.stem().string() << '_' << nomeAlgoritmo(config.algoritmo);
    if (config.algoritmo == Algoritmo::Randomizado)
        nome << "_alfa" << config.alfa;
    nome << '_' << config.semente << ".txt";
    ImpressorSolucao::salvar(pastaSaida / "solucoes" / nome.str(), g.getNumVertices(), arestas);

    RegistroExecucao registro;
    registro.instancia = instancia.filename().string();
    registro.algoritmo = config.algoritmo;
    registro.iteracoes = (config.algoritmo == Algoritmo::Guloso) ? 1 : config.iteracoes;
    if (config.algoritmo == Algoritmo::Randomizado)
        registro.alfa = config.alfa;
    if (config.algoritmo == Algoritmo::Reativo)
        registro.tamBloco = config.tamBloco;
    registro.semente = config.semente;
    registro.tempoSegundos = resumo.tempoSegundos;
    registro.melhorValor = resumo.melhorValor;
    registro.mediaValor = resumo.mediaValor;
    registro.melhorAlfa = resumo.melhorAlfa;
    registro.viavel = resumo.viavel;
    RegistroCSV::registrar(pastaSaida / "execucoes.csv", registro);

    return resumo;
}