#include "util/Parametros.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <system_error>

namespace {
constexpr std::array<std::string_view, 8> opcoes = {
    "-i", "-a", "-alfa", "-alfas", "-it", "-b", "-s", "-o"
};

template <typename Numero>
Numero lerNumero(std::string_view valor, std::string_view opcao) {
    Numero numero{};
    const char* fim = valor.data() + valor.size();
    const auto [posicao, erro] = std::from_chars(valor.data(), fim, numero);
    if (erro != std::errc{} || posicao != fim) {
        throw std::invalid_argument("Valor inválido para " + std::string(opcao));
    }
    return numero;
}

double lerAlfa(std::string_view valor, std::string_view opcao) {
    const double alfa = lerNumero<double>(valor, opcao);
    if (!std::isfinite(alfa) || alfa < 0.0 || alfa > 1.0) {
        throw std::invalid_argument("Cada alfa deve estar entre 0 e 1 em " +
                                    std::string(opcao));
    }
    return alfa;
}

Algoritmo lerAlgoritmo(std::string_view nome) {
    for (const Algoritmo algoritmo : {Algoritmo::Guloso, Algoritmo::Randomizado,
                                      Algoritmo::Reativo}) {
        if (nome == nomeAlgoritmo(algoritmo)) {
            return algoritmo;
        }
    }
    throw std::invalid_argument("Use guloso, randomizado ou reativo em -a");
}
} // namespace

std::string_view nomeAlgoritmo(Algoritmo algoritmo) {
    switch (algoritmo) {
        case Algoritmo::Guloso: return "guloso";
        case Algoritmo::Randomizado: return "randomizado";
        case Algoritmo::Reativo: return "reativo";
    }
    throw std::logic_error("Algoritmo desconhecido");
}

Parametros lerParametros(int argc, const char* const argv[]) {
    Parametros parametros;
    std::array<bool, opcoes.size()> lidas{};

    for (int i = 1; i < argc; ++i) {
        const std::string_view opcao = argv[i];
        const auto posicao = std::find(opcoes.begin(), opcoes.end(), opcao);
        if (posicao == opcoes.end()) {
            throw std::invalid_argument("Opção desconhecida " + std::string(opcao));
        }
        const auto indice = static_cast<std::size_t>(posicao - opcoes.begin());
        if (lidas[indice]) {
            throw std::invalid_argument("Opção repetida " + std::string(opcao));
        }
        lidas[indice] = true;

        if (i + 1 >= argc ||
            std::find(opcoes.begin(), opcoes.end(), argv[i + 1]) != opcoes.end()) {
            throw std::invalid_argument("Falta um valor para " + std::string(opcao));
        }
        const std::string_view valor = argv[++i];
        if (valor.empty()) {
            throw std::invalid_argument("Falta um valor para " + std::string(opcao));
        }

        if (opcao == "-i") {
            parametros.instancia = valor;
        } else if (opcao == "-a") {
            parametros.algoritmo = lerAlgoritmo(valor);
        } else if (opcao == "-alfa") {
            parametros.alfa = lerAlfa(valor, opcao);
        } else if (opcao == "-alfas") {
            auto restante = valor;
            while (true) {
                const auto virgula = restante.find(',');
                parametros.alfas.push_back(lerAlfa(restante.substr(0, virgula), opcao));
                if (virgula == std::string_view::npos) {
                    break;
                }
                restante.remove_prefix(virgula + 1);
            }
        } else if (opcao == "-it") {
            parametros.iteracoes = lerNumero<int>(valor, opcao);
        } else if (opcao == "-b") {
            parametros.tamBloco = lerNumero<int>(valor, opcao);
        } else if (opcao == "-s") {
            parametros.semente = lerNumero<std::uint32_t>(valor, opcao);
        } else if (opcao == "-o") {
            parametros.pastaSaida = valor;
        }
    }

    const auto foiLida = [&lidas](std::string_view opcao) {
        const auto posicao = std::find(opcoes.begin(), opcoes.end(), opcao);
        return lidas[static_cast<std::size_t>(posicao - opcoes.begin())];
    };

    if (!foiLida("-i") || !foiLida("-a")) {
        throw std::invalid_argument("Informe a instância com -i e o algoritmo com -a");
    }
    switch (parametros.algoritmo) {
        case Algoritmo::Guloso:
            if (foiLida("-alfa") || foiLida("-alfas") || foiLida("-it") || foiLida("-b")) {
                throw std::invalid_argument("O guloso usa alfa 0 e uma iteração");
            }
            break;
        case Algoritmo::Randomizado:
            if (!foiLida("-alfa") || parametros.iteracoes < 30 ||
                foiLida("-alfas") || foiLida("-b")) {
                throw std::invalid_argument("Use -alfa e -it com pelo menos 30 iterações "
                                            "no randomizado");
            }
            break;
        case Algoritmo::Reativo:
            if (foiLida("-alfa") || parametros.alfas.empty() ||
                parametros.iteracoes < 300 || parametros.tamBloco < 30 ||
                parametros.tamBloco > 50) {
                throw std::invalid_argument("Use -alfas, -it com pelo menos 300 iterações "
                                            "e -b entre 30 e 50 no reativo");
            }
            break;
    }
    return parametros;
}
