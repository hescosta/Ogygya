#include <stdio.h>
#include "player.h"

void PegarPosicao(Player *player,Mapa *mapa){
	for(int i=0; i<mapa->alt; i++){
		for(int j=0; j<mapa->larg; j++){
			if (mapa->matrix[i][j] == 'P'){
				player->posx = j;
				player->posy = i;
			}
		}
	}
}

void ConfigurarPlayer(Player *player, Mapa *mapa){
	PegarPosicao(player, mapa);
	player->energia = player->max_energia;
	player->cristais = 0;
	player->estado = NORMAL;
	player->turno = 0;
	player->cor = PINK;
}

// colocar na player.h depois
int HaInput(void){
	if(IsKeyPressed(KEY_W)){ 
		return KEY_W;
	}else if(IsKeyPressed(KEY_A)){ 
		return KEY_A;
	}else if(IsKeyPressed(KEY_S)){ 
		return KEY_S;
	}else if(IsKeyPressed(KEY_D)){ 
		return KEY_D;
	}else{
		return FALSE;
	}
}

// colocar na player.h depois
void TiraEnergia(Player *player){
	player->energia -= 1;
}
void VerificarSaida(Player *player){
if(IsKeyPressed(KEY_Q)== 1){player->estado = SAIDA;}}

// colocar na player.h depois
void Move(Player *player, int direcao){
	if(direcao == KEY_W){ 
		player->posy = player->posy -1 ;
	}
	else if(direcao == KEY_S){ 
		player->posy = player->posy +1 ; 
	}
	else if(direcao == KEY_A){ 
		player->posx = player->posx -1 ; 
	} 
	else if(direcao == KEY_D){ 
		player->posx = player->posx +1 ; 
	}
}

// colocar na player.h depois
int EstaDentroDoMapa(int x, int y, Mapa *mapa){
	if (    (x >= 0 && x <= mapa->larg-1) &&
		(y >= 0 && y <= mapa->alt-1)){
		return TRUE;
	}else{
		return FALSE;
	}
}

int EhValido(Player *player, Mapa *mapa){
	//Se a tecla apertada for uma tecla WASD,
	//e se a posicao a nessa direcao nao for uma parede,
	//e se o jogador estara dentro do mapa nessa posicao, entao
	//o movimento eh valido, senao
	//eh invalido
	if ((IsKeyPressed(KEY_W) && mapa->matrix[player->posy-1][player->posx] != '#') && 
	    EstaDentroDoMapa(player->posx, player->posy-1, mapa)){
		printf("W EhValido LIGOU!!!\n");
		return KEY_W;

	}else if ((IsKeyPressed(KEY_A) && mapa->matrix[player->posy][player->posx-1] != '#') && 
	    EstaDentroDoMapa(player->posx-1, player->posy, mapa)){
		printf("A EhValido LIGOU!!!\n");
		return KEY_A;

	}else if ((IsKeyPressed(KEY_S) && mapa->matrix[player->posy+1][player->posx] != '#') && 
	    EstaDentroDoMapa(player->posx, player->posy+1, mapa)){
		printf("S EhValido LIGOU!!!\n");
		return KEY_S;

	}else if ((IsKeyPressed(KEY_D) && mapa->matrix[player->posy][player->posx+1] != '#') && 
	    EstaDentroDoMapa(player->posx+1, player->posy, mapa)){
		printf("D EhValido LIGOU!!!\n");
		return KEY_D;
	}else{
		return FALSE;
	}		
}


// funcoes de eventos (coleta de cristal, evento especial, armadilha etc...)
void ComeCristal(Player *player,Mapa *mapa){
	if (mapa->matrix[player->posy][player->posx] == 'C'){
		player->cristais += 1;
		mapa->matrix[player->posy][player->posx] = '.' ;	
	}
}

void RecuperaEnergia(Player *player,Mapa *mapa){
	if (mapa->matrix[player->posy][player->posx] == 'R'){
		player->energia += 5;
		mapa->matrix[player->posy][player->posx] = '.' ;	
	}
}

// adicionar no player.h depois
void Armadilha(Player *player,Mapa *mapa){
	if (mapa->matrix[player->posy][player->posx] == 'A'){
		player->energia -= 5;
		mapa->matrix[player->posy][player->posx] = '.' ;	
	}
}

// adicionar no player.h depois
void VerificaVitoria(Player *player,Mapa *mapa){
	if (mapa->matrix[player->posy][player->posx] == 'S' && player->cristais >= player->min_cristais){
		player->estado = VITORIA;
	}else if (mapa->matrix[player->posy][player->posx] == 'S'){
		printf("Cristais insuficientes(%d necessarios)\n",player->min_cristais);
		player->subestado = MSG_CRISTAIS;
	}
}

void VerificaDerrota(Player *player){
	if (player->energia <= 0){
		//debugging dlt depois
		player->energia = 0;
		player->estado = DERROTA;
	}
}

void VerificarDesistencia(Player *player){
	if (IsKeyPressed(KEY_F)){
		player->estado = DESISTENCIA;
	}
}

void EventoEspecial(Player *player,Mapa *mapa){
	if (mapa->matrix[player->posy][player->posx] == 'E'){
		player->estado = 1;
		player->cor = BLACK;
		mapa->matrix[player->posy][player->posx] = '.' ;	
	}
}

void VoltarAoNormal(Player *player,Mapa *mapa){
	if (mapa->matrix[player->posy][player->posx] == '#'){
		mapa->matrix[player->posy][player->posx] = '.' ;	
		player->estado = 0;
		player->cor = PINK;
	}
}

void MostraStatus(Player *player, Mapa *mapa){
	printf("Input: %d\n",HaInput());
	printf("Energia: %d\n",player->energia);
	printf("Cristais: %d\n",player->cristais);
	printf("Estado: %d\n",player->estado);
	printf("Está dentro do mapa? :%d\n", EstaDentroDoMapa(player->posx, player->posy, mapa));
	printf("Turno: %d\n",player->turno);
}

// essa funcao atualiza o jogo, muda a posicao do player, calcula a interacao
// com os elementos do mapa, gasta energia etc. 
// Essa funcao executa um ciclo no estado NORMAL do player. Criei ela para resolver
// um problema de pausa quando o estado do player muda de INVALIDO para NORMAL
// talvez nao seja a melhor solucao e por isso estou documentando-a com esse comentario  
void AtualizaJogo(Player *player, Mapa *mapa){
	Move(player, EhValido(player, mapa));
	TiraEnergia(player);
	ComeCristal(player, mapa);
	RecuperaEnergia(player, mapa);
	Armadilha(player, mapa);
	VerificaVitoria(player, mapa);
	EventoEspecial(player, mapa);
	player->turno++;

	//debugging
	MostraStatus(player, mapa);
	printf("Turno %d\n",player->turno);
	
}

// botar na player.h
//
// pergunta se o jogador quer jogar novamente ou sair do jogo

void JogarNovamente(Player *player){
	DrawText("Sair Q", 950, 450, 80, BLACK);
	DrawText("Jogar novamente R ", 60, 450, 80, BLACK);
	if (IsKeyPressed(KEY_R)){
		player->estado = INICIO;
	}
}

