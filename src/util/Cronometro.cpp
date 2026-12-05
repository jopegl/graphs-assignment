// Responsável: P3
#include "util/Cronometro.h"

double Cronometro::segundos() const {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - inicio).count();
}
