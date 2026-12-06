#include "SimuladorCarrera.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <random>
#include <thread>

SimuladorCarrera::SimuladorCarrera() = default;

double SimuladorCarrera::obtenerMultiplicador(EstiloCarrera estilo, FaseCarrera fase) {
    switch (estilo)
    {
        case EstiloCarrera::Escapista:
            if (fase == FaseCarrera::Salida) return 1.10;
            if (fase == FaseCarrera::Desarrollo) return 1.00;
            return 0.95;

        case EstiloCarrera::Lider:
            if (fase == FaseCarrera::Salida) return 1.05;
            if (fase == FaseCarrera::Desarrollo) return 1.00;
            return 1.00;

        case EstiloCarrera::Intermedia:
            if (fase == FaseCarrera::Salida) return 0.95;
            if (fase == FaseCarrera::Desarrollo) return 1.00;
            return 1.10;

        case EstiloCarrera::Remontadora:
            if (fase == FaseCarrera::Salida) return 0.90;
            if (fase == FaseCarrera::Desarrollo) return 0.95;
            return 1.15;
    }
    return 1.00;
}

void SimuladorCarrera::dibujarBarraProgreso(double recorrido, int longitud, int anchoBarra) {
    if (longitud <= 0 || anchoBarra < 2)
    {
        std::cout << "|>";
        return;
    }

    double proporcion = recorrido / static_cast<double>(longitud);
    if (proporcion < 0.0) proporcion = 0.0;
    if (proporcion > 1.0) proporcion = 1.0;

    int llenos = static_cast<int>(proporcion * static_cast<double>(anchoBarra));
    if (llenos > anchoBarra) llenos = anchoBarra;

    std::cout << "|";
    for (int i = 0; i < llenos; ++i)
    {
        std::cout << "=";
    }
    std::cout << ">";
    int restantes = anchoBarra - llenos;
    for (int i = 0; i < restantes; ++i)
    {
        std::cout << " ";
    }
    std::cout << "|";
}

