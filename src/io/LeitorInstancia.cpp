
#include "io/LeitorInstancia.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

namespace
{

    bool lerProximaLinha(ifstream &arquivo, string &linha)
    {
        while (getline(arquivo, linha))
        {
            // Remove UTF-8 BOM (\xEF\xBB\xBF) caso o arquivo tenha sido salvo com ele
            if (linha.size() >= 3 &&
                static_cast<unsigned char>(linha[0]) == 0xEF &&
                static_cast<unsigned char>(linha[1]) == 0xBB &&
                static_cast<unsigned char>(linha[2]) == 0xBF)
            {
                linha.erase(0, 3);
            }

            size_t inicio = linha.find_first_not_of(" \t\r\n");
            if (inicio == string::npos || linha[inicio] == '#')
            {
                continue;
            }
            return true;
        }
        return false;
    }

} // namespace

Grafo LeitorInstancia::ler(const filesystem::path &caminho)
{
    ifstream arquivo(caminho);
    if (!arquivo.is_open())
    {
        throw runtime_error("Não foi possível abrir o arquivo da instância: " + caminho.string());
    }

    string linha;
    string rotulo;
    int numVertices = 0;
    int numArestas = 0;

    // 1. Lê "V: <numVertices>"
    if (!lerProximaLinha(arquivo, linha))
    {
        throw invalid_argument("Arquivo de instância vazio.");
    }
    istringstream cabecalhoV(linha);
    if (!(cabecalhoV >> rotulo >> numVertices) || rotulo != "V:" || numVertices <= 0)
    {
        throw invalid_argument("Cabeçalho de vértices inválido: [" + linha + "]");
    }

    // 2. Lê "E: <numArestas>"
    if (!lerProximaLinha(arquivo, linha))
    {
        throw invalid_argument("Cabeçalho de arestas ausente.");
    }
    istringstream cabecalhoE(linha);
    if (!(cabecalhoE >> rotulo >> numArestas) || rotulo != "E:" || numArestas < 0)
    {
        throw invalid_argument("Cabeçalho de arestas inválido: [" + linha + "]");
    }

    // 3. Descarta a linha de rótulos das colunas ("Edge_Id Vi Vj")
    if (!lerProximaLinha(arquivo, linha))
    {
        throw invalid_argument("Linha de colunas ausente no arquivo de instância.");
    }

    Grafo grafo(numVertices);

    // 4. Lê as arestas no formato: Edge_Id Vi Vj (1-based -> 0-based)
    int arestasLidas = 0;
    while (lerProximaLinha(arquivo, linha))
    {
        string edgeId;
        int vi = 0;
        int vj = 0;
        istringstream iss(linha);

        if (!(iss >> edgeId >> vi >> vj))
        {
            throw invalid_argument("Linha de aresta inválida: [" + linha + "]");
        }

        if (vi < 1 || vi > numVertices || vj < 1 || vj > numVertices)
        {
            throw out_of_range("Vértice fora do intervalo [1.." + to_string(numVertices) +
                               "] na aresta " + edgeId);
        }

        grafo.adicionarAresta(vi - 1, vj - 1);
        arestasLidas++;
    }

    if (arestasLidas != numArestas)
    {
        throw invalid_argument("Quantidade de arestas lidas (" + to_string(arestasLidas) +
                               ") difere do cabeçalho (" + to_string(numArestas) + ").");
    }

    return grafo;
}