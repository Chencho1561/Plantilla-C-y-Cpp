# Establece la versión mínima de CMake necesaria para configurar el proyecto.
cmake_minimum_required(VERSION 3.25)

# Define el nombre del proyecto, su versión y los lenguajes utilizados.
# CXX es la denominación que utiliza CMake para C++.
project(PlantillaProgramaCCpp VERSION 1.0.0 LANGUAGES C CXX)

# ---------------------------------------------------------
# CONFIGURACIÓN DE LOS ESTÁNDARES DE PROGRAMACIÓN
# ---------------------------------------------------------

# Establece el estándar C17 para los archivos escritos en C.
set(CMAKE_C_STANDARD 17)

# Exige que el compilador sea compatible con el estándar C17.
set(CMAKE_C_STANDARD_REQUIRED ON)

# Desactiva las extensiones específicas del compilador para C.
set(CMAKE_C_EXTENSIONS OFF)

# Establece el estándar C++23 para los archivos escritos en C++.
set(CMAKE_CXX_STANDARD 23)

# Exige que el compilador sea compatible con el estándar C++23.
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Desactiva las extensiones específicas del compilador para C++.
set(CMAKE_CXX_EXTENSIONS OFF)

# Genera el archivo compile_commands.json con las instrucciones
# de compilación de cada archivo fuente, si el generador lo admite.
# Resulta útil para herramientas como clangd y editores de código.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------------------------------------------------------
# BIBLIOTECA DEL MODELO FÍSICO
# ---------------------------------------------------------

# Crea una biblioteca estática llamada fisica.
# Compila el archivo que implementa el oscilador armónico.
add_library(fisica STATIC src/modelos/oscilador_armonico.cpp)

# Establece include/ como directorio de búsqueda de cabeceras.
# PUBLIC permite que otros objetivos que enlacen la biblioteca
# también tengan acceso a este directorio.
target_include_directories(fisica PUBLIC include)

# ---------------------------------------------------------
# PROGRAMA EJECUTABLE
# ---------------------------------------------------------

# Define el ejecutable principal y los archivos fuente
# necesarios para construirlo.
add_executable(mi_programa src/main.cpp src/salida/csv.cpp)

# Enlaza el ejecutable con la biblioteca estática fisica.
# PRIVATE indica que esta dependencia pertenece al ejecutable
# y no se propaga como parte de su interfaz.
target_link_libraries(mi_programa PRIVATE fisica)

# ---------------------------------------------------------
# CONFIGURACIÓN DE LAS PRUEBAS AUTOMATIZADAS
# ---------------------------------------------------------

# Incorpora el módulo CTest para gestionar las pruebas del proyecto.
# También introduce la opción BUILD_TESTING.
include(CTest)

# Comprueba si está activada la construcción de las pruebas.
if(BUILD_TESTING)

    # Crea un ejecutable independiente para comprobar
    # el funcionamiento del oscilador armónico.
    add_executable(pruebas_oscilador tests/oscilador_armonico.cpp)

    # Enlaza el ejecutable de pruebas con la biblioteca fisica.
    target_link_libraries(pruebas_oscilador PRIVATE fisica)

    # Registra el ejecutable como una prueba que CTest puede ejecutar.
    add_test(NAME oscilador_armonico COMMAND pruebas_oscilador)

endif()

# ---------------------------------------------------------
# ADVERTENCIAS DEL COMPILADOR
# ---------------------------------------------------------

# Comprueba si el compilador pertenece a la familia Clang o GNU.
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")

    # Activa advertencias de compilación para la biblioteca física.
    target_compile_options(fisica PRIVATE -Wall -Wextra -Wpedantic)

    # Activa las mismas advertencias para el programa principal.
    target_compile_options(mi_programa PRIVATE -Wall -Wextra -Wpedantic)

    # Si las pruebas están habilitadas, activa también
    # las advertencias para el ejecutable de pruebas.
    if(BUILD_TESTING)
        target_compile_options(pruebas_oscilador PRIVATE -Wall -Wextra -Wpedantic)
    endif()

endif()
