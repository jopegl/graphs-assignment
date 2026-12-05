// Responsável: P3
#include "util/Parametros.h"

#include <chrono>
#include <cstdint>
#include <iostream>
#include <stdexcept>

int main(int argc, char *argv[]) {
    try {
        const auto parametros = lerParametros(argc, argv);
        const std::uint32_t semente = parametros.semente
            ? *parametros.semente
            : static_cast<std::uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
                  std::chrono::system_clock::now().time_since_epoch()).count());

        std::cout << "Semente: " << semente << std::endl;
        std::cerr << "Execução de " << nomeAlgoritmo(parametros.algoritmo)
                  << " pendente da integração do leitor, do problema, "
                     "dos algoritmos e do verificador.\n";
        return 1;
    } catch (const std::invalid_argument& erro) {
        std::cerr << erro.what() << '\n';
        return 2;
    }
}
