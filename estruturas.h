#include "raylib.h"
#define MAPA_MAX 256
#define TRUE 1
#define FALSE 0

typedef struct {
	int	posx;
	int	posy;
	int energia;
	int max_energia;
	int cristais;
	int min_cristais;
	Color cor;
	int estado;
	int subestado;
	int turno;
}Player;

typedef struct Mapa{
	int alt;
	int larg;
	char matrix[MAPA_MAX][MAPA_MAX];
}Mapa;
