// Responsável: P1, P2, P4
#include <iostream>
#include "grafo/Grafo.h"
#include "heuristicas/Guloso.h"
#include "heuristicas/GulosoRandomizado.h"
#include "heuristicas/GulosoReativo.h"
#include "heuristicas/Problema.h"
#include "solucao/Arvore.h"
#include "util/Aleatorio.h"

#include <algorithm>
#include <cassert>
#include <stdexcept>
#include <string>

class ProblemaInventado : public Problema
{
private:
    std::vector<int> valores;
    bool maximizar;
    mutable std::size_t chamada = 0;

public:
    ProblemaInventado(std::vector<int> valores, bool maximizar)
        : valores(std::move(valores)), maximizar(maximizar) {}

    int avaliar(const Arvore &t) const override
    {
        return t.getNumVertices();
    }

    bool melhor(int a, int b) const override
    {
        return maximizar ? (a > b) : (a < b);
    }

    Arvore construir(const Grafo &, double, Aleatorio &) const override
    {
        int v = valores[chamada % valores.size()];
        chamada++;
        return Arvore(v);
    }

    std::string nome() const override { return "Fake"; }
};

int main()
{
    Grafo g(3);
    Aleatorio rng(12345);

    //-------------------- TESTES PARA O GULOSO -------------------------------------------------

    // 1. Execucao deterministica com e sem rng
    {
        ProblemaInventado prob({4, 7}, true);
        auto resComRng = Guloso::executar(g, prob, rng);
        assert(resComRng.valor == 4);
        assert(resComRng.solucao.getNumVertices() == 4);

        ProblemaInventado probSemRng({4, 7}, true);
        auto resSemRng = Guloso::executar(g, probSemRng);
        assert(resSemRng.valor == 4);
        assert(resSemRng.solucao.getNumVertices() == 4);
    }

    //-------------------- TESTES PARA O RANDOMIZADO --------------------------------------------

    // 1. Maximizacao: sequencia {2, 5, 2} -> melhor = 5, media = 3.0
    {
        ProblemaInventado prob({2, 5, 2}, true);
        auto res = GulosoRandomizado::executar(g, prob, 0.3, 3, rng);
        assert(res.melhorValor == 5);
        assert(res.melhorSolucao.getNumVertices() == 5);
        assert(std::abs(res.mediaValor - 3.0) < 1e-9);
    }

    // 2. Minimizacao: sequencia {4, 1, 7} -> melhor = 1, media = 4.0
    {
        ProblemaInventado prob({4, 1, 7}, false);
        auto res = GulosoRandomizado::executar(g, prob, 0.5, 3, rng);
        assert(res.melhorValor == 1);
        assert(res.melhorSolucao.getNumVertices() == 1);
        assert(std::abs(res.mediaValor - 4.0) < 1e-9);
    }

    // 3. Validacao de parametros invalidos
    {
        ProblemaInventado prob({3}, true);

        bool rejeitouIter = false;
        try
        {
            GulosoRandomizado::executar(g, prob, 0.5, 0, rng);
        }
        catch (const std::invalid_argument &)
        {
            rejeitouIter = true;
        }
        assert(rejeitouIter);

        bool rejeitouAlfa = false;
        try
        {
            GulosoRandomizado::executar(g, prob, 1.2, 5, rng);
        }
        catch (const std::invalid_argument &)
        {
            rejeitouAlfa = true;
        }
        assert(rejeitouAlfa);
    }

    //-------------------- TESTES PARA O REATIVO --------------------------------------------
    const std::vector<double> alfas = {0.1, 0.2, 0.3};

    // 4. Maximizacao: sequencia {2, 5, 2} -> melhor = 5, media = 3.0
    {
        ProblemaInventado prob({2, 5, 2}, true);
        auto res = GulosoReativo::executar(g, prob, alfas, 3, 3, 1.0, rng);
        assert(res.melhorValor == 5);
        assert(res.melhorSolucao.getNumVertices() == 5);
        assert(std::abs(res.mediaValor - 3.0) < 1e-9);
    }

    // 5. Minimizacao: sequencia {4, 1, 7} -> melhor = 1, media = 4.0
    //    (a melhor solucao vem do problema.melhor; a atualizacao das probabilidades
    //     assume maximizacao, mas isso nao muda melhor nem media)
    {
        ProblemaInventado prob({4, 1, 7}, false);
        auto res = GulosoReativo::executar(g, prob, alfas, 3, 3, 1.0, rng);
        assert(res.melhorValor == 1);
        assert(std::abs(res.mediaValor - 4.0) < 1e-9);
    }

    // 6. O melhorAlfa tem que ser um dos alfas da lista
    {
        ProblemaInventado prob({2, 5, 2}, true);
        auto res = GulosoReativo::executar(g, prob, alfas, 3, 3, 1.0, rng);
        assert(std::find(alfas.begin(), alfas.end(), res.melhorAlfa) != alfas.end());
    }

    // 7. Execucao completa (300 iteracoes, blocos de 30): passa por 10 atualizacoes
    //    de probabilidade. Sequencia {3, 8, 5} -> melhor = 8, media = 16/3
    {
        ProblemaInventado prob({3, 8, 5}, true);
        auto res = GulosoReativo::executar(g, prob, alfas, 300, 30, 1.0, rng);
        assert(res.melhorValor == 8);
        assert(std::abs(res.mediaValor - 16.0 / 3.0) < 1e-9);
        assert(std::find(alfas.begin(), alfas.end(), res.melhorAlfa) != alfas.end());
    }

    // 8. Mesma semente -> mesmo resultado (reprodutibilidade)
    {
        ProblemaInventado prob1({3, 8, 5}, true);
        ProblemaInventado prob2({3, 8, 5}, true);
        Aleatorio rng1(42);
        Aleatorio rng2(42);
        auto res1 = GulosoReativo::executar(g, prob1, alfas, 300, 30, 1.0, rng1);
        auto res2 = GulosoReativo::executar(g, prob2, alfas, 300, 30, 1.0, rng2);
        assert(res1.melhorValor == res2.melhorValor);
        assert(res1.melhorAlfa == res2.melhorAlfa);
        assert(std::abs(res1.mediaValor - res2.mediaValor) < 1e-9);
    }

    // 9. Validacao de parametros invalidos
    {
        ProblemaInventado prob({3}, true);

        auto rejeita = [&](const std::vector<double> &a, int it, int bloco)
        {
            try
            {
                GulosoReativo::executar(g, prob, a, it, bloco, 1.0, rng);
            }
            catch (const std::invalid_argument &)
            {
                return true;
            }
            return false;
        };

        assert(rejeita({}, 300, 30));          // lista de alfas vazia
        assert(rejeita({0.1, 1.2}, 300, 30));  // alfa > 1
        assert(rejeita({-0.1, 0.2}, 300, 30)); // alfa < 0
        assert(rejeita(alfas, 0, 30));         // iteracoes <= 0
        assert(rejeita(alfas, 300, 0));        // bloco <= 0
    }

    // 10. delta > 1 também funciona (só muda as probabilidades, não o melhor nem a média)
    {
        ProblemaInventado prob({3, 8, 5}, true);
        auto res = GulosoReativo::executar(g, prob, alfas, 300, 30, 10.0, rng);
        assert(res.melhorValor == 8);
        assert(std::abs(res.mediaValor - 16.0 / 3.0) < 1e-9);
    }

    std::cout << "test_heuristicas: todos os testes passaram\n";

    return 0;
}