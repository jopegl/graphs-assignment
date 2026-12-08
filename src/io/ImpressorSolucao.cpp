
#include "io/ImpressorSolucao.h"

#include <fstream>
#include <stdexcept>

void ImpressorSolucao::escrever(std::ostream &saida, int numVertices,
                                const std::vector<std::pair<int, int>> &arestas)
{
    if (numVertices == 1 && arestas.empty())
    {
        saida << "0\n";
    }
    for (const auto &[u, v] : arestas)
    {
        saida << u << ' ' << v << '\n';
    }
    if (!saida)
    {
        throw std::runtime_error("Falha ao escrever a solução");
    }
}

void ImpressorSolucao::salvar(const std::filesystem::path &caminho, int numVertices,
                              const std::vector<std::pair<int, int>> &arestas)
{
    if (caminho.has_parent_path())
    {
        std::filesystem::create_directories(caminho.parent_path());
    }
    std::ofstream arquivo(caminho);
    if (!arquivo)
    {
        throw std::runtime_error("Não foi possível abrir a solução " + caminho.string());
    }
    escrever(arquivo, numVertices, arestas);
    arquivo.close();
    if (!arquivo)
    {
        throw std::runtime_error("Falha ao salvar a solução " + caminho.string());
    }
}
