#include "raylib.h"
#include "mapa.h"

typedef struct {
	int	posx;
	int	posy;
	int energia;
	int cristais;
	Color cor;
	int habilidade;
}Player;

int EhValido(Player p1, char matrix[][MAPA_MAX]);

