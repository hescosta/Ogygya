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

void TiraEnergia(Player *p1);

void Move(Player *player, char matrix[][MAPA_MAX]);

int EhValido(Player p1, char matrix[][MAPA_MAX]);

