
#include "grafo/Grafo.h"
#include "io/LeitorInstancia.h"

#include <cassert>
#include <stdexcept>

int main()
{
    // 1. Construcao com numero de vertices invalido
    {
        bool rejeitouZero = false;
        try
        {
            Grafo g(0);
        }
        catch (const std::invalid_argument &)
        {
            rejeitouZero = true;
        }
        assert(rejeitouZero);

        bool rejeitouNegativo = false;
        try
        {
            Grafo g(-3);
        }
        catch (const std::invalid_argument &)
        {
            rejeitouNegativo = true;
        }
        assert(rejeitouNegativo);
    }

    // 2. Adicao de arestas, duplicadas, vizinhos e simetria
    {
        Grafo g(5);
        assert(g.getNumVertices() == 5);

        g.adicionarAresta(0, 1);
        g.adicionarAresta(0, 2);
        g.adicionarAresta(1, 2);
        g.adicionarAresta(1, 2); // duplicada deve ser ignorada

        assert(g.existeAresta(0, 1));
        assert(g.existeAresta(1, 0));
        assert(g.existeAresta(0, 2));
        assert(g.existeAresta(1, 2));
        assert(!g.existeAresta(0, 3));

        int contVizinhos0 = 0;
        for (Node *atual = g.getVizinhos(0); atual != nullptr; atual = atual->proximo)
        {
            contVizinhos0++;
        }
        assert(contVizinhos0 == 2);
    }

    // 3. Validacao de arestas e vertices invalidos
    {
        Grafo g(4);

        bool rejeitouLaco = false;
        try
        {
            g.adicionarAresta(1, 1);
        }
        catch (const std::invalid_argument &)
        {
            rejeitouLaco = true;
        }
        assert(rejeitouLaco);

        bool rejeitouFora = false;
        try
        {
            g.adicionarAresta(0, 4);
        }
        catch (const std::invalid_argument &)
        {
            rejeitouFora = true;
        }
        assert(rejeitouFora);

        bool rejeitouVizinho = false;
        try
        {
            g.getVizinhos(-1);
        }
        catch (const std::invalid_argument &)
        {
            rejeitouVizinho = true;
        }
        assert(rejeitouVizinho);
    }

    // 4. DFS em grafo desconexo
    {
        Grafo g(5);
        g.adicionarAresta(0, 1);
        g.adicionarAresta(1, 2);

        bool visitado[5] = {false, false, false, false, false};
        g.DFS(0, visitado);
        assert(visitado[0] && visitado[1] && visitado[2]);
        assert(!visitado[3] && !visitado[4]);
    }

    // 5. LeitorInstancia em p01.txt
    {
        Grafo p01 = LeitorInstancia::ler("instancias/pequenas/p01.txt");
        assert(p01.getNumVertices() == 5);
        assert(p01.existeAresta(0, 1));
        assert(p01.existeAresta(0, 2));
        assert(p01.existeAresta(1, 2));
        assert(p01.existeAresta(1, 3));
        assert(p01.existeAresta(2, 4));
        assert(p01.existeAresta(3, 4));
        assert(!p01.existeAresta(0, 4));

        bool visitado[5] = {false, false, false, false, false};
        p01.DFS(0, visitado);
        for (int i = 0; i < 5; i++)
        {
            assert(visitado[i]);
        }
    }

    // 6. LeitorInstancia com arquivo inexistente
    {
        bool rejeitouArquivo = false;
        try
        {
            LeitorInstancia::ler("instancias/pequenas/nao_existe.txt");
        }
        catch (const std::runtime_error &)
        {
            rejeitouArquivo = true;
        }
        assert(rejeitouArquivo);
    }

    return 0;
}
