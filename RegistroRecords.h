#ifndef REGISTRORECORDS_H
#define REGISTRORECORDS_H

#include "Llegada.h"
#include <string>
#include <vector>

struct EstadisticaCorredora
{
    int idCorredora = 0;
    std::string nombreCorredora;
    int carrerasCorridas = 0;
    int victorias = 0;
    int podios = 0;
    bool tieneMejorTiempo = false;
    long long mejorTiempoMs = 0;
    std::string mejorPista;
};

class RegistroRecords
{
    private:
    std::vector<EstadisticaCorredora> registros_;

    int buscarIndicePorId(int idCorredora) const;

    public:
    RegistroRecords();

    void registrarResultadoCarrera(
        const std::vector<Llegada>& clasificacionOrdenada,
        const std::string& nombrePista
    );

    const std::vector<EstadisticaCorredora>& obtenerRegistrosOrdenados() const;
    bool estaVacio() const;
};

#endif // REGISTRORECORDS_H