#ifndef UTIL_CRONOMETRO_H
#define UTIL_CRONOMETRO_H

#include <chrono>

class Cronometro {
  public:
    double segundos() const;

  private:
    const std::chrono::steady_clock::time_point inicio = std::chrono::steady_clock::now();
};

#endif // UTIL_CRONOMETRO_H
