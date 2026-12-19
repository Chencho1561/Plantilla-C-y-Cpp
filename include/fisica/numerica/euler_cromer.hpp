#pragma once // Evita la inclusión múltiple de este archivo de cabecera.

// Incluye la estructura Estado1D, que almacena la posición y la velocidad.
#include "fisica/estado.hpp"

namespace fisica
{

// Plantilla que permite utilizar diferentes funciones de aceleración
// sin depender de un modelo físico concreto.
template <typename CalcularAceleracion>

// Función que realiza un paso de integración numérica
// mediante el método de Euler-Cromer.
//
// Parámetros:
//   estado:      estado cinemático actual de la partícula.
//   dt_s:        intervalo temporal positivo en segundos.
//   aceleracion: función que calcula la aceleración a partir del estado.
//
// Devuelve:
//   Estado1D actualizado después de transcurrir el intervalo dt_s.
Estado1D paso_euler_cromer(Estado1D estado, double dt_s, CalcularAceleracion aceleracion)
{
    // Actualiza la velocidad utilizando la aceleración del estado actual.
    // v_nuevo = v_actual + a_actual * dt
    estado.velocidad_m_s += dt_s * aceleracion(estado);

    // Actualiza la posición utilizando la velocidad recién calculada.
    // x_nuevo = x_actual + v_nuevo * dt
    estado.posicion_m += dt_s * estado.velocidad_m_s;

    // Devuelve el nuevo estado cinemático de la partícula.
    return estado;
}

} // namespace fisica
