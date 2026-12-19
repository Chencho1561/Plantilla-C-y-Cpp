// Incluye el modelo físico del oscilador armónico.
#include "fisica/modelos/oscilador_armonico.hpp"

// Incluye el método de integración numérica de Euler-Cromer.
#include "fisica/numerica/euler_cromer.hpp"

// Incluye las funciones encargadas de escribir los resultados en formato CSV.
#include "salida/csv.hpp"

// Bibliotecas estándar de C++.
#include <fstream>  // Lectura y escritura de archivos.
#include <iostream> // Entrada y salida por consola.

// Función principal: punto de entrada del programa.
//
// argc: número de argumentos recibidos desde la terminal.
// argv: array de cadenas que contiene dichos argumentos.
int main(int argc, char* argv[])
{
    // Comprueba que no se hayan proporcionado demasiados argumentos.
    // El programa admite un nombre de archivo opcional.
    if (argc > 2)
    {
        // Muestra un mensaje de error indicando cómo utilizar el programa.
        std::cerr << "Uso: mi_programa [archivo.csv]\n";

        return 1; // Finaliza el programa indicando un error.
    }

    // Crea un objeto encargado de escribir en un archivo.
    std::ofstream archivo;

    // Si se proporciona un argumento adicional, se utiliza
    // como nombre o ruta del archivo de salida.
    if (argc == 2)
    {
        archivo.open(argv[1]);

        // Comprueba si el archivo se ha abierto correctamente.
        if (!archivo)
        {
            std::cerr << "No se pudo abrir el archivo de salida: " << argv[1] << '\n';

            return 1;
        }
    }

    // Selecciona el destino de los resultados:
    // - Si existe un archivo abierto, escribe en él.
    // - En caso contrario, escribe en la consola.
    std::ostream& flujo = archivo.is_open() ? archivo : std::cout;

    // ---------------------------------------------------------
    // CONFIGURACIÓN DEL MODELO FÍSICO Y DE LA SIMULACIÓN
    // ---------------------------------------------------------

    // Crea un oscilador armónico de masa 1 kg y rigidez 4 N/m.
    const fisica::OsciladorArmonico oscilador{1.0, 4.0};

    // Tamaño del paso temporal en segundos.
    constexpr double dt_s = 0.01;

    // Número total de pasos de integración.
    constexpr int pasos = 1000;

    // Condiciones iniciales:
    // posición inicial = 1 m.
    // velocidad inicial = 0 m/s.
    fisica::Estado1D estado{1.0, 0.0};

    // Función lambda que conecta el modelo físico con el integrador.
    // Captura el oscilador por referencia y recibe el estado actual.
    // El compilador deduce automáticamente el tipo mediante auto.
    const auto aceleracion = [&oscilador](fisica::Estado1D actual)
    { return oscilador.aceleracion(actual); };

    // ---------------------------------------------------------
    // INTEGRACIÓN NUMÉRICA Y ESCRITURA DE RESULTADOS
    // ---------------------------------------------------------

    // Escribe los nombres de las columnas del CSV.
    salida::escribir_encabezado_csv(flujo);

    // Registra las condiciones iniciales en t = 0 s.
    salida::escribir_muestra_csv(flujo, 0.0, estado, oscilador.energia(estado));

    // Bucle que realiza los 1000 pasos de integración numérica.
    for (int paso = 1; paso <= pasos; ++paso)
    {
        // Calcula el nuevo estado mediante Euler-Cromer.
        estado = fisica::paso_euler_cromer(estado, dt_s, aceleracion);

        // Escribe el tiempo, el estado actualizado y su energía.
        salida::escribir_muestra_csv(flujo, paso * dt_s, estado, oscilador.energia(estado));
    }

    // ---------------------------------------------------------
    // FINALIZACIÓN Y COMPROBACIÓN DE ERRORES
    // ---------------------------------------------------------

    // Si se está escribiendo en un archivo, lo cierra.
    if (archivo.is_open())
    {
        archivo.close();
    }
    else
    {
        // Si se está escribiendo en la consola, fuerza la salida
        // de los datos que permanezcan en el búfer.
        flujo.flush();
    }

    // Comprueba si se ha producido algún error durante la escritura.
    if (!flujo)
    {
        std::cerr << "No se pudo completar la escritura del CSV.\n";

        return 1;
    }

    // Finaliza el programa indicando que se ha ejecutado correctamente.
    return 0;
}
