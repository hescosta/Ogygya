#include <stdio.h>
#include "player.h"

void MovimentoInvalido(Player player, char matrix[][MAPA_MAX], int *delay ,int Key){
if((
    ((Key == KEY_W)  && (matrix[player.posy-1][player.posx]) == '#') || 
	((Key == KEY_A)  && (matrix[player.posy][player.posx-1]) == '#') ||
	((Key == KEY_S)  && (matrix[player.posy+1][player.posx]) == '#') ||
	((Key == KEY_D)  && (matrix[player.posy][player.posx+1]) == '#') 
	) && player.estado == 0){
	*delay = *delay + 120;}
if(*delay>0){ DrawText("Movimento invalido" , 480, 50, 40, MAROON);}
						if(*delay>0){*delay = *delay -1;}
		if(*delay>120){*delay=120;}
}

void PegarPosicao(Player *player, char matrix[][MAPA_MAX], int linhas, int colunas){
	for(int i=0; i<linhas; i++){
		for(int j=0; j<colunas; j++){
			if (matrix[i][j] == 'P'){
				player->posx = j;
				player->posy = i;
			}
		}
	}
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
		return 0;
	}
}

// colocar na player.h depois
void TiraEnergia(Player *p1){
	p1->energia -= 1;
}

// colocar na player.h depois
void Move(Player *player,int alt , int larg){
	int delay =0;
	while(delay>0){DrawText("Movimento invalido" , 480, 50, 40, MAROON);}
	
	if (!(player->posy-1 == 0)){
	if(IsKeyPressed(KEY_W)){ 
		player->posy = player->posy -1 ;
	}}
	else{ player->energia = player->energia+1; delay =delay +120;}
	if (!(player->posy+1 == alt)){ 
	if(IsKeyPressed(KEY_S)){ 
		player->posy = player->posy +1 ; 
	}}
	else {player->energia = player->energia+1; delay =delay +120;}
	if (!(player->posx-1 == -1)){
	if(IsKeyPressed(KEY_A)){ 
		player->posx = player->posx -1 ; 
	}} 
	else {player->energia = player->energia+1; delay =delay +120;}
	if (!(player->posx+1 == larg)){
	if(IsKeyPressed(KEY_D)){ 
		player->posx = player->posx +1 ; 
	}}
	else {player->energia = player->energia+1; delay =delay +120;}
}

int EhValido(Player p1, char matrix[][MAPA_MAX]){

	if (IsKeyPressed(KEY_W) && matrix[p1.posy-1][p1.posx] == '#'){
		return 0;
	}else if (IsKeyPressed(KEY_A) && matrix[p1.posy][p1.posx-1] == '#'){
		return 0;
	}else if (IsKeyPressed(KEY_S) && matrix[p1.posy+1][p1.posx] == '#'){
		return 0;
	}else if (IsKeyPressed(KEY_D) && matrix[p1.posy][p1.posx+1] == '#'){
		return 0;
	}
	else if (IsKeyPressed(KEY_W) && matrix[p1.posy-1][p1.posx] != '#'){
		return 1;
	}else if (IsKeyPressed(KEY_A) && matrix[p1.posy][p1.posx-1] != '#'){
		return 1;
	}else if (IsKeyPressed(KEY_S) && matrix[p1.posy+1][p1.posx] != '#'){
		return 1;
	}else if (IsKeyPressed(KEY_D) && matrix[p1.posy][p1.posx+1] != '#'){
		return 1;
	}else{
		return 0;
	}
}

// funcoes de eventos (coleta de cristal, evento especial, armadilha etc...)
void ComeCristal(Player *player, char matrix[][MAPA_MAX]){
	if (matrix[player->posy][player->posx] == 'C'){
		player->cristais += 1;
		matrix[player->posy][player->posx] = '.' ;	
	}
}

void RecuperaEnergia(Player *player, char matrix[][MAPA_MAX]){
	if (matrix[player->posy][player->posx] == 'R'){
		player->energia += 5;
		matrix[player->posy][player->posx] = '.' ;	
	}
}

// adicionar no player.h depois
void Armadilha(Player *player, char matrix[][MAPA_MAX]){
	if (matrix[player->posy][player->posx] == 'A'){
		player->energia -= 5;
		matrix[player->posy][player->posx] = '.' ;	
	}
}

// adicionar no player.h depois
void Vitoria(Player *player, char matrix[][MAPA_MAX]){
	if(matrix[player->posy][player->posx] == 'S' && player->cristais >= 3){
		player->energia = 9999;
		player->cor = GREEN;
		DrawText("Vitoria!", 530, 270, 100, GOLD);	
		DrawText("Jogar Novamente", 395, 420, 80, BLACK);	
	}else if (matrix[player->posy][player->posx] == 'S' && player->cristais< 3 ){
		DrawText("Cristais insuficientes", 170, 200, 100, MAROON);
	}
}

void EventoEspecial(Player *player, char matrix[][MAPA_MAX]){
	if (matrix[player->posy][player->posx] == 'E'){
		player->estado = 1;
		player->cor = BLACK;
		matrix[player->posy][player->posx] = '.' ;	
	}
}

void VoltarAoNormal(Player *player, char matrix[][MAPA_MAX]){
	if (matrix[player->posy][player->posx] == '#'){
		matrix[player->posy][player->posx] = '.' ;	
		player->estado = 0;
		player->cor = PINK;
	}
}
