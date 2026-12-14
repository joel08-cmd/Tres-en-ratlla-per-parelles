// Joel.h - Logica del joc: tauler, jugades i marcador
#ifndef JOEL_H
#define JOEL_H

// Marcador de les partides
struct Marcador {
    int victoriesX;
    int victoriesO;
    int empats;
};

// Tauler
void inicialitzarTauler(char tauler[3][3]);
void dibuixarTauler(const char tauler[3][3]);

// Jugades
bool posicioValida(const char tauler[3][3], int posicio);
void colocarFitxa(char tauler[3][3], int posicio, char torn);
int demanarJugada(const char tauler[3][3], char torn);
int jugadaOrdinador(const char tauler[3][3]);

// Comprovacions
bool comprovarGuanyador(const char tauler[3][3], char torn);
bool taulerPle(const char tauler[3][3]);
void canviarTorn(char& torn);

// Marcador i partida
void actualitzarMarcador(Marcador& marcador, char resultat);
void mostrarMarcador(const Marcador& marcador);
void mostrarResultat(char resultat);
void jugarPartida(int mode, Marcador& marcador);

#endif