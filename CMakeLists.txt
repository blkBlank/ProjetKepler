cmake_minimum_required(VERSION 3.31)
project(VraiProjetCIR1Groupe2 C)

set(CMAKE_C_STANDARD 11)

add_executable(VraiProjetCIR1Groupe2
        main.c
        physique.c
        physique.h
        planete.c
        planete.h
        trajectoire.c
        trajectoire.h
        vecteur.c
        vecteur.h
        json.c
        json.h
        point.h
        energie.c
        energie.h
)

target_link_libraries(VraiProjetCIR1Groupe2 m)
