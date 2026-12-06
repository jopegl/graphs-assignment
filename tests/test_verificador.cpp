// Responsável: P2
#include <iostream>
#include "grafo/Grafo.h"
#include "solucao/Arvore.h"
#include "solucao/Verificador.h"

#include <cassert>
#include <stdexcept>

int main()
{
    // 1. Caminho P4 valido (0-1-2-3): 2 folhas
    {
        Grafo g(4);
        g.adicionarAresta(0, 1);
        g.adicionarAresta(1, 2);
        g.adicionarAresta(2, 3);
        g.adicionarAresta(0, 3); // aresta extra em G

        Arvore t(4);
        t.adicionarAresta(0, 1);
        t.adicionarAresta(1, 2);
        t.adicionarAresta(2, 3);

        auto res = Verificador::verificar(g, t, 2);
        assert(res.valida);
        assert(res.valorRecalculado == 2);

        // Valor reportado incorreto deve falhar na auditoria
        auto resMentiroso = Verificador::verificar(g, t, 3);
        assert(!resMentiroso.valida);
        assert(resMentiroso.valorRecalculado == 2);
    }

    // 2. Estrela valida (n = 5): 4 folhas
    {
        Grafo g(5);
        g.adicionarAresta(0, 1);
        g.adicionarAresta(0, 2);
        g.adicionarAresta(0, 3);
        g.adicionarAresta(0, 4);

        Arvore t(5);
        t.adicionarAresta(0, 1);
        t.adicionarAresta(0, 2);
        t.adicionarAresta(0, 3);
        t.adicionarAresta(0, 4);

        auto res = Verificador::verificar(g, t, 4);
        assert(res.valida);
        assert(res.valorRecalculado == 4);
    }

    // 3. Faltando aresta (|E| < n - 1)
    {
        Grafo g(4);
        g.adicionarAresta(0, 1);
        g.adicionarAresta(1, 2);
        g.adicionarAresta(2, 3);

        Arvore t(4);
        t.adicionarAresta(0, 1);
        t.adicionarAresta(1, 2);

        assert(!Verificador::verificar(g, t, 2).valida);
    }

    // 4. Sobrando aresta (|E| > n - 1)
    {
        Grafo g(4);
        g.adicionarAresta(0, 1);
        g.adicionarAresta(1, 2);
        g.adicionarAresta(2, 3);
        g.adicionarAresta(3, 0);

        Arvore t(4);
        t.adicionarAresta(0, 1);
        t.adicionarAresta(1, 2);
        t.adicionarAresta(2, 3);
        t.adicionarAresta(3, 0);

        assert(!Verificador::verificar(g, t, 0).valida);
    }

    // 5. Laco (self-loop)
    {
        Grafo g(3);
        g.adicionarAresta(0, 1);
        g.adicionarAresta(1, 2);

        Arvore t(3);
        t.adicionarAresta(0, 0);
        t.adicionarAresta(0, 1);

        assert(!Verificador::verificar(g, t, 1).valida);
    }

    // 6. Aresta duplicada (0-1 e 1-0)
    {
        Grafo g(3);
        g.adicionarAresta(0, 1);
        g.adicionarAresta(1, 2);

        Arvore t(3);
        t.adicionarAresta(0, 1);
        t.adicionarAresta(1, 0);

        assert(!Verificador::verificar(g, t, 0).valida);
    }

    // 7. Armadilha classica: n = 4, m = 3, mas com triangulo 0-1-2 e vertice 3 isolado
    {
        Grafo g(4);
        g.adicionarAresta(0, 1);
        g.adicionarAresta(1, 2);
        g.adicionarAresta(2, 0);
        g.adicionarAresta(2, 3);

        Arvore t(4);
        t.adicionarAresta(0, 1);
        t.adicionarAresta(1, 2);
        t.adicionarAresta(2, 0);

        assert(!Verificador::verificar(g, t, 0).valida);
    }

    // 8. Aresta inexistente em G
    {
        Grafo g(3);
        g.adicionarAresta(0, 1);
        g.adicionarAresta(1, 2);

        Arvore t(3);
        t.adicionarAresta(0, 1);
        t.adicionarAresta(0, 2); // nao existe em G

        assert(!Verificador::verificar(g, t, 2).valida);
    }

    // 9. Numero de vertices diferente entre G e T
    {
        Grafo g(4);
        g.adicionarAresta(0, 1);
        g.adicionarAresta(1, 2);
        g.adicionarAresta(2, 3);

        Arvore t(3);
        t.adicionarAresta(0, 1);
        t.adicionarAresta(1, 2);

        assert(!Verificador::verificar(g, t, 2).valida);
    }

    // 10. Casos de borda: n = 1 (0 folhas) e n = 2 (2 folhas)
    {
        Grafo g1(1);
        Arvore t1(1);
        auto res1 = Verificador::verificar(g1, t1, 0);
        assert(res1.valida);
        assert(res1.valorRecalculado == 0);

        Grafo g2(2);
        g2.adicionarAresta(0, 1);
        Arvore t2(2);
        t2.adicionarAresta(0, 1);
        auto res2 = Verificador::verificar(g2, t2, 2);
        assert(res2.valida);
        assert(res2.valorRecalculado == 2);
    }

    // 11. Excecao de indice invalido na classe Arvore
    {
        Arvore t(3);
        bool rejeitouIndice = false;
        try
        {
            t.adicionarAresta(0, 3);
        }
        catch (const std::out_of_range &)
        {
            rejeitouIndice = true;
        }
        assert(rejeitouIndice);
    }

    return 0;
}