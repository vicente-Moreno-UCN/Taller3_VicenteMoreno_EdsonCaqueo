#include "RegistroRecords.h"
#include <algorithm>

RegistroRecords::RegistroRecords() = default;

int RegistroRecords::buscarIndicePorId(int idCorredora) const {
    for (std::size_t i = 0; i < registros_.size(); ++i) {
    if (registros_[i].idCorredora == idCorredora)
    {
        return static_cast<int>(i);
    }
}
return -1;
}

void RegistroRecords::registrarResultadoCarrera(
    const std::vector<Llegada>& clasificacionOrdenada,
    const std::string& nombrePista
) {
    for (std::size_t i = 0; i < clasificacionOrdenada.size(); ++i) {
    const Llegada&llegada = clasificacionOrdenada[i];
    int indice = buscarIndicePorId(llegada.getIdCorredora());

    if (indice == -1)
    {
        EstadisticaCorredora nueva;
        nueva.idCorredora = llegada.getIdCorredora();
        nueva.nombreCorredora = llegada.getNombreCorredora();
        registros_.push_back(nueva);
        indice = static_cast<int>(registros_.size()) - 1;
    }

    EstadisticaCorredora & stat = registros_[static_cast<std::size_t>(indice)];
    stat.carrerasCorridas += 1;

    if (i == 0)
    {
        stat.victorias += 1;
    }
    if (i < 3)
    {
        stat.podios += 1;
    }

    if (!stat.tieneMejorTiempo || llegada.getTiempoMs() < stat.mejorTiempoMs)
    {
        stat.tieneMejorTiempo = true;
        stat.mejorTiempoMs = llegada.getTiempoMs();
        stat.mejorPista = nombrePista;
    }
}

std::sort(registros_.begin(), registros_.end(),
          [](const EstadisticaCorredora& a, const EstadisticaCorredora& b) {
                  return a.idCorredora < b.idCorredora;
              });
}

const std::vector<EstadisticaCorredora>& RegistroRecords::obtenerRegistrosOrdenados() const {
    return registros_;
}

bool RegistroRecords::estaVacio() const {
    return registros_.empty();
}