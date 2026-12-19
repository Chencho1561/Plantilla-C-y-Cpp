// Incluye el modelo físico del oscilador armónico.
#include "fisica/modelos/oscilador_armonico.hpp"

// Incluye el método de integración numérica de Euler-Cromer.
#include "fisica/numerica/euler_cromer.hpp"

// Bibliotecas estándar.
#include <cmath>    // Funciones matemáticas: cos, sin y abs.
#include <iostream> // Salida de mensajes de error mediante std::cerr.

int main()
{
    // ---------------------------------------------------------
    // CONFIGURACIÓN DEL SISTEMA FÍSICO
    // ---------------------------------------------------------

    // Crea un oscilador de masa 2 kg y rigidez 8 N/m.
    const fisica::OsciladorArmonico oscilador{2.0, 8.0};

    // Establece las condiciones iniciales de la partícula.
    // Posición inicial: 1 m.
    // Velocidad inicial: 0 m/s.
    const fisica::Estado1D inicial{1.0, 0.0};

    // Función lambda que conecta el modelo físico con el integrador.
    // Captura el oscilador por referencia y devuelve la aceleración
    // correspondiente al estado cinemático recibido.
    const auto aceleracion = [&oscilador](fisica::Estado1D estado)
    { return oscilador.aceleracion(estado); };

    // ---------------------------------------------------------
    // PRUEBA 1: VERIFICACIÓN DEL MODELO FÍSICO
    // ---------------------------------------------------------

    // Comprueba que la aceleración y la energía iniciales
    // coincidan con los valores teóricos esperados.
    //
    // Aceleración inicial: a = -k*x/m = -4 m/s².
    // Energía inicial: E = (1/2)*k*x² = 4 J.
    if (aceleracion(inicial) != -4.0 || oscilador.energia(inicial) != 4.0)
    {
        // Si alguno de los resultados es incorrecto,
        // muestra un mensaje de error y finaliza la prueba.
        std::cerr << "La aceleración o energía inicial no coincide con el modelo.\n";
        return 1;
    }

    // ---------------------------------------------------------
    // CÁLCULO DE LA SOLUCIÓN ANALÍTICA
    // ---------------------------------------------------------

    // Para estos parámetros, la frecuencia angular es:
    // omega = sqrt(k/m) = 2 rad/s.
    //
    // Las soluciones analíticas son:
    // x(t) = cos(2t).
    // v(t) = -2 sen(2t).

    // Tiempo final hasta el que se integrará el sistema.
    constexpr double tiempo_s = 1.0;

    // Calcula la posición exacta en el instante final.
    const double posicion_exacta_m = std::cos(2.0 * tiempo_s);

    // Calcula la velocidad exacta en el instante final.
    const double velocidad_exacta_m_s = -2.0 * std::sin(2.0 * tiempo_s);

    // ---------------------------------------------------------
    // FUNCIÓN DE INTEGRACIÓN NUMÉRICA
    // ---------------------------------------------------------

    // Función lambda que realiza una simulación completa.
    // Recibe el número de pasos de integración.
    // [&] permite capturar por referencia las variables externas utilizadas.
    const auto integrar = [&](int pasos)
    {
        // Crea una copia modificable del estado inicial.
        // Cada llamada comienza desde las mismas condiciones iniciales.
        auto estado = inicial;

        // Calcula el tamaño del paso temporal.
        const double dt_s = tiempo_s / pasos;

        // Integra las ecuaciones de movimiento mediante Euler-Cromer.
        for (int paso = 0; paso < pasos; ++paso)
        {
            estado = fisica::paso_euler_cromer(estado, dt_s, aceleracion);
        }

        // Devuelve el estado cinemático alcanzado en el instante final.
        return estado;
    };

    // ---------------------------------------------------------
    // PRUEBA 2: CONVERGENCIA DEL MÉTODO NUMÉRICO
    // ---------------------------------------------------------

    // Realiza una integración con 50 pasos (menor resolución temporal).
    const auto paso_grueso = integrar(50);

    // Realiza una integración con 100 pasos (mayor resolución temporal).
    const auto paso_fino = integrar(100);

    // Calcula el error absoluto de posición con 50 pasos.
    const double error_grueso_m = std::abs(paso_grueso.posicion_m - posicion_exacta_m);

    // Calcula el error absoluto de posición con 100 pasos.
    const double error_fino_m = std::abs(paso_fino.posicion_m - posicion_exacta_m);

    // Calcula el error absoluto de velocidad con 100 pasos.
    const double error_velocidad_m_s = std::abs(paso_fino.velocidad_m_s - velocidad_exacta_m_s);

    // Comprueba simultáneamente tres condiciones:
    //
    // 1. El error fino debe ser inferior al 60 % del error grueso.
    // 2. El error fino de posición debe ser inferior a 0.01 m.
    // 3. El error fino de velocidad debe ser inferior a 0.01 m/s.
    //
    // Si alguna condición no se cumple, la prueba falla.
    if (!(error_fino_m < 0.6 * error_grueso_m && error_fino_m < 0.01 && error_velocidad_m_s < 0.01))
    {
        std::cerr << "La trayectoria no se aproxima a la solución analítica.\n";
        return 1;
    }

    // Todas las comprobaciones se han superado correctamente.
    return 0;
}
