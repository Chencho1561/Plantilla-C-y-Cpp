# Plantilla sencilla de física en C++

Copia esta carpeta con sus cuatro archivos, ponle el nombre de tu proyecto y abre una terminal dentro. Para un cálculo rápido, basta con copiar `main.cpp`. El ejemplo usa C++17 y la biblioteca estándar.

## Qué hace cada archivo

| Archivo | Para qué sirve |
| --- | --- |
| [`main.cpp`](main.cpp) | Contiene los parámetros, el estado, las ecuaciones, el bucle de simulación y la salida CSV. Es el archivo que editarás para cada problema. |
| [`CMakeLists.txt`](CMakeLists.txt) | Permite compilar con CMake. Define el ejecutable `simulacion` y el estándar C++17. Si divides el código en varios `.cpp`, añádelos a `add_executable`. |
| [`.gitignore`](.gitignore) | Excluye del repositorio los binarios, los resultados guardados en `out/` y la carpeta de compilación `build/`. |
| [`README.md`](README.md) | Explica cómo compilar y adaptar el ejemplo. Úsalo para apuntar las ecuaciones, las unidades y cómo reproducir cada simulación. |

## Compilar y ejecutar

En Windows con `g++` disponible en PowerShell:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o simulacion.exe
.\simulacion.exe oscilador.csv
```

En macOS o Linux, con Clang o GCC disponible como `c++`:

```bash
c++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o simulacion
./simulacion oscilador.csv
```

Si usas CMake, configura y compila desde esta misma carpeta. El comando usa el generador que tengas configurado. Si trabajas con MinGW y Ninja en Windows, puedes añadir `-G Ninja -DCMAKE_CXX_COMPILER=g++` al configurar por primera vez.

```sh
cmake -S . -B build
cmake --build build --config Release
```

Encontrarás `simulacion` o `simulacion.exe` en `build/`, o en `build/Release/` con un generador multiconfiguración. `build/` se genera localmente. Para guardar varios resultados, crea `out/` y pasa una ruta como `out/oscilador.csv` al ejecutable.

Sin argumentos, el programa escribe el CSV en la consola. Con una ruta, escribe en ese archivo y reemplaza su contenido si ya existe. Importa los datos usando coma como separador de columnas y punto como separador decimal.

## El ejemplo del muelle

Una masa de 1 kg unida a un muelle de rigidez 4 N/m parte en reposo a 1 m del equilibrio. `aceleracion` aplica la ley de Hooke, `a = -kx/m`, y `energia` suma la energía cinética y la elástica. El método de Euler-Cromer actualiza la velocidad y después usa esa velocidad para actualizar la posición. La simulación produce 1001 muestras desde 0 hasta 10 s con un paso de 0,01 s.

Para comprobar el resultado, grafica `posicion_m` frente a `tiempo_s` y compárala con `x(t) = cos(2t)` en metros. Prueba también con `dt_s = 0.005` y `pasos = 2000` para reducir el paso y conservar los 10 s de simulación.

## Adaptarlo a otro problema

1. Define las constantes y las unidades al principio de `main.cpp`. En `Estado`, guarda las variables que evolucionan y fija sus valores iniciales en `simular`.
2. Escribe las ecuaciones del sistema en `aceleracion` y ajusta el paso y la duración. Si cambias de método numérico, modifica la actualización dentro del bucle.
3. Ajusta las magnitudes de salida. Por cada columna que cambies, actualiza tanto el encabezado como la fila de datos. Comprueba el resultado frente a un caso que puedas calcular a mano.

Para simular una caída libre, toma la altura positiva hacia arriba, devuelve `-9.81` en `aceleracion` y cambia el estado inicial a `Estado{20.0, 0.0}`. Usa `dt_s = 0.01` y `pasos = 100` para estudiar el primer segundo. Cambia la energía elástica por `masa_kg * 9.81 * estado.posicion_m`, que es la energía potencial gravitatoria respecto al suelo. Compara los resultados a 1 s con los valores analíticos de altura (15,095 m) y velocidad (−9,81 m/s).

Para un cálculo directo, como obtener el periodo del muelle con `T = 2π√(m/k)`, puedes quedarte con un `main` que evalúe la fórmula y muestre el resultado. Compílalo con el mismo comando de C++.
