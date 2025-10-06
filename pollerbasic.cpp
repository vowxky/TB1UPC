#pragma once
#include "pch.h"
#include<iostream>
#include<conio.h>
#include<windows.h>
#include"level1.h"
#include"level2.h"

using namespace std;

void Menu();
void Instrucciones();
void Creditos();
void Jugar();

void Menu() {
    Beep(750, 300);
    system("color 70");
    int opcion = 0;
    do {
        system("cls");
        cout << " " << endl;
        cout << " " << endl;
        cout << " " << endl;
        cout << " " << endl;
        cout << "                     #####   ##   ##   ####    #######           ##   ##    ##     ######   ##   ## " << endl;
        cout << "                    ##   ##  ##   ##    ##     #   ##            ### ###   ####    # ## #   ##   ## " << endl;
        cout << "                    ##   ##  ##   ##    ##        ##             #######  ##  ##     ##     ##   ##" << endl;
        cout << "                    ##   ##  ##   ##    ##       ##              #######  ##  ##     ##     #######" << endl;
        cout << "                    ##   ##  ##   ##    ##      ##               ## # ##  ######     ##     ##   ##" << endl;
        cout << "                    ##  ###  ##   ##    ##     ##    #           ##   ##  ##  ##     ##     ##   ##" << endl;
        cout << "                    #####    #####    ####    #######            ##   ##  ##  ##    ####    ##   ##" << endl;
        cout << "                       ###" << endl;
        cout << "        " << endl;
        cout << "        " << endl;
        cout << "                                                       1. Jugar\n";
        cout << "        " << endl;
        cout << "                                                       2. Instrucciones\n";
        cout << "        " << endl;
        cout << "                                                       3. Creditos\n";
        cout << "        " << endl;
        cout << "                                                       4. Salir\n";
        cout << "        " << endl;
        cout << "Selecciona una opcion: ";

        cin >> opcion;

        switch (opcion) {
        case 1:
            Jugar();
            break;
        case 2:
            Instrucciones();
            break;
        case 3:
            Creditos();
            break;
        case 4:
            cout << "Saliendo del juego...\n";
            Sleep(800);
            break;
        default:
            cout << "Opcion invalida, intente de nuevo.\n";
            Sleep(800);
            break;
        }
        Beep(750, 300);
    } while (opcion != 4);
}

void Instrucciones() {
    Beep(750, 300);
    system("cls");
    cout << "  " << endl;
    cout << "  " << endl;
    cout << "  " << endl;
    cout << "  ####    ##   ##   #####   ######   ######   ##   ##    ####     ####    ####     #####   ##   ##  #######   #####    " << endl;
    cout << "   ##     ###  ##  ##   ##  # ## #    ##  ##  ##   ##   ##  ##   ##  ##    ##     ##   ##  ###  ##   ##   #  ##   ##   " << endl;
    cout << "   ##     #### ##  #          ##      ##  ##  ##   ##  ##       ##         ##     ##   ##  #### ##   ## #    #         " << endl;
    cout << "   ##     ## ####   #####     ##      #####   ##   ##  ##       ##         ##     ##   ##  ## ####   ####     #####    " << endl;
    cout << "   ##     ##  ###       ##    ##      ## ##   ##   ##  ##       ##         ##     ##   ##  ##  ###   ## #         ##   " << endl;
    cout << "   ##     ##   ##  ##   ##    ##      ##  ##  ##   ##   ##  ##   ##  ##    ##     ##   ##  ##   ##   ##   #  ##   ##   " << endl;
    cout << "  ####    ##   ##   #####    ####    #### ##   #####     ####     ####    ####     #####   ##   ##  #######   #####    " << endl;
    cout << "  " << endl;
    cout << "  " << endl;
    cout << "                              -> Usa w/a/s/d para mover al personaje principal.\n";
    cout << "                              -> Evita que los enemigos te alcanzen\n";
    cout << "                              -> Apreta la tecla enter para recoger cada (S).\n";
    cout << "                              -> Tendras aliados a favor presiona la tecla Q para usarlos cuando pases sobre ellos (A).\n";
    cout << "                              -> Responde las preguntas.\n";
    cout << "                              -> LLega a 3 llaves y pasa al siguiente level\n";

    //completar
    _getch();
}

void Creditos() {
    Beep(750, 300);
    system("cls");
    cout << " " << endl;
    cout << " " << endl;
    cout << " " << endl;
    cout << " " << endl;
    cout << "                               ####   ######   #######  #####     ####    ######    #####    #####          " << endl;
    cout << "                              ##  ##   ##  ##   ##   #   ## ##     ##     # ## #   ##   ##  ##   ##         " << endl;
    cout << "                             ##        ##  ##   ## #     ##  ##    ##       ##     ##   ##  #               " << endl;
    cout << "                             ##        #####    ####     ##  ##    ##       ##     ##   ##   #####          " << endl;
    cout << "                             ##        ## ##    ## #     ##  ##    ##       ##     ##   ##       ##         " << endl;
    cout << "                              ##  ##   ##  ##   ##   #   ## ##     ##       ##     ##   ##  ##   ##         " << endl;
    cout << "                               ####   #### ##  #######  #####     ####     ####     #####    #####          " << endl;
    cout << " " << endl;
    cout << " " << endl;
    cout << " " << endl;
    cout << "                                           Roller Neisser Bances Chinchay" << endl;
    cout << " " << endl;
    cout << "                                           Sebastian Gonzalo Davila Fuentes Castro" << endl;
    cout << " " << endl;
    cout << "                                           Justin Michael Quiroz Cubas" << endl;
    _getch();
}

void Jugar() {
    configurar_codigo_pagina();
    Juego juego;
    iniciar_consola(juego.cols(), juego.rows());
    juego.iniciar();
    juego.bucle();
}

int main() {
    Menu(); 
    return 0;

}
