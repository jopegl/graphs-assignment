#ifndef UTIL_ALEATORIO_H
#define UTIL_ALEATORIO_H
#include <cstdint>
#include <random>

// Responsável: P3
// TODO: declarar a classe Aleatorio

class Aleatorio {
  public:
    Aleatorio(std::uint32_t semente);

    int sortearInteiro(int min, int max);

    double sortearDecimal(double min, double max);

  private:
    std::mt19937 gerador;
};

#endif // UTIL_ALEATORIO_H
