// Responsável: P1
#include "io/LeitorInstancia.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
using namespace std;

static bool lerProximaLinha(ifstream& arquivo, string& linha){
    while(getline(arquivo, linha)){
        size_t inicio = linha.find_first_not_of(" \t\r\n");
        if(inicio == string::npos || linha[inicio] == '#'){
            continue;
        }
        return true;
    }
    return false;
}

Grafo LeitorInstancia::ler(const filesystem::path& caminho){
    ifstream arquivo(caminho);
    if(!arquivo.is_open()){
        throw runtime_error("Não foi possível abrir o arquivo da instância: " + caminho.string());
    }

    string linha;
    if(!lerProximaLinha(arquivo, linha)){
        throw invalid_argument("Arquivo de instância vazio.");
    }

    int numVertices = 0;
    int numArestas = 0;
    istringstream cabecalho(linha);
    if(!(cabecalho >> numVertices >> numArestas) || numVertices <= 0 || numArestas < 0){
        throw invalid_argument("Cabeçalho inválido no arquivo de instância.");
    }

    Grafo grafo(numVertices);

    for(int i = 0; i < numArestas; i++){
        if(!lerProximaLinha(arquivo, linha)){
            throw invalid_argument("Número de arestas menor que o informado no cabeçalho.");
        }

        int u = 0;
        int v = 0;
        istringstream dadosAresta(linha);
        if(!(dadosAresta >> u >> v)){
            throw invalid_argument("Formato inválido de aresta no arquivo de instância.");
        }

        grafo.adicionarAresta(u, v);
    }

    return grafo;
}
