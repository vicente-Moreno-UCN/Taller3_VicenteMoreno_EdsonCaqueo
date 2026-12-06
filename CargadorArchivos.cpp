#include "CargadorArchivos.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <thread>
#include <unordered_set>

std::string CargadorArchivos::recortarEspacios(const std::string& texto) {
    std::size_t inicio = 0;
while (inicio < texto.size() &&
       std::isspace(static_cast < unsigned char > (texto[inicio])))
{
    ++inicio;
}

std::size_t fin = texto.size();
while (fin > inicio &&
       std::isspace(static_cast < unsigned char > (texto[fin - 1])))
{
    --fin;
}

return texto.substr(inicio, fin - inicio);
}

bool CargadorArchivos::parsearEnteroSeguro(const std::string& texto, int& valorSalida) {
    std::string limpio = recortarEspacios(texto);
if (limpio.empty())
{
    return false;
}

std::size_t idx = 0;
if (limpio[idx] == '+' || limpio[idx] == '-')
{
    ++idx;
}
if (idx == limpio.size())
{
    return false;
}
for (; idx < limpio.size(); ++idx)
{
    if (!std::isdigit(static_cast < unsigned char > (limpio[idx])))
    {
        return false;
    }
}

try
{
    long long valor = std::stoll(limpio);
    if (valor < -2147483648LL || valor > 2147483647LL) {
        return false;
    }
    valorSalida = static_cast<int>(valor);
    return true;
}
catch (...) {
    return false;
}
}

bool CargadorArchivos::cargarCorredoras(
    const std::string& rutaArchivo,
    std::vector<Corredora>& salidaCorredoras,
    std::string& errorSalida
) {
    salidaCorredoras.clear();
errorSalida.clear();

std::ifstream archivo(rutaArchivo);
if (!archivo.is_open())
{
    errorSalida = "No se pudo abrir el archivo '" + rutaArchivo + "'.";
    return false;
}

std::unordered_set < std::string> nombresVistos;
std::string linea;
int numeroLinea = 0;
int siguienteId = 1;

while (std::getline(archivo, linea))
{
    ++numeroLinea;
    if (!linea.empty() && linea.back() == '\r')
    {
        linea.pop_back();
    }

    std::string lineaLimpia = recortarEspacios(linea);
    if (lineaLimpia.empty())
    {
        continue;
    }

    //Permite cabecera opcional si empieza con "Nombre"
    if (numeroLinea == 1 && lineaLimpia.rfind("Nombre", 0) == 0)
    {
        continue;
    }

    //Usa tanto "," por lo solicitado en el enunciado, pero tambien acepta ";" como esta en el csv de corredoras
    char separador = (lineaLimpia.find(',') != std::string::npos) ? ',' : ';';
    std::vector < std::string> campos;
    std::stringstream ss(lineaLimpia);
    std::string campo;
    while (std::getline(ss, campo, separador))
    {
        campos.push_back(recortarEspacios(campo));
    }

    if (campos.size() != 4)
    {
        errorSalida = "Error en '" + rutaArchivo + "' linea " + std::to_string(numeroLinea) +
                      ": se esperaban 4 campos obligatorios.";
        return false;
    }

    const std::string&nombre = campos[0];
    if (nombre.empty())
    {
        errorSalida = "Error en '" + rutaArchivo + "' linea " + std::to_string(numeroLinea) +
                      ": el nombre no puede estar vacio.";
        return false;
    }

    if (nombresVistos.find(nombre) != nombresVistos.end())
    {
        errorSalida = "Error en '" + rutaArchivo + "' linea " + std::to_string(numeroLinea) +
                      ": nombre de corredora duplicado ('" + nombre + "').";
        return false;
    }

    if (campos[1].size() != 1)
    {
        errorSalida = "Error en '" + rutaArchivo + "' linea " + std::to_string(numeroLinea) +
                      ": estilo invalido.";
        return false;
    }

    EstiloCarrera estilo;
    if (!Corredora::parsearEstilo(campos[1][0], estilo))
    {
        errorSalida = "Error en '" + rutaArchivo + "' linea " + std::to_string(numeroLinea) +
                      ": estilo debe ser E, L, I o R.";
        return false;
    }

    int distancia = 0;
    if (!parsearEnteroSeguro(campos[2], distancia) || !Corredora::esDistanciaValida(distancia))
    {
        errorSalida = "Error en '" + rutaArchivo + "' linea " + std::to_string(numeroLinea) +
                      ": distancia debe ser un entero entre 1 y 100.";
        return false;
    }

    int resistencia = 0;
    if (!parsearEnteroSeguro(campos[3], resistencia) || !Corredora::esResistenciaValida(resistencia))
    {
        errorSalida = "Error en '" + rutaArchivo + "' linea " + std::to_string(numeroLinea) +
                      ": resistencia debe ser un entero entre 1 y 100.";
        return false;
    }

    nombresVistos.insert(nombre);
    salidaCorredoras.emplace_back(siguienteId, nombre, estilo, distancia, resistencia);
    ++siguienteId;
} //fin de manejo de errores

if (salidaCorredoras.size() < 4)
{
    errorSalida = "Error en '" + rutaArchivo + "': debe contener al menos 4 corredoras.";
    return false;
}

return true;
}

