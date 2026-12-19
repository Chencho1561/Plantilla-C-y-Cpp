#include "csv.hpp"

#include <iomanip>
#include <limits>
#include <locale>
#include <ostream>

namespace salida
{
void escribir_encabezado_csv(std::ostream& flujo)
{
    flujo.imbue(std::locale::classic());
    flujo << std::setprecision(std::numeric_limits<double>::max_digits10);
    flujo << "tiempo_s,posicion_m,velocidad_m_s,energia_j\n";
}

void escribir_muestra_csv(std::ostream& flujo, double tiempo_s, fisica::Estado1D estado,
                          double energia_j)
{
    flujo << tiempo_s << ',' << estado.posicion_m << ',' << estado.velocidad_m_s << ',' << energia_j
          << '\n';
}
} // namespace salida
