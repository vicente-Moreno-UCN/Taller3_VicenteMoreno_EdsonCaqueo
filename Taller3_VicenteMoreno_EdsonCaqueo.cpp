// ============================================================================
// Proyecto : Aura Derby - Taller N°3 (Estructura de Datos)
// Autores  : Vicente Moreno, Edson Caqueo
// Curso    : Estructura de Datos - UCN (II-2026)
// ============================================================================

#include "ConsolaApp.h"
#include <iostream>

namespace {
    void imprimirFirmaAutor() {
        std::cout << "=========================================\n";
        std::cout << "Autores: Vicente Moreno & Edson Caqueo\n";
        std::cout << "Taller N°3 - Estructura de Datos (UCN)\n";
        std::cout << "=========================================\n\n";
    }
} // namespace

int main() {
    imprimirFirmaAutor();
    ConsolaApp app("corredoras.csv", "pistas.txt");
    return app.ejecutar();
}