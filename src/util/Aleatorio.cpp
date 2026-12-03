// Responsável: P3
#include "util/Aleatorio.h"
#include <cstdint>
#include <random>

Aleatorio::Aleatorio(std::uint32_t semente) { gerador.seed(semente); }

int Aleatorio::sortearInteiro(int min, int max) {
    // compensa usar isso pra remover o viés que o gerador teria dependendo do
    // intervalo selecionado
    std::uniform_int_distribution<int> sorteador(min, max);
    return sorteador(gerador);
}
