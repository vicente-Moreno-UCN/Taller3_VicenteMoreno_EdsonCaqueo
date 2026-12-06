#ifndef MINHEAP_H
#define MINHEAP_H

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

#endif // MINHEAP_H