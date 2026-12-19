#pragma once

#include "fisica/estado.hpp"

#include <iosfwd>

namespace salida
{
void escribir_encabezado_csv(std::ostream& flujo);
void escribir_muestra_csv(std::ostream& flujo, double tiempo_s, fisica::Estado1D estado,
                          double energia_j);
} // namespace salida
