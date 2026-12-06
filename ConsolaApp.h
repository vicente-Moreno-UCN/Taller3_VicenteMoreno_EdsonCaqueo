#ifndef CONSOLAAPP_H
#define CONSOLAAPP_H

#include "Corredora.h"
#include "Pista.h"
#include "RegistroRecords.h"
#include "SimuladorCarrera.h"
#include <random>
#include <string>
#include <vector>

class ConsolaApp
{
    private:
    std::string rutaCorredoras_;
    std::string rutaPistas_;
    std::vector<Corredora> plantel_;
    std::vector<Pista> pistas_;
    RegistroRecords registroRecords_;
    SimuladorCarrera simulador_;
    int carrerasRealizadas_;
    std::mt19937 rng_;

    int leerEnteroValidado(const std::string& mensaje, int minimo, int maximo);
    void mostrarMenuPrincipal() const;
    void verPlantelCorredoras() const;
    void organizarCarrera();
    void verRegistroRecords() const;
    void liberarRecursos();

    public:
    ConsolaApp(
        const std::string& rutaCorredoras = "corredoras.csv",
        const std::string& rutaPistas = "pistas.txt"
    );

    int ejecutar();
};

#endif // CONSOLAAPP_H