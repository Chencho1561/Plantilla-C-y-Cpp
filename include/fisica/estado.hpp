#pragma once // Evita que este archivo de cabecera se incluya más de una vez
             // durante la compilación de una misma unidad de traducción.

// Espacio de nombres que agrupa los elementos relacionados con la física
// y evita conflictos de nombres con otras partes del programa.
namespace fisica
{

// Estructura que representa el estado cinemático de una partícula
// en una dimensión (1D) en un instante determinado.
struct Estado1D
{
    double posicion_m;    // Posición de la partícula en metros (m).
    double velocidad_m_s; // Velocidad de la partícula en metros por segundo (m/s).
};

} // namespace fisica
