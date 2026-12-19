#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>

// Parámetros del modelo y de la simulación en unidades del SI.
constexpr double masa_kg = 1.0;
constexpr double rigidez_n_m = 4.0;
constexpr double dt_s = 0.01;
constexpr int pasos = 1000;

struct Estado
{
    double posicion_m;
    double velocidad_m_s;
};

double aceleracion(Estado estado)
{
    return -(rigidez_n_m / masa_kg) * estado.posicion_m;
}

double energia(Estado estado)
{
    return 0.5 * masa_kg * estado.velocidad_m_s * estado.velocidad_m_s +
           0.5 * rigidez_n_m * estado.posicion_m * estado.posicion_m;
}

void simular(std::ostream& csv)
{
    Estado estado{1.0, 0.0};

    csv.imbue(std::locale::classic());
    csv << std::setprecision(std::numeric_limits<double>::max_digits10);
    csv << "tiempo_s,posicion_m,velocidad_m_s,energia_j\n";

    for (int paso = 0; paso <= pasos; ++paso)
    {
        if (paso > 0)
        {
            // Euler-Cromer: primero actualiza la velocidad y luego la posición.
            estado.velocidad_m_s += dt_s * aceleracion(estado);
            estado.posicion_m += dt_s * estado.velocidad_m_s;
        }

        csv << paso * dt_s << ',' << estado.posicion_m << ',' << estado.velocidad_m_s << ','
            << energia(estado) << '\n';
    }
}

int main(int argc, char* argv[])
{
    if (argc > 2)
    {
        std::cerr << "Uso: " << argv[0] << " [archivo.csv]\n";
        return 1;
    }

    std::ofstream archivo;
    if (argc == 2)
    {
        archivo.open(argv[1]);
        if (!archivo)
        {
            std::cerr << "No se pudo abrir el archivo de salida: " << argv[1] << '\n';
            return 1;
        }
    }

    std::ostream& csv = archivo.is_open() ? archivo : std::cout;
    simular(csv);
    if (archivo.is_open())
    {
        archivo.close();
    }
    else
    {
        csv.flush();
    }

    if (!csv)
    {
        std::cerr << "No se pudo completar la escritura del CSV.\n";
        return 1;
    }
    return 0;
}
