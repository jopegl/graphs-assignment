#ifndef IO_IMPRESSORSOLUCAO_H
#define IO_IMPRESSORSOLUCAO_H
#include <filesystem>
#include <iosfwd>
#include <utility>
#include <vector>

// Responsável: P3
class ImpressorSolucao {
  public:
    static void escrever(std::ostream& saida, int numVertices,
                         const std::vector<std::pair<int, int>>& arestas);
    static void salvar(const std::filesystem::path& caminho, int numVertices,
                       const std::vector<std::pair<int, int>>& arestas);
};
#endif // IO_IMPRESSORSOLUCAO_H