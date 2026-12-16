cmake_minimum_required(VERSION 3.16)
project(proyectoAlg2 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED IMPORTED_TARGET gtk+-3.0)

add_executable(proyectoAlg2
    main.cpp
    ui/ui.cpp
    union_find/union_find.cpp
    programacion_dinamica/programacion_dinamica.cpp
    dijkstra/dijkstra.cpp
)
target_link_libraries(proyectoAlg2 PRIVATE PkgConfig::GTK3)
