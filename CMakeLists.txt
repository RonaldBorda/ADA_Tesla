cmake_minimum_required(VERSION 3.14)
project(MiProyectoFTXUI)

set(CMAKE_CXX_STANDARD 17)

add_subdirectory(FTXUI)

add_executable(app 
    main.cpp 
    diagnostico/diagnostico.cpp 
    bateria/bateria.cpp    
)

target_link_libraries(app
    PRIVATE
    ftxui::screen
    ftxui::dom
    ftxui::component
)
