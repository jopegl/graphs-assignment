// Responsável: P1, P2, P4
#include <iostream>
#include "grafo/Grafo.h"
#include "heuristicas/Guloso.h"
#include "heuristicas/GulosoRandomizado.h"
#include "heuristicas/Problema.h"
#include "solucao/Arvore.h"
#include "util/Aleatorio.h"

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

    return 0;
}