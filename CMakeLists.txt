cmake_minimum_required(VERSION 3.10)
project(algebra_linear C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(algebra_linear
        main.c
        matriz.c
        matriz.h
        arquivos.c
        arquivos.h
        algebra.c
        algebra.h
)

# necessario por causa do sqrt() usado em algebra.c (calculo de autovalores)
target_link_libraries(algebra_linear m)
