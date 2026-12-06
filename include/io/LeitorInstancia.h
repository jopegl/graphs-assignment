#ifndef IO_LEITORINSTANCIA_H
#define IO_LEITORINSTANCIA_H

#include <filesystem>
#include "grafo/Grafo.h"

// Responsável: P1

class LeitorInstancia{

public:
    static Grafo ler(const std::filesystem::path& caminho);
};

#endif // IO_LEITORINSTANCIA_H
