// Responsável: P3
#include "io/ImpressorSolucao.h"
#include <io/ImpressorSolucao.h>



template <typename T>

void ImpressorSolucao<T>::setListaSolucao(vector<vector<T>> listaSolucao){
    this->listaSolucao = listaSolucao
}

template <typename T>
void ImpressorSolucao<T>::printSolucao(){
    if (this->listaSolucao.empty())
        return;

    for (const T& aresta : this->listaSolucao){
        writer << aresta << endl;
        cout << aresta << endl
    }
}

