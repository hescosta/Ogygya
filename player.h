#include "mapa.h"

//estados do player
#define INICIO 3
#define VITORIA 2
#define ESCAVACAO 1
#define NORMAL 0
#define INVALIDO -1
#define DERROTA -2
#define SAIDA -3
#define DESISTENCIA -4

// estado que diz (cristais insuficientes). 
// A única maneira que achei para fazer as mensagens de texto aparecerem na tela
// por um turno foi fazendo diferentes estados de jogo. Dessa forma, o fluxo geral do
// jogo eh alterado para ficar mostrando apenas a mensagem. 
// Com certeza ha formas melhores de mostrar as mensagens, mas isso eh o que temos. 
#define  MSG_CRISTAIS -4

//todas as estruturas estao definidas na 'estruturas.h'
/*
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
*/
void PegarPosicao(Player *player, Mapa *mapa);

void ConfigurarPlayer(Player *player, Mapa *mapa);

int HaInput(void);

void TiraEnergia(Player *p1);

void Move(Player *player, int direcao);

int EhValido(Player *player, Mapa *mapa);

int EstaDentroDoMapa(int x, int y, Mapa *mapa);

void ComeCristal(Player *player, Mapa *mapa);

void RecuperaEnergia(Player *player, Mapa *mapa);

void VerificarSaida(Player *player);

void Armadilha(Player *player, Mapa *mapa);

void VerificaVitoria(Player *player, Mapa *mapa);

void VerificaDerrota(Player *player);

void VerificarDesistencia(Player *player);

void EventoEspecial(Player *player, Mapa *mapa);

void VoltarAoNormal(Player *player, Mapa *mapa);

void MostraStatus(Player *player, Mapa *mapa);

void AtualizaJogo(Player *player, Mapa *mapa);

void JogarNovamente(Player *player);
