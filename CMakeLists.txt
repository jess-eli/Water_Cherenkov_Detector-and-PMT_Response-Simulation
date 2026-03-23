# Mínimo requerido para compilar
cmake_minimum_required(VERSION 3.16...3.27)

# Nombre del proyecto
project(WcdLAGO)

# Encontrar Geant4
find_package(Geant4 REQUIRED ui_all vis_all)
include(${Geant4_USE_FILE})

# Incluir directorios
include_directories(${PROJECT_SOURCE_DIR}/include)

# Archivos fuente y headers
file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)
file(GLOB headers ${PROJECT_SOURCE_DIR}/include/*.hh)

# Archivos de macros
file(GLOB MACRO_FILES ${PROJECT_SOURCE_DIR}/macros/*.mac)

# Copiar macros al directorio de compilación
foreach(_macro ${MACRO_FILES})
  configure_file(${_macro} ${CMAKE_CURRENT_BINARY_DIR}/ COPYONLY)
endforeach()

# -------------------------------------------------------------
# Buscar ROOT manualmente usando root-config (
# -------------------------------------------------------------
execute_process(COMMAND root-config --cflags OUTPUT_VARIABLE ROOT_CFLAGS OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(COMMAND root-config --libs OUTPUT_VARIABLE ROOT_LIBS OUTPUT_STRIP_TRAILING_WHITESPACE)
separate_arguments(ROOT_CFLAGS)
separate_arguments(ROOT_LIBS)

# Crear ejecutable
add_executable(sim sim.cc ${sources} ${headers})

# Agregar opciones y bibliotecas
target_compile_options(sim PRIVATE ${ROOT_CFLAGS})
target_include_directories(sim PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(sim PRIVATE ${Geant4_LIBRARIES} ${ROOT_LIBS})

# Crear un target personalizado (
add_custom_target(WcdLAGO DEPENDS sim)

