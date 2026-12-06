#include "MinHeap.h"
#include <stdexcept>
#include <utility>

MinHeap::MinHeap() = default;

void MinHeap::subir(std::size_t indice) {
    while (indice > 0)
    {
        std::size_t padre = (indice - 1) / 2;
        if (datos_[indice].tieneMayorPrioridadQue(datos_[padre]))
        {
            std::swap(datos_[indice], datos_[padre]);
            indice = padre;
        }
        else
        {
            break;
        }
    }
}

void MinHeap::bajar(std::size_t indice) {
    std::size_t n = datos_.size();
    while (true)
    {
        std::size_t izquierda = 2 * indice + 1;
        std::size_t derecha = 2 * indice + 2;
        std::size_t menor = indice;

        if (izquierda < n && datos_[izquierda].tieneMayorPrioridadQue(datos_[menor]))
        {
            menor = izquierda;
        }
        if (derecha < n && datos_[derecha].tieneMayorPrioridadQue(datos_[menor]))
        {
            menor = derecha;
        }

        if (menor != indice)
        {
            std::swap(datos_[indice], datos_[menor]);
            indice = menor;
        }
        else
        {
            break;
        }
    }
}

void MinHeap::insertar(const Llegada& llegada) {
    datos_.push_back(llegada);
if (!datos_.empty())
{
    subir(datos_.size() - 1);
}
}

bool MinHeap::estaVacio() const {
    return datos_.empty();
}

std::size_t MinHeap::tamano() const {
    return datos_.size();
}

Llegada MinHeap::cima() const {
    if (datos_.empty()) {
        throw std::out_of_range("MinHeap esta vacio");
    }
    return datos_.front();
}

Llegada MinHeap::extraerMinimo() {
    if (datos_.empty())
    {
        throw std::out_of_range("No se puede extraer de un MinHeap vacio");
    }

    Llegada minimo = datos_.front();
    datos_[0] = datos_.back();
    datos_.pop_back();

    if (!datos_.empty())
    {
        bajar(0);
    }

    return minimo;
}

void MinHeap::limpiar() {
    datos_.clear();
}