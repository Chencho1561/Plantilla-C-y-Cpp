# Plantilla programa C/C++

Para empezar un proyecto nuevo o hacer un cálculo rápido, copia la carpeta [`plantilla-fisica/`](plantilla-fisica/) a otra ubicación y abre su [guía](plantilla-fisica/README.md). La versión sencilla reúne el ejemplo del muelle en un solo `main.cpp` que puedes compilar directamente con un compilador C++17. Esta guía describe la versión modular de la raíz, con el modelo, el integrador, la exportación y la prueba en archivos separados.

Plantilla para programas de física y simulación numérica. El ejemplo calcula el movimiento de una masa unida a un muelle y genera una tabla CSV con la trayectoria y la energía. El código está en C++, usa unidades del Sistema Internacional y se compila con CMake, Ninja y Clang. CMake también está preparado para incorporar fuentes en C17.

## Estructura de la plantilla

| Ruta | Función |
| --- | --- |
| [`include/fisica/`](include/fisica/) | Interfaz compartida por la aplicación y las pruebas. Aquí van las cabeceras reutilizables. |
| [`include/fisica/estado.hpp`](include/fisica/estado.hpp) | Representa el estado de una partícula en una dimensión mediante su posición y velocidad. |
| [`include/fisica/modelos/oscilador_armonico.hpp`](include/fisica/modelos/oscilador_armonico.hpp) | Declara el modelo del muelle, sus parámetros y las funciones de aceleración y energía. |
| [`src/modelos/oscilador_armonico.cpp`](src/modelos/oscilador_armonico.cpp) | Valida la masa y la rigidez e implementa las fórmulas del modelo. |
| [`include/fisica/numerica/euler_cromer.hpp`](include/fisica/numerica/euler_cromer.hpp) | Implementa un paso de Euler-Cromer. Recibe una función de aceleración, de modo que el mismo método se puede usar con otro modelo unidimensional. |
| [`src/main.cpp`](src/main.cpp) | Define el experimento, conecta el modelo con el integrador, recorre los pasos de tiempo y envía los resultados a la salida. |
| [`src/salida/csv.hpp`](src/salida/csv.hpp) | Declara las funciones para escribir el encabezado y una fila del CSV. |
| [`src/salida/csv.cpp`](src/salida/csv.cpp) | Implementa la salida CSV con comas, punto decimal y precisión suficiente para recuperar los valores originales. |
| [`tests/oscilador_armonico.cpp`](tests/oscilador_armonico.cpp) | Verifica la aceleración y la energía iniciales y compara la trayectoria simulada con la solución analítica. |
| [`CMakeLists.txt`](CMakeLists.txt) | Define el proyecto `PlantillaProgramaCCpp`, la biblioteca estática `fisica`, el ejecutable `mi_programa` y la prueba de CTest. Fija C17 y C++23, y activa advertencias del compilador. |
| [`CMakePresets.json`](CMakePresets.json) | Selecciona Clang y Ninja y define las configuraciones `debug` y `release`. |
| [`.vscode/settings.json`](.vscode/settings.json) | Hace que clangd use los comandos de compilación de `build/debug/` para indexar el código y mostrar diagnósticos. |
| [`.vscode/launch.json`](.vscode/launch.json) | Define «Depurar Plantilla programa C/C++» con CodeLLDB. Abre el ejecutable de depuración desde la raíz y selecciona la ruta con `.exe` en Windows. |
| [`.editorconfig`](.editorconfig) | Fija UTF-8, los saltos de línea y la indentación para los editores compatibles. |
| [`.clang-format`](.clang-format) | Define el estilo del código C/C++, como la indentación y la colocación de las llaves. |
| [`.clang-tidy`](.clang-tidy) | Selecciona las comprobaciones de análisis estático. |
| [`.gitignore`](.gitignore) | Excluye del control de versiones los binarios, cachés, configuraciones locales de CMake y directorios de resultados generados. |
| [`README.md`](README.md) | Documenta la plantilla y su flujo de trabajo. |
| `build/` | CMake genera un subdirectorio por configuración. Contiene el ejecutable, `compile_commands.json` para el editor, la caché `CMakeCache.txt`, las reglas de Ninja, los objetos y los archivos internos de compilación. |
| `out/` | Lugar recomendado para los CSV generados. Los comandos de ejecución de esta guía crean la carpeta. |

La aplicación y las pruebas enlazan con la misma biblioteca `fisica`. El modelo determina la aceleración a partir del estado y el integrador usa esa aceleración para avanzar un paso. La propia aplicación decide cuánto tiempo simular y qué magnitudes exportar.

## Qué simula el ejemplo

El muelle sigue la ley de Hooke. Su aceleración es `a = −kx/m` y la energía mecánica es `E = ½mv² + ½kx²`. El ejemplo empieza a 1 m del equilibrio, en reposo, con una masa de 1 kg y una rigidez de 4 N/m. Realiza 1000 pasos de 0,01 s hasta llegar a 10 s.

