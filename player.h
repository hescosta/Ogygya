#include "raylib.h"
#include "mapa.h"

//estados do player
#define ESCAVACAO 1
#define NORMAL 0

typedef struct {
	int	posx;
	int	posy;
	int energia;
	int cristais;
	Color cor;
	int estado;
}Player;

void PegarPosicao(Player *player, Mapa *mapa);

int HaInput(void);

void TiraEnergia(Player *p1);

void Move(Player *player);

int EhValido(Player *player, Mapa *mapa);

int EstaDentroDoMapa(int x, int y, Mapa *mapa);

void ComeCristal(Player *player, Mapa *mapa);

void RecuperaEnergia(Player *player, Mapa *mapa);

void Armadilha(Player *player, Mapa *mapa);

void Vitoria(Player *player, Mapa *mapa);

void EventoEspecial(Player *player, Mapa *mapa);

void VoltarAoNormal(Player *player, Mapa *mapa);
