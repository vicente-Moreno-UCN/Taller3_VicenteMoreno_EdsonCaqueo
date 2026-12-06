#ifndef LLEGADA_H
#define LLEGADA_H

#include <string>

class Llegada
{
    private:
    int idCorredora_;
    std::string nombreCorredora_;
    int carril_;
    long long tiempoMs_;

    public:
    Llegada();
    Llegada(int idCorredora, const std::string& nombreCorredora, int carril, long long tiempoMs);

    int getIdCorredora() const;
    const std::string& getNombreCorredora() const;
    int getCarril() const;
    long long getTiempoMs() const;

    bool tieneMayorPrioridadQue(const Llegada& otra) const;
};

#endif // LLEGADA_H