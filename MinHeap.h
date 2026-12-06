//
// Created by PC on 06-12-2026.
//

#ifndef TALLER3_VICENTEMORENO_EDSONCAQUEO_MINHEAP_H
#define TALLER3_VICENTEMORENO_EDSONCAQUEO_MINHEAP_H

#include "Llegada.h"
#include <cstddef>
#include <vector>

class MinHeap
{
private:
    std::vector<Llegada> datos_;

    void subir(std::size_t indice);
    void bajar(std::size_t indice);

public:
    MinHeap();

    void insertar(const Llegada& llegada);
    bool estaVacio() const;
    std::size_t tamano() const;
    Llegada cima() const;
    Llegada extraerMinimo();
    void limpiar();
};

#endif //TALLER3_VICENTEMORENO_EDSONCAQUEO_MINHEAP_H
