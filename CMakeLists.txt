cmake_minimum_required(VERSION 3.16)
project(CuetoRacing)

set(CMAKE_CXX_STANDARD 17)

# ── Fuentes ──────────────────────────────────────────────────
set(SOURCES
    src/main.cpp
    src/Carro.cpp
    src/Juego.cpp
    src/EventosJuego.cpp
    src/JuegoActu.cpp
    src/JuegoRender.cpp
)

include_directories(include)

add_executable(CuetoRacing ${SOURCES})

# ── SFML ─────────────────────────────────────────────────────
find_package(SFML 2.5 COMPONENTS graphics window system audio QUIET)

if(SFML_FOUND)
    target_link_libraries(CuetoRacing sfml-graphics sfml-window sfml-system sfml-audio)
else()
    set(SFML_DIR "${CMAKE_SOURCE_DIR}/SFML-2.6/lib/cmake/SFML")
    find_package(SFML 2.5 COMPONENTS graphics window system audio REQUIRED)
    target_link_libraries(CuetoRacing sfml-graphics sfml-window sfml-system sfml-audio)
endif()
