// Incluye la declaración de la clase OsciladorArmonico.
#include "fisica/modelos/oscilador_armonico.hpp"

// Biblioteca matemática: permite utilizar std::isfinite().
#include <cmath>

// Biblioteca de excepciones: permite utilizar std::invalid_argument.
#include <stdexcept>

namespace fisica
{

// Implementación del constructor de la clase OsciladorArmonico.
// La firma pública usa dos `double`; distinguirlos mediante tipos fuertes requiere
// cambiar también la declaración del constructor en el encabezado.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
OsciladorArmonico::OsciladorArmonico(double masa_kg, double rigidez_n_m)

    // Lista de inicialización de los atributos privados.
    // Asigna los parámetros recibidos a los atributos del objeto.
    : masa_kg_(masa_kg), rigidez_n_m_(rigidez_n_m)
{
    // Comprueba que la masa y la constante elástica sean
    // valores numéricos finitos y estrictamente positivos.
    if (!std::isfinite(masa_kg_) || masa_kg_ <= 0.0 || !std::isfinite(rigidez_n_m_) ||
        rigidez_n_m_ <= 0.0)
    {
        // Lanza una excepción si alguno de los parámetros no es válido,
        // impidiendo que se construya un oscilador con dichos valores.
        throw std::invalid_argument("La masa y la rigidez deben ser finitas y positivas.");
    }
}

// Implementación del método que calcula la aceleración instantánea.
// Se aplica la segunda ley de Newton junto con la ley de Hooke.
// const indica que el método no modifica los atributos ordinarios del objeto.
double OsciladorArmonico::aceleracion(Estado1D estado) const
{
    // Calcula y devuelve la aceleración: a = -(k/m)*x.
    return -(rigidez_n_m_ / masa_kg_) * estado.posicion_m;
}

// Implementación del método que calcula la energía mecánica total.
double OsciladorArmonico::energia(Estado1D estado) const
{
    // Energía cinética (1/2)*m*v² + energía potencial elástica (1/2)*k*x².
    return 0.5 * masa_kg_ * estado.velocidad_m_s * estado.velocidad_m_s +
           0.5 * rigidez_n_m_ * estado.posicion_m * estado.posicion_m;
}

} // namespace fisica
