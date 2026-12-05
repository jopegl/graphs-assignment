#ifndef HEURISTICAS_LISTACANDIDATOS_H
#define HEURISTICAS_LISTACANDIDATOS_H

#include <cstddef>
#include <optional>
#include <vector>

class Aleatorio;

enum class SentidoNota { Minimizar, Maximizar };

class ListaCandidatos {
  public:
    // As notas são finitas e os índices seguem a ordem dos candidatos recebidos.
    static std::vector<std::size_t> filtrar(const std::vector<double>& notas,
                                           double alfa, SentidoNota sentido);
    static std::optional<std::size_t> sortear(const std::vector<double>& notas,
                                              double alfa, SentidoNota sentido,
                                              Aleatorio& rng);
};

#endif // HEURISTICAS_LISTACANDIDATOS_H