Euler-Cromer actualiza primero la velocidad con la aceleración del estado actual y después usa la velocidad actualizada para mover la partícula. El CSV incluye el estado inicial y una fila por paso, con las columnas `tiempo_s`, `posicion_m`, `velocidad_m_s` y `energia_j`. Puedes representar posición frente a tiempo para ver la oscilación y energía frente a tiempo para observar el error numérico. La energía exacta del sistema sin rozamiento es constante. La energía calculada puede oscilar alrededor de ese valor. La prueba comprueba que al reducir el paso mejora la aproximación de la posición a la solución analítica.

## Compilar y ejecutar

### Windows (PowerShell)

Necesitas CMake 3.25 o posterior, Ninja y Clang con sus bibliotecas y herramientas de enlace para C y C++. La plantilla se ha usado con Clang de MSYS2 UCRT64. Asegúrate de que PowerShell localiza `cmake`, `ninja`, `clang` y `clang++` en el `PATH`. Ejecuta desde la raíz del proyecto:

```powershell
cmake --preset debug
cmake --build --preset debug
New-Item -ItemType Directory -Force out | Out-Null
.\build\debug\mi_programa.exe out\oscilador.csv
```

### macOS (Terminal)

Si todavía no tienes Xcode ni sus herramientas de línea de comandos, instala estas últimas para obtener Apple Clang y el SDK. [Documentación de Apple](https://developer.apple.com/documentation/xcode/installing-the-command-line-tools)

```bash
xcode-select --install
```

Con Homebrew puedes instalar CMake y Ninja. [CMake en Homebrew](https://formulae.brew.sh/formula/cmake) · [Ninja en Homebrew](https://formulae.brew.sh/formula/ninja)

```bash
brew install cmake ninja
cmake --preset debug
cmake --build --preset debug
mkdir -p out
./build/debug/mi_programa out/oscilador.csv
```

Ejecuta estos comandos desde la raíz del proyecto. Si vienes de Windows, lleva el código y los archivos de configuración y deja que CMake cree una carpeta `build/` local. Allí CMake guarda rutas del sistema y genera binarios para la arquitectura del Mac.

### Leer los resultados, depurar y probar

Si ejecutas `mi_programa` sin argumentos, verás el CSV en la consola. Si indicas una ruta, el programa escribe allí y reemplaza el contenido si el archivo ya existe. Importa el CSV con la coma como separador y el punto como separador decimal.

La configuración `debug` facilita la inspección de variables y los puntos de interrupción. En VS Code, abre la carpeta raíz, instala las extensiones **clangd** y **CodeLLDB**, compila `debug` y pulsa `F5` para lanzar «Depurar Plantilla programa C/C++». [Manual de CodeLLDB](https://github.com/vadimcn/codelldb/blob/master/MANUAL.md)

Ejecuta las pruebas después de compilar. Para simulaciones más largas puedes compilar también en `release`, que usa las optimizaciones habituales del compilador y genera su propio ejecutable en `build/release/`.

```bash
ctest --test-dir build/debug --output-on-failure
cmake --preset release
cmake --build --preset release
ctest --test-dir build/release --output-on-failure
```

## Adaptar la plantilla a tus programas

1. **Empieza por el sistema físico.** Para otro sistema unidimensional, como una caída con arrastre, define su aceleración en `src/modelos/` y declara su interfaz en `include/fisica/modelos/`. Registra la nueva fuente en el objetivo `fisica` de CMake. Mantén explícitas las unidades en los parámetros, el estado y las columnas de salida.
2. **Elige el método numérico.** Si el modelo cabe en `Estado1D`, puedes reutilizar el integrador del ejemplo. Para una órbita plana, define un estado bidimensional y añade el método que corresponda en `include/fisica/numerica/`. Compara distintos pasos de tiempo antes de confiar en los resultados.
3. **Monta el experimento en la aplicación.** Cambia los parámetros, la condición inicial, el paso y la duración en `src/main.cpp`. Si quieres estudiar varias condiciones iniciales, guarda un CSV distinto por ejecución. Usa los encabezados para identificar cada magnitud y su unidad.
4. **Verifica un caso conocido.** Añade a `tests/` una comparación con una solución analítica, un caso límite o una magnitud conservada. Regístrala con `add_test(...)` y usa tolerancias coherentes con las unidades y el método.
5. **Reutiliza la compilación en cada sistema.** Conserva los presets, el formato y la configuración del editor. Si cambias el nombre de `mi_programa`, actualiza también `.vscode/launch.json`. Si añades una fuente `.c`, inclúyela en el objetivo correspondiente. Para llamar a funciones de C desde C++, declara su interfaz con `extern "C"` bajo `#ifdef __cplusplus`. Los ajustes particulares de una máquina pueden ir en `CMakeUserPresets.json`. [Guía de presets de CMake](https://cmake.org/cmake/help/book/mastering-cmake/cmake/Help/guide/user-interaction/)
