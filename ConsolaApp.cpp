#include "ConsolaApp.h"
#include "CargadorArchivos.h"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <numeric>

ConsolaApp::ConsolaApp(const std::string& rutaCorredoras, const std::string& rutaPistas)
    : rutaCorredoras_(rutaCorredoras),
      rutaPistas_(rutaPistas),
      carrerasRealizadas_(0) {
    std::random_device rd;
    std::seed_seq semilla{
        rd(),
        static_cast < unsigned int> (
            std::chrono::steady_clock::now().time_since_epoch().count() & 0xFFFFFFFFU
        )
    }
    ;
    rng_.seed(semilla);
}

int ConsolaApp::leerEnteroValidado(const std::string& mensaje, int minimo, int maximo) {
    while (true) {
        std::cout << mensaje;
std::string linea;
if (!std::getline(std::cin, linea))
{
    return minimo;
}

std::size_t inicio = 0;
while (inicio < linea.size() && std::isspace(static_cast < unsigned char > (linea[inicio])))
{
    ++inicio;
}
std::size_t fin = linea.size();
while (fin > inicio && std::isspace(static_cast < unsigned char > (linea[fin - 1])))
{
    --fin;
}
std::string limpia = linea.substr(inicio, fin - inicio);

if (limpia.empty())
{
    std::cout << "Entrada invalida: no puede estar vacia. Hazlo de nuevo.\n";
    continue;
}

std::size_t idx = (limpia[0] == '+' || limpia[0] == '-') ? 1 : 0;
bool esNumero = (idx < limpia.size());
for (; idx < limpia.size(); ++idx)
{
    if (!std::isdigit(static_cast < unsigned char > (limpia[idx])))
    {
        esNumero = false;
        break;
    }
}

if (!esNumero)
{
    std::cout << "Entrada invalida: debe ingresar un numero entero. Hazlo de nuevo.\n";
    continue;
}

try
{
    long long valor = std::stoll(limpia);
    if (valor < minimo || valor > maximo)
    {
        std::cout << "Entrada invalida: el valor debe estar entre. Hazlo de nuevo. "
                  << minimo << " y " << maximo << ". Hazlo de nuevo.\n";
        continue;
    }
    return static_cast<int>(valor);
}
catch (...) {
    std::cout << "Entrada invalida: numero fuera de rango. Hazlo de nuevo.\n";
}
}
}

void ConsolaApp::mostrarMenuPrincipal() const {
    std::cout << "\n=========================================\n";
std::cout << "          AURA DERBY: IRONBYTE\n";
std::cout << "=========================================\n";
std::cout << "Carreras realizadas: [ " << carrerasRealizadas_ << " ]\n";
std::cout << "=========================================\n";
std::cout << "1. Ver plantel de corredoras\n";
std::cout << "2. Organizar carrera\n";
std::cout << "3. Ver registro de records\n";
std::cout << "4. Salir\n";
}

void ConsolaApp::verPlantelCorredoras() const {
    std::cout << "\n==================== PLANTEL DE CORREDORAS ====================\n";
std::cout << std::left
          << std::setw(5) << "ID"
          << std::setw(22) << "Nombre"
          << std::setw(15) << "Estilo"
          << std::setw(12) << "Distancia"
          << std::setw(12) << "Resistencia" << "\n";
std::cout << "---------------------------------------------------------------\n";

for (const Corredora&c : plantel_) {
        std::cout << std::left
                  << std::setw(5) << c.getId()
                  << std::setw(22) << c.getNombre()
                  << std::setw(15) << c.getNombreEstilo()
                  << std::setw(12) << c.getDistanciaBase()
                  << std::setw(12) << c.getResistencia() << "\n";
    }
    std::cout << "===============================================================\n";
}

