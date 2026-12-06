#include "Corredora.h"
#include <cctype>

Corredora::Corredora()
    : id_(0), nombre_(""), estilo_(EstiloCarrera::Intermedia), distanciaBase_(1), resistencia_(1) { }

Corredora::Corredora(int id, const std::string& nombre, EstiloCarrera estilo, int distanciaBase, int resistencia)
    : id_(id), nombre_(nombre), estilo_(estilo), distanciaBase_(distanciaBase), resistencia_(resistencia) { }

int Corredora::getId() const {
    return id_;
}

const std::string& Corredora::getNombre() const {
    return nombre_;
}

EstiloCarrera Corredora::getEstilo() const {
    return estilo_;
}

char Corredora::getCodigoEstilo() const {
    switch (estilo_) {
        case EstiloCarrera::Escapista:   return 'E';
        case EstiloCarrera::Lider: return 'L';
case EstiloCarrera::Intermedia: return 'I';
case EstiloCarrera::Remontadora: return 'R';
}
return 'I';
}

std::string Corredora::getNombreEstilo() const {
    switch (estilo_) {
        case EstiloCarrera::Escapista:   return "Escapista";
        case EstiloCarrera::Lider: return "Lider";
case EstiloCarrera::Intermedia: return "Intermedia";
case EstiloCarrera::Remontadora: return "Remontadora";
}
return "Intermedia";
}

int Corredora::getDistanciaBase() const {
    return distanciaBase_;
}

int Corredora::getResistencia() const {
    return resistencia_;
}

void Corredora::setId(int id) {
    id_ = id;
}

void Corredora::setNombre(const std::string& nombre) {
    nombre_ = nombre;
}

void Corredora::setEstilo(EstiloCarrera estilo) {
    estilo_ = estilo;
}

void Corredora::setDistanciaBase(int distanciaBase) {
    distanciaBase_ = distanciaBase;
}

void Corredora::setResistencia(int resistencia) {
    resistencia_ = resistencia;
}

bool Corredora::parsearEstilo(char codigo, EstiloCarrera & estiloSalida) {
    char c = static_cast<char>(std::toupper(static_cast < unsigned char > (codigo)));
    switch (c)
    {
        case 'E':
            estiloSalida = EstiloCarrera::Escapista;
            return true;
        case 'L':
            estiloSalida = EstiloCarrera::Lider;
            return true;
        case 'I':
            estiloSalida = EstiloCarrera::Intermedia;
            return true;
        case 'R':
            estiloSalida = EstiloCarrera::Remontadora;
            return true;
        default:
            return false;
    }
}

bool Corredora::esDistanciaValida(int distancia) {
    return distancia >= 1 && distancia <= 100;
}

bool Corredora::esResistenciaValida(int resistencia) {
    return resistencia >= 1 && resistencia <= 100;
}