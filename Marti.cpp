// Marti.cpp - Menu, instruccions i bucle principal
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>

#include "Joel.h"
#include "Marti.h"

using namespace std;

void mostrarMenu() {
    cout << "\n";
    cout << "==============================" << endl;
    cout << "       JOC 3 EN RATLLA" << endl;
    cout << "==============================" << endl;
    cout << "\n1. Un jugador contra ordinador" << endl;
    cout << "2. Dos jugadors" << endl;
    cout << "3. Instruccions" << endl;
    cout << "0. Sortir" << endl;
    cout << "\nEscull una opcio: ";
}

int llegirOpcio(int min, int max) {
    int opcio;

    while (true) {
        cin >> opcio;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Has d'introduir un numero: ";
        }
        else if (opcio < min || opcio > max) {
            cout << "Opcio incorrecta. Torna-ho a provar: ";
        }
        else {
            return opcio;
        }
    }
}

void mostrarInstruccions() {
    cout << "\n========= INSTRUCCIONS =========" << endl;
    cout << "\nL'objectiu es aconseguir tres fitxes iguals en ratlla." << endl;
    cout << "\nNormes del joc:" << endl;
    cout << "- El tauler te 9 caselles." << endl;
    cout << "- El jugador X comenca la partida." << endl;
    cout << "- Els jugadors s'alternen els torns." << endl;
    cout << "- No es poden repetir caselles ocupades." << endl;
    cout << "- Guanya qui aconsegueix 3 fitxes en linia." << endl;
    cout << "- Si no queden caselles i ningu guanya, hi ha empat." << endl;
    cout << "\nModes de joc:" << endl;
    cout << "1. Jugar contra l'ordinador." << endl;
    cout << "2. Jugar contra un altre jugador." << endl;
    cout << "\n=================================" << endl;
}

void esperarEnter() {
    cout << "\nPrem Enter per continuar...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// Bucle principal del programa
void executarJoc() {
    srand(static_cast<unsigned int>(time(0)));

    Marcador marcador = { 0, 0, 0 };
    int opcio;

    do {
        mostrarMenu();
        opcio = llegirOpcio(0, 3);

        switch (opcio) {
        case 1:
            jugarPartida(1, marcador);
            break;
        case 2:
            jugarPartida(2, marcador);
            break;
        case 3:
            mostrarInstruccions();
            esperarEnter();
            break;
        case 0:
            cout << "\nSortint del joc..." << endl;
            break;
        }
    } while (opcio != 0);

    cout << "\nMarcador final:" << endl;
    mostrarMarcador(marcador);
    cout << "\nGracies per jugar!" << endl;
}
