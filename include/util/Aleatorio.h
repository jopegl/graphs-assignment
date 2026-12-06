#ifndef UTIL_ALEATORIO_H
#define UTIL_ALEATORIO_H
#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

class Aleatorio {
  public:
    explicit Aleatorio(std::uint32_t semente);

    int sortearInteiro(int min, int max);
    std::size_t sortearIndice(std::size_t quantidade);
    std::size_t sortearIndicePonderado(const std::vector<double>& pesos);

    double sortearDecimal(double min, double max);

  private:
    std::mt19937 gerador;
};

#endif // UTIL_ALEATORIO_H