void ConsolaApp::organizarCarrera() {
    std::cout << "\n================ ORGANIZAR CARRERA ================\n";
    std::cout << "Pistas disponibles:\n";
    for (std::size_t i = 0; i < pistas_.size(); ++i)
    {
        std::cout << "  " << (i + 1) << ". " << pistas_[i].getNombre()
                  << " (" << pistas_[i].getLongitudMetros() << " m)\n";
    }

    int opcionPista = leerEnteroValidado(
        "Seleccione el numero de la pista: ",
        1,
        static_cast<int>(pistas_.size())
    );
    const Pista&pistaElegida = pistas_[static_cast<std::size_t>(opcionPista - 1)];

    // Sorteo aleatorio entre 4 y 8 corredoras sin repetir
    int maxInscritas = std::min<int>(8, static_cast<int>(plantel_.size()));
    std::uniform_int_distribution<int> distCantidad(4, maxInscritas);
    int cantidadInscritas = distCantidad(rng_);

    std::vector<std::size_t> indices(plantel_.size());
    std::iota(indices.begin(), indices.end(), 0);
    std::shuffle(indices.begin(), indices.end(), rng_);

    std::vector<Corredora> inscritas;
    inscritas.reserve(static_cast<std::size_t>(cantidadInscritas));
    for (int i = 0; i < cantidadInscritas; ++i)
    {
        inscritas.push_back(plantel_[indices[static_cast<std::size_t>(i)]]);
    }

    std::cout << "\nPista seleccionada: " << pistaElegida.getNombre()
              << " (" << pistaElegida.getLongitudMetros() << " m)\n";
    std::cout << "Corredoras inscritas en la carrera:\n";
    for (std::size_t i = 0; i < inscritas.size(); ++i)
    {
        std::cout << "  Carril [" << (i + 1) << "] "
                  << inscritas[i].getNombre()
                  << " (" << inscritas[i].getNombreEstilo()
                  << " | Dist: " << inscritas[i].getDistanciaBase()
                  << " | Res: " << inscritas[i].getResistencia() << ")\n";
    }

    int carrilFavorita = leerEnteroValidado(
        "\nElija el numero de carril de su corredora favorita (1-" +
            std::to_string(inscritas.size()) + "): ",
        1,
        static_cast<int>(inscritas.size())
    );

    int idFavorita = inscritas[static_cast<std::size_t>(carrilFavorita - 1)].getId();

    ResultadoCarrera resultado = simulador_.ejecutarCarrera(
        pistaElegida,
        inscritas,
        idFavorita,
        registroRecords_
    );

    carrerasRealizadas_ += 1;

    if (resultado.posicionFavorita != -1)
    {
        if (resultado.favoritaEnPodio)
        {
            std::cout << "\n¡Felicidades! Tu favorita, " << resultado.nombreFavorita
                      << ", quedo en el podio en el " << resultado.posicionFavorita << "° lugar.\n";
        }
        else
        {
            std::cout << "\nTu favorita, " << resultado.nombreFavorita
                      << ", termino en el " << resultado.posicionFavorita
                      << "° lugar (fuera del podio).\n";
        }
    }
}

void ConsolaApp::verRegistroRecords() const {
    std::cout << "\n============================= REGISTRO DE RECORDS =============================\n";
if (registroRecords_.estaVacio())
{
    std::cout << "Aun no hay corredoras con carreras registradas en esta sesion.\n";
    std::cout << "===============================================================================\n";
    return;
}

std::cout << std::left
          << std::setw(5) << "ID"
          << std::setw(20) << "Nombre"
          << std::setw(10) << "Carreras"
          << std::setw(11) << "Victorias"
          << std::setw(8) << "Podios"
          << std::setw(14) << "Mejor Tiempo"
          << "Pista\n";
std::cout << "-------------------------------------------------------------------------------\n";

for (const EstadisticaCorredora&reg : registroRecords_.obtenerRegistrosOrdenados()) {
    std::string textoTiempo = reg.tieneMejorTiempo
        ? (std::to_string(reg.mejorTiempoMs) + " ms")
        : "-";
    std::cout << std::left
              << std::setw(5) << reg.idCorredora
              << std::setw(20) << reg.nombreCorredora
              << std::setw(10) << reg.carrerasCorridas
              << std::setw(11) << reg.victorias
              << std::setw(8) << reg.podios
              << std::setw(14) << textoTiempo
              << reg.mejorPista << "\n";
}
std::cout << "===============================================================================\n";
}

void ConsolaApp::liberarRecursos() {
    plantel_.clear();
    plantel_.shrink_to_fit();
    pistas_.clear();
    pistas_.shrink_to_fit();
}

int ConsolaApp::ejecutar() {
    ResultadoCarga carga = CargadorArchivos::cargarEnParalelo(rutaCorredoras_, rutaPistas_);
    if (!carga.ok)
    {
        std::cerr << "\n[ERROR DE CARGA]\n" << carga.mensajeError << "\n";
        std::cerr << "El sistema finalizara su ejecucion.\n";
        return 1;
    }

    plantel_ = std::move(carga.corredoras);
    pistas_ = std::move(carga.pistas);

    bool ejecutando = true;
    while (ejecutando)
    {
        mostrarMenuPrincipal();
        int opcion = leerEnteroValidado("Seleccione una opcion: ", 1, 4);

        switch (opcion)
        {
            case 1:
                verPlantelCorredoras();
                break;
            case 2:
                organizarCarrera();
                break;
            case 3:
                verRegistroRecords();
                break;
            case 4:
                ejecutando = false;
                break;
        }
    }

    liberarRecursos();
    return 0;
}