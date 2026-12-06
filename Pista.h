#ifndef TALLER3_VICENTEMORENO_EDSONCAQUEO_PISTA_H
#define TALLER3_VICENTEMORENO_EDSONCAQUEO_PISTA_H

#include <string>

enum class FaseCarrera
{
    Salida,
    Desarrollo,
    Final
};

class Pista
{
private:
    std::string nombre_;
    int longitudMetros_;

public:
    Pista();
    Pista(const std::string& nombre, int longitudMetros);

    const std::string& getNombre() const;
    int getLongitudMetros() const;

    void setNombre(const std::string& nombre);
    void setLongitudMetros(int longitudMetros);

    FaseCarrera obtenerFase(double metrosRecorridos) const;
    static bool esLongitudValida(int longitudMetros);
};

#endif //TALLER3_VICENTEMORENO_EDSONCAQUEO_PISTA_H
