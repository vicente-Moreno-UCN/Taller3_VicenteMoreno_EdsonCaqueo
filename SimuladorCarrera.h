#ifndef SIMULADORCARRERA_H
#define SIMULADORCARRERA_H

#include "Corredora.h"
#include "Llegada.h"
#include "MinHeap.h"
#include "Pista.h"
#include "RegistroRecords.h"
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <string>
#include <vector>

struct CompetidoraInscrita
{
    Corredora corredora;
    int carril = 0;
    double recorrido = 0.0;
    double energiaRestante = 0.0;
    int ciclosHabilidadRestantes = 0;
    int habilidadesActivadas = 0;
    bool termino = false;
    long long tiempoLlegadaMs = 0;
};

struct ResultadoCarrera
{
    std::vector<Llegada> clasificacion;
    int posicionFavorita = -1; // 1..N, o -1 si no se eligio
    bool favoritaEnPodio = false;
    std::string nombreFavorita;
};

class SimuladorCarrera
{
    private:
    static double obtenerMultiplicador(EstiloCarrera estilo, FaseCarrera fase);
    static void dibujarBarraProgreso(double recorrido, int longitud, int anchoBarra);

    public:
    SimuladorCarrera();

    ResultadoCarrera ejecutarCarrera(
        const Pista& pista,
        const std::vector<Corredora>& seleccionadas,
        int idCorredoraFavorita,
        RegistroRecords& registroRecords
    );
};

#endif // SIMULADORCARRERA_H