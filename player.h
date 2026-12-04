#include "raylib.h"
#include "mapa.h"

typedef struct {
	int	posx;
	int	posy;
	int energia;
	int cristais;
	Color cor;
	int estado;
}Player;
void MovimentoInvalido(Player player, char matrix[][MAPA_MAX], int *delay, int x);

void PegarPosicao(Player *player, char matrix[][MAPA_MAX], int linhas, int colunas);

int HaInput(void);

void TiraEnergia(Player *p1);

void Move(Player *player, int alt, int larg);

int EhValido(Player p1, char matrix[][MAPA_MAX]);

void ComeCristal(Player *player, char matrix[][MAPA_MAX]);

void RecuperaEnergia(Player *player, char matrix[][MAPA_MAX]);

void Armadilha(Player *player, char matrix[][MAPA_MAX]);

void Vitoria(Player *player, char matrix[][MAPA_MAX]);

void EventoEspecial(Player *player, char matrix[][MAPA_MAX]);

void VoltarAoNormal(Player *player, char matrix[][MAPA_MAX]);
