#include "Llegada.h"

Llegada::Llegada()
    : idCorredora_(0), nombreCorredora_(""), carril_(0), tiempoMs_(0) { }

Llegada::Llegada(int idCorredora, const std::string& nombreCorredora, int carril, long long tiempoMs)
    : idCorredora_(idCorredora), nombreCorredora_(nombreCorredora), carril_(carril), tiempoMs_(tiempoMs) { }

int Llegada::getIdCorredora() const {
    return idCorredora_;
}

const std::string& Llegada::getNombreCorredora() const {
    return nombreCorredora_;
}

int Llegada::getCarril() const {
    return carril_;
}

long long Llegada::getTiempoMs() const {
    return tiempoMs_;
}

bool Llegada::tieneMayorPrioridadQue(const Llegada& otra) const {
    if (tiempoMs_ != otra.tiempoMs_) {
        return tiempoMs_ < otra.tiempoMs_;
    }
    return carril_ < otra.carril_;
}