ResultadoCarrera SimuladorCarrera::ejecutarCarrera(
    const Pista& pista,
    const std::vector<Corredora>& seleccionadas,
    int idCorredoraFavorita,
    RegistroRecords& registroRecords
) {
    ResultadoCarrera resultadoFinal;
const std::size_t numCompetidoras = seleccionadas.size();
if (numCompetidoras == 0)
{
    return resultadoFinal;
}

const int longitudPista = pista.getLongitudMetros();
std::vector<CompetidoraInscrita> estadoCompetidoras(numCompetidoras);

for (std::size_t i = 0; i < numCompetidoras; ++i)
{
    estadoCompetidoras[i].corredora = seleccionadas[i];
    estadoCompetidoras[i].carril = static_cast<int>(i) + 1;
    estadoCompetidoras[i].recorrido = 0.0;
    estadoCompetidoras[i].energiaRestante = static_cast<double>(longitudPista) *
        (0.6 + 0.005 * static_cast<double>(seleccionadas[i].getResistencia()));
    estadoCompetidoras[i].ciclosHabilidadRestantes = 0;
    estadoCompetidoras[i].habilidadesActivadas = 0;
    estadoCompetidoras[i].termino = false;
    estadoCompetidoras[i].tiempoLlegadaMs = 0;

    if (seleccionadas[i].getId() == idCorredoraFavorita)
    {
        resultadoFinal.nombreFavorita = seleccionadas[i].getNombre();
    }
}

MinHeap heapLlegadas;
std::mutex mutexLlegadas;
std::mutex mutexEstado;

std::atomic<std::size_t> hilosListos {0};
std::atomic<bool> senalLargada {false};
std::atomic<bool> carreraFinalizada {false};
std::mutex mutexLargada;
std::condition_variable cvLargada;

std::vector < std::string> avisosHabilidad;
std::chrono::steady_clock::time_point instantePartida;

std::cout << "\nPreparando competidoras en '" << pista.getNombre()
          << "' (" << longitudPista << " m)...\n";

std::vector<std::thread> hilosCorredoras;
hilosCorredoras.reserve(numCompetidoras);

for (std::size_t idx = 0; idx < numCompetidoras; ++idx)
{
    hilosCorredoras.emplace_back([&, idx]() {
        std::random_device rd;
        std::seed_seq semilla{
            rd(),
                static_cast < unsigned int> (idx + 1),
                static_cast < unsigned int> (estadoCompetidoras[idx].corredora.getId() * 9973),
                static_cast < unsigned int> (
                    std::chrono::steady_clock::now().time_since_epoch().count() & 0xFFFFFFFFU
                )
            }
        ;
        std::mt19937 motorRng(semilla);
        std::uniform_real_distribution<double> distFormaDia(0.95, 1.05);
std::uniform_real_distribution<double> distAzar(0.90, 1.10);
std::uniform_real_distribution<double> distProbHabilidad(0.0, 1.0);

bool primerCiclo = true;

{
    std::unique_lock < std::mutex > lock (mutexLargada) ;
    ++hilosListos;
    cvLargada.notify_all();
    cvLargada.wait(lock, [&]() { return senalLargada.load(); });
}

while (true)
{
    double recorridoActual = 0.0;
    {
        std::lock_guard < std::mutex > lock (mutexEstado) ;
        recorridoActual = estadoCompetidoras[idx].recorrido;
    }

    if (recorridoActual >= static_cast<double>(longitudPista))
    {
        break;
    }

    FaseCarrera fase = pista.obtenerFase(recorridoActual);
    double multiplicador = obtenerMultiplicador(
        estadoCompetidoras[idx].corredora.getEstilo(),
        fase
    );

    double formaDelDia = 1.0;
    if (primerCiclo)
    {
        formaDelDia = distFormaDia(motorRng);
        primerCiclo = false;
    }

    double azar = distAzar(motorRng);

    double factorEnergia = 1.0;
    bool habilidadActiva = false;
    {
        std::lock_guard < std::mutex > lock (mutexEstado) ;
        factorEnergia = (estadoCompetidoras[idx].energiaRestante > 0.0) ? 1.0 : 0.6;
        habilidadActiva = (estadoCompetidoras[idx].ciclosHabilidadRestantes > 0);
    }

    double factorHabilidad = habilidadActiva ? 1.25 : 1.0;
    double distanciaBase = static_cast<double>(estadoCompetidoras[idx].corredora.getDistanciaBase());

    double avance = (distanciaBase / 8.0) *
                    multiplicador *
                    formaDelDia *
                    azar *
                    factorEnergia *
                    factorHabilidad;

    if (avance < 0.0)
    {
        avance = 0.0;
    }

    bool cruzoMetaEnEsteCiclo = false;
    {
        std::lock_guard < std::mutex > lock (mutexEstado) ;
        double nuevoRecorrido = estadoCompetidoras[idx].recorrido + avance;
        if (nuevoRecorrido >= static_cast<double>(longitudPista))
        {
            nuevoRecorrido = static_cast<double>(longitudPista);
            cruzoMetaEnEsteCiclo = true;
        }
        estadoCompetidoras[idx].recorrido = nuevoRecorrido;
        estadoCompetidoras[idx].energiaRestante -= avance;

        if (estadoCompetidoras[idx].ciclosHabilidadRestantes > 0)
        {
            estadoCompetidoras[idx].ciclosHabilidadRestantes -= 1;
        }

        if (!cruzoMetaEnEsteCiclo &&
            estadoCompetidoras[idx].ciclosHabilidadRestantes == 0 &&
            estadoCompetidoras[idx].habilidadesActivadas < 2)
        {
            if (distProbHabilidad(motorRng) < 0.015)
            {
                estadoCompetidoras[idx].ciclosHabilidadRestantes = 10;
                estadoCompetidoras[idx].habilidadesActivadas += 1;
                avisosHabilidad.push_back(
                    ">> ¡" + estadoCompetidoras[idx].corredora.getNombre() +
                    " activa su habilidad!"
                );
            }
        }

        if (cruzoMetaEnEsteCiclo && !estadoCompetidoras[idx].termino)
        {
            estadoCompetidoras[idx].termino = true;
        }
    }

    if (cruzoMetaEnEsteCiclo)
    {
        auto ahora = std::chrono::steady_clock::now();
        long long transcurridoMs = std::chrono::duration_cast<std::chrono::milliseconds>(
            ahora - instantePartida
        ).count();
        if (transcurridoMs < 0)
        {
            transcurridoMs = 0;
        }

        {
            std::lock_guard < std::mutex > lock (mutexEstado) ;
            estadoCompetidoras[idx].tiempoLlegadaMs = transcurridoMs;
        }

        {
            std::lock_guard < std::mutex > lock (mutexLlegadas) ;
            heapLlegadas.insertar(Llegada(
                estadoCompetidoras[idx].corredora.getId(),
                estadoCompetidoras[idx].corredora.getNombre(),
                estadoCompetidoras[idx].carril,
                transcurridoMs
            ));
        }
        break;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}
        });
    }

    //Espera  a que todos los hilos esten listos
    {
    std::unique_lock < std::mutex > lock (mutexLargada) ;
    cvLargada.wait(lock, [&]() { return hilosListos.load() == numCompetidoras; });
    instantePartida = std::chrono::steady_clock::now();
    senalLargada.store(true);
}
cvLargada.notify_all();

//hilo de transmicion que se actualiza cada 200 metros
std::thread hiloTransmision([&] () {
        while (!carreraFinalizada.load())
{
    std::vector<CompetidoraInscrita> copiaEstado;
    std::vector < std::string> copiaAvisos;
    {
        std::lock_guard < std::mutex > lock (mutexEstado) ;
        copiaEstado = estadoCompetidoras;
        copiaAvisos = avisosHabilidad;
        avisosHabilidad.clear();
    }

    std::cout << "\n===========================================================\n";
    std::cout << "AURA DERBY - " << pista.getNombre() << " (" << longitudPista << " m)\n";
    std::cout << "-----------------------------------------------------------\n";

    for (const auto&comp : copiaEstado) {
                int metrosEnteros = static_cast<int>(comp.recorrido);
if (metrosEnteros > longitudPista)
{
    metrosEnteros = longitudPista;
}

std::cout << "[" << comp.carril << "] "
          << std::left << std::setw(18) << comp.corredora.getNombre()
          << " (" << comp.corredora.getCodigoEstilo() << ") ";
dibujarBarraProgreso(comp.recorrido, longitudPista, 16);
std::cout << " " << std::right << std::setw(4) << metrosEnteros << " m\n";
            }

            std::cout << "-----------------------------------------------------------\n";
for (const auto&aviso : copiaAvisos) {
                std::cout << aviso << "\n";
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }
    });

//espera a que las umas terminen usando el join()
for (std::thread & hilo : hilosCorredoras)
{
    if (hilo.joinable())
    {
        hilo.join();
    }
}

carreraFinalizada.store(true);
if (hiloTransmision.joinable())
{
    hiloTransmision.join();
}

//Extrae los puestos ordenados con el minheap
std::vector<Llegada> ordenadas;
ordenadas.reserve(numCompetidoras);
while (!heapLlegadas.estaVacio())
{
    ordenadas.push_back(heapLlegadas.extraerMinimo());
}

resultadoFinal.clasificacion = ordenadas;

for (std::size_t i = 0; i < ordenadas.size(); ++i)
{
    if (ordenadas[i].getIdCorredora() == idCorredoraFavorita)
    {
        int pos = static_cast<int>(i) + 1;
        resultadoFinal.posicionFavorita = pos;
        resultadoFinal.favoritaEnPodio = (pos >= 1 && pos <= 3);
        break;
    }
}

registroRecords.registrarResultadoCarrera(ordenadas, pista.getNombre());

//clasificacion final es impresa
std::cout << "\n=============== RESULTADO FINAL ===============\n";
long long tiempoGanadora = ordenadas.empty() ? 0 : ordenadas.front().getTiempoMs();
for (std::size_t i = 0; i < ordenadas.size(); ++i)
{
    long long diferencia = ordenadas[i].getTiempoMs() - tiempoGanadora;
    std::cout << (i + 1) << ". "
              << std::left << std::setw(18) << ordenadas[i].getNombreCorredora()
              << std::right << std::setw(7) << ordenadas[i].getTiempoMs() << " ms";
    if (i > 0)
    {
        std::cout << "  (+" << diferencia << " ms)";
    }
    std::cout << "\n";
}
std::cout << "===============================================\n";

return resultadoFinal;
}