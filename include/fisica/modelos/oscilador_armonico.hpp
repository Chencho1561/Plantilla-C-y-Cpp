#pragma once // Evita la inclusión múltiple de este archivo de cabecera.

// Incluye la definición de la estructura Estado1D,
// necesaria para representar la posición y la velocidad.
#include "fisica/estado.hpp"

// Espacio de nombres que agrupa los elementos relacionados con la física.
namespace fisica
{

// Clase que representa un oscilador armónico simple unidimensional.
class OsciladorArmonico
{
  public:
    // Interfaz pública: elementos accesibles desde fuera de la clase.

    // Constructor: inicializa el oscilador con su masa (kg)
    // y la constante elástica del muelle (N/m).
    OsciladorArmonico(double masa_kg, double rigidez_n_m);

    // Calcula la aceleración de la partícula (m/s²)
    // a partir de su estado cinemático: a = -k*x/m.
    // const indica que el método no modifica los atributos
    // ordinarios del objeto.
    double aceleracion(Estado1D estado) const;

    // Calcula la energía mecánica total del oscilador (J):
    // E = (1/2)*m*v² + (1/2)*k*x².
    double energia(Estado1D estado) const;

  private:
    // Atributos privados: no son directamente accesibles
    // desde fuera de la clase.

    double masa_kg_;     // Masa de la partícula (kg).
    double rigidez_n_m_; // Constante elástica del muelle (N/m).
};

} // namespace fisica
