#include "Pista.h"

Pista::Pista()
    : nombre_(""), longitudMetros_(1000) { }

Pista::Pista(const std::string& nombre, int longitudMetros)
    : nombre_(nombre), longitudMetros_(longitudMetros) { }

const std::string& Pista::getNombre() const {
    return nombre_;
}

int Pista::getLongitudMetros() const {
    return longitudMetros_;
}

void Pista::setNombre(const std::string& nombre) {
    nombre_ = nombre;
}

void Pista::setLongitudMetros(int longitudMetros) {
    longitudMetros_ = longitudMetros;
}

FaseCarrera Pista::obtenerFase(double metrosRecorridos) const {
    if (longitudMetros_ <= 0) {
        return FaseCarrera::Salida;
    }

    double proporcion = metrosRecorridos / static_cast<double>(longitudMetros_);
if (proporcion <= 0.20)
{
    return FaseCarrera::Salida;
}
if (proporcion <= 0.60)
{
    return FaseCarrera::Desarrollo;
}
return FaseCarrera::Final;
}

bool Pista::esLongitudValida(int longitudMetros) {
    return longitudMetros >= 1000 &&
           longitudMetros <= 3200 &&
           (longitudMetros % 100) == 0;
}