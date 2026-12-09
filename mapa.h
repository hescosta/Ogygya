#include "estruturas.h"

#define ARQUIVO_MAPA "mapa.txt"
#define CC  (Color){52, 56, 66, 255 }	// Cinza para Caverna
#define MT  (Color){ 122, 86, 62, 255}	// Marrom de Trilha

/*
typedef struct Mapa{
	int alt;
	int larg;
	char matrix[MAPA_MAX][MAPA_MAX];
}Mapa;
*/
int CarregaMapa(Mapa *mapa, Player *player);

int VerificaMapa(Mapa *mapa, Player *player);

void print_matrix(Mapa mapa);

void desenha_mapa(Mapa mapa);
