#ifndef TALLER3_VICENTEMORENO_EDSONCAQUEO_CORREDORA_H
#define TALLER3_VICENTEMORENO_EDSONCAQUEO_CORREDORA_H

#include <string>

enum class EstiloCarrera
{
    Escapista,   // E
    Lider,       // L
    Intermedia,  // I
    Remontadora  // R
};

class Corredora
{
private:
    int id_;
    std::string nombre_;
    EstiloCarrera estilo_;
    int distanciaBase_;
    int resistencia_;

public:
    Corredora();
    Corredora(int id, const std::string& nombre, EstiloCarrera estilo, int distanciaBase, int resistencia);

    int getId() const;
    const std::string& getNombre() const;
    EstiloCarrera getEstilo() const;
    char getCodigoEstilo() const;
    std::string getNombreEstilo() const;
    int getDistanciaBase() const;
    int getResistencia() const;

    void setId(int id);
    void setNombre(const std::string& nombre);
    void setEstilo(EstiloCarrera estilo);
    void setDistanciaBase(int distanciaBase);
    void setResistencia(int resistencia);

    static bool parsearEstilo(char codigo, EstiloCarrera& estiloSalida);
    static bool esDistanciaValida(int distancia);
    static bool esResistenciaValida(int resistencia);
};

#endif //TALLER3_VICENTEMORENO_EDSONCAQUEO_CORREDORA_H
