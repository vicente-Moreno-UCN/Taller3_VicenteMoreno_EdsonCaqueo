#ifndef CARGADORARCHIVOS_H
#define CARGADORARCHIVOS_H

#include "Corredora.h"
#include "Pista.h"
#include <string>
#include <vector>

struct ResultadoCarga
{
    bool ok = false;
    std::string mensajeError;
    std::vector<Corredora> corredoras;
    std::vector<Pista> pistas;
};

class CargadorArchivos
{
    private:
    static std::string recortarEspacios(const std::string& texto);
    static bool parsearEnteroSeguro(const std::string& texto, int& valorSalida);

    static bool cargarCorredoras(
        const std::string& rutaArchivo,
        std::vector<Corredora>& salidaCorredoras,
        std::string& errorSalida
    );

    static bool cargarPistas(
        const std::string& rutaArchivo,
        std::vector<Pista>& salidaPistas,
        std::string& errorSalida
    );

public:
    static ResultadoCarga cargarEnParalelo(
        const std::string& rutaCorredoras,
        const std::string& rutaPistas
    );
};

#endif // CARGADORARCHIVOS_H