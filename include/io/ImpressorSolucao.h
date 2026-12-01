#ifndef IO_IMPRESSORSOLUCAO_H
#define IO_IMPRESSORSOLUCAO_H
#include <vector>
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

// Responsável: P3
// TODO: declarar a classe ImpressorSolucao
/**
 * \brief Classe para retornar .txt contendo uma lista do resultado
 * \details A classe recebe uma lista de soluções to tipo [[no A, no B]...] ou [[no A]] para retornar um .txt, assim como um print no terminal, das arestas
 * que compõem a solução do problema 
 */
template <typename T>
class ImpressorSolucao{
    private:

        static string filename = "resultados.txt";
        vector <vector<T>> listaSolucao;
        ofstream writer;

    public:

        ImpressorSolucao(){
            this->writer = new ofstream(this->filename);
        };

        ImpressorSolucao(vector<vector<T>> listaSolucao){
            this->listaSolucao = listaSolucao;
            this->writer = new ofstream(this->filename);
        }

        ~ImpressorSolucao(){
            writer.close();
            delete writer;
        }

        void printSolucao();

        void setListaSolucao(vector<vector<T>> listaSolucao);
};
#endif // IO_IMPRESSORSOLUCAO_H
