// Responsável: P3
#include "util/Aleatorio.h"
#include <cstdint>
#include <random>

using namespace std;

Aleatorio::Aleatorio(std::uint32_t semente) { gerador.seed(semente); }

int Aleatorio::sortearInteiro(int min, int max) {
    // compensa usar isso pra remover o viés que o gerador teria dependendo do
    // intervalo selecionado
    uniform_int_distribution<int> sorteador(min, max);
    return sorteador(gerador);
}

double Aleatorio::sortearDecimal(double min, double max) {
    uniform_real_distribution<double> sorteador(min, max);
    return sorteador(gerador);
}
