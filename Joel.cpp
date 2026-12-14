#include <iostream>
#include <cstdlib>
#include <limits>

#include "Joel.h"

using namespace std;

// Inicialitza totes les caselles buides
void inicialitzarTauler(char tauler[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            tauler[i][j] = ' ';
        }
    }
}

// Dibuixa el tauler per pantalla
void dibuixarTauler(const char tauler[3][3]) {
    cout << "\n";

    for (int i = 0; i < 3; i++) {
        cout << " ";

        for (int j = 0; j < 3; j++) {
            if (tauler[i][j] == ' ') {
                cout << i * 3 + j + 1;
            }
            else {
                cout << tauler[i][j];
            }

            if (j < 2) {
                cout << " | ";
            }
        }

        cout << endl;

        if (i < 2) {
            cout << "---+---+---" << endl;
        }
    }

    cout << endl;
}

// Comprova si una posicio es lliure i valida
bool posicioValida(const char tauler[3][3], int posicio) {
    if (posicio < 1 || posicio > 9) {
        return false;
    }

    int fila = (posicio - 1) / 3;
    int columna = (posicio - 1) % 3;

    return tauler[fila][columna] == ' ';
}

// Col·loca la fitxa del jugador
void colocarFitxa(char tauler[3][3], int posicio, char torn) {
    int fila = (posicio - 1) / 3;
    int columna = (posicio - 1) % 3;

    tauler[fila][columna] = torn;
}

// Demana una jugada al jugador
int demanarJugada(const char tauler[3][3], char torn) {
    int posicio;

    do {
        cout << "Jugador " << torn << ", escull una posicio (1-9): ";
        cin >> posicio;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada incorrecta. Torna-ho a provar." << endl;
            posicio = -1;
        }
        else if (!posicioValida(tauler, posicio)) {
            cout << "Posicio ocupada o incorrecta." << endl;
        }
    } while (!posicioValida(tauler, posicio));

    return posicio;
}

// Genera una jugada aleatoria per a l'ordinador
int jugadaOrdinador(const char tauler[3][3]) {
    int posicio;

    do {
        posicio = rand() % 9 + 1;
    } while (!posicioValida(tauler, posicio));

    return posicio;
}

// Comprova si el jugador ha guanyat
bool comprovarGuanyador(const char tauler[3][3], char torn) {
    // Comprovar files i columnes
    for (int i = 0; i < 3; i++) {
        if (tauler[i][0] == torn &&
            tauler[i][1] == torn &&
            tauler[i][2] == torn) {
            return true;
        }

        if (tauler[0][i] == torn &&
            tauler[1][i] == torn &&
            tauler[2][i] == torn) {
            return true;
        }
    }

    // Diagonal principal
    if (tauler[0][0] == torn &&
        tauler[1][1] == torn &&
        tauler[2][2] == torn) {
        return true;
    }

    // Diagonal secundaria
    if (tauler[0][2] == torn &&
        tauler[1][1] == torn &&
        tauler[2][0] == torn) {
        return true;
    }

    return false;
}

// Comprova si el tauler esta ple
bool taulerPle(const char tauler[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (tauler[i][j] == ' ') {
                return false;
            }
        }
    }

    return true;
}

// Canvia el torn entre X i O
void canviarTorn(char& torn) {
    if (torn == 'X') {
        torn = 'O';
    }
    else {
        torn = 'X';
    }
}

// Actualitza el marcador
void actualitzarMarcador(Marcador& marcador, char resultat) {
    if (resultat == 'X') {
        marcador.victoriesX++;
    }
    else if (resultat == 'O') {
        marcador.victoriesO++;
    }
    else {
        marcador.empats++;
    }
}

// Mostra el marcador
void mostrarMarcador(const Marcador& marcador) {
    cout << "Victories X: " << marcador.victoriesX << endl;
    cout << "Victories O: " << marcador.victoriesO << endl;
    cout << "Empats: " << marcador.empats << endl;
}

// Mostra el resultat de la partida
void mostrarResultat(char resultat) {
    if (resultat == 'X') {
        cout << "\nHa guanyat el jugador X!" << endl;
    }
    else if (resultat == 'O') {
        cout << "\nHa guanyat el jugador O!" << endl;
    }
    else {
        cout << "\nLa partida ha acabat en empat!" << endl;
    }
}

// Executa una partida sencera
void jugarPartida(int mode, Marcador& marcador) {
    char tauler[3][3];
    char torn = 'X';
    char resultat = 'E';
    bool finalPartida = false;

    inicialitzarTauler(tauler);
    cout << "\nComenca la partida!" << endl;

    while (!finalPartida) {
        dibuixarTauler(tauler);

        int posicio;

        if (mode == 1 && torn == 'O') {
            posicio = jugadaOrdinador(tauler);
            cout << "L'ordinador ha escollit la posicio "
                << posicio << endl;
        }
        else {
            posicio = demanarJugada(tauler, torn);
        }

        colocarFitxa(tauler, posicio, torn);

        if (comprovarGuanyador(tauler, torn)) {
            resultat = torn;
            finalPartida = true;
        }
        else if (taulerPle(tauler)) {
            resultat = 'E';
            finalPartida = true;
        }
        else {
            canviarTorn(torn);
        }
    }

    dibuixarTauler(tauler);
    mostrarResultat(resultat);
    actualitzarMarcador(marcador, resultat);
    mostrarMarcador(marcador);
}