bool CargadorArchivos::cargarPistas(
    const std::string& rutaArchivo,
    std::vector<Pista>& salidaPistas,
    std::string& errorSalida
) {
    salidaPistas.clear();
errorSalida.clear();

std::ifstream archivo(rutaArchivo);
if (!archivo.is_open())
{
    errorSalida = "No se pudo abrir el archivo '" + rutaArchivo + "'.";
    return false;
}

std::unordered_set < std::string> nombresVistos;
std::string linea;
int numeroLinea = 0;

while (std::getline(archivo, linea))
{
    ++numeroLinea;
    if (!linea.empty() && linea.back() == '\r')
    {
        linea.pop_back();
    }

    std::string lineaLimpia = recortarEspacios(linea);
    if (lineaLimpia.empty())
    {
        continue;
    }

    if (numeroLinea == 1 && lineaLimpia.rfind("Nombre;", 0) == 0)
    {
        continue;
    }

    std::size_t posSep = lineaLimpia.find(';');
    if (posSep == std::string::npos || lineaLimpia.find(';', posSep + 1) != std::string::npos) {
        errorSalida = "Error en '" + rutaArchivo + "' linea " + std::to_string(numeroLinea) +
                      ": formato invalido, se espera 'Nombre;Longitud'.";
        return false;
    }

    std::string nombre = recortarEspacios(lineaLimpia.substr(0, posSep));
    std::string textoLongitud = recortarEspacios(lineaLimpia.substr(posSep + 1));

    if (nombre.empty())
    {
        errorSalida = "Error en '" + rutaArchivo + "' linea " + std::to_string(numeroLinea) +
                      ": el nombre de la pista no puede estar vacio.";
        return false;
    }

    if (nombresVistos.find(nombre) != nombresVistos.end())
    {
        errorSalida = "Error en '" + rutaArchivo + "' linea " + std::to_string(numeroLinea) +
                      ": nombre de pista duplicado ('" + nombre + "').";
        return false;
    }

    int longitud = 0;
    if (!parsearEnteroSeguro(textoLongitud, longitud) || !Pista::esLongitudValida(longitud))
    {
        errorSalida = "Error en '" + rutaArchivo + "' linea " + std::to_string(numeroLinea) +
                      ": longitud debe ser multiplo de 100 entre 1000 y 3200.";
        return false;
    }

    nombresVistos.insert(nombre);
    salidaPistas.emplace_back(nombre, longitud);
}

if (salidaPistas.empty())
{
    errorSalida = "Error en '" + rutaArchivo + "': debe contener al menos una pista.";
    return false;
}

return true;
}

ResultadoCarga CargadorArchivos::cargarEnParalelo(
    const std::string& rutaCorredoras,
    const std::string& rutaPistas
) {
    ResultadoCarga resultado;

bool okCorredoras = false;
bool okPistas = false;
std::string errorCorredoras;
std::string errorPistas;

std::thread hiloCorredoras([&] () {

    okCorredoras = cargarCorredoras(rutaCorredoras, resultado.corredoras, errorCorredoras);
    });

std::thread hiloPistas([&] () {

    okPistas = cargarPistas(rutaPistas, resultado.pistas, errorPistas);
    });

//Espera de hilos para decidir que hacer (error o resultados)
if (hiloCorredoras.joinable())
{
    hiloCorredoras.join();
}
if (hiloPistas.joinable())
{
    hiloPistas.join();
}

resultado.ok = okCorredoras && okPistas;
if (!resultado.ok)
{
    if (!errorCorredoras.empty() && !errorPistas.empty())
    {
        resultado.mensajeError = errorCorredoras + "\n" + errorPistas;
    }
    else if (!errorCorredoras.empty())
    {
        resultado.mensajeError = errorCorredoras;
    }
    else
    {
        resultado.mensajeError = errorPistas;
    }
    resultado.corredoras.clear();
    resultado.pistas.clear();
}

return resultado;
}