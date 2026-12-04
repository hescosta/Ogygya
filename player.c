#include "player.h"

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
void Move(Player *player, char matrix[][MAPA_MAX]){
	if(IsKeyPressed(KEY_W)){ 
		matrix[player->posy][player->posx] = '.';
		player->posy = player->posy -1 ;
	}
	if(IsKeyPressed(KEY_S)){ 
		matrix[player->posy][player->posx] = '.' ;	
		player->posy = player->posy +1 ; 
	}
	if(IsKeyPressed(KEY_A)){ 
		matrix[player->posy][player->posx] = '.' ;	
		player->posx = player->posx -1 ; 
	} 
	if(IsKeyPressed(KEY_D)){ 
		matrix[player->posy][player->posx] = '.' ;	
		player->posx = player->posx +1 ; 
	}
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
	}else if (!IsKeyPressed(KEY_W) && !IsKeyPressed(KEY_A) &&
		  !IsKeyPressed(KEY_S) && !IsKeyPressed(KEY_D) ){
		return 0;
	
	}else{
		return 1;
	}
}

// funcoes de eventos (coleta de cristal, evento especial, armadilha etc...)
void ComeCristal(Player *player, char matrix[][MAPA_MAX]){
	if (matrix[player->posy][player->posx] == 'C'){
		player->cristais += 1;
	}
}

void RecuperaEnergia(Player *player, char matrix[][MAPA_MAX]){
	if (matrix[player->posy][player->posx] == 'R'){
		player->energia += 5;
	}
}

// adicionar no player.h depois
void Armadilha(Player *player, char matrix[][MAPA_MAX]){
	if (matrix[player->posy][player->posx] == 'A'){
		player->energia -= 5;
	}
}

// adicionar no player.h depois
void Vitoria(Player *player, char matrix[][MAPA_MAX]){
	if (matrix[player->posy][player->posx] == 'S' && player->cristais >= 3){
		player->energia += 99999;
		player->cor = GREEN;
	}
}

void EventoEspecial(Player *player, char matrix[][MAPA_MAX]){
	if (matrix[player->posy][player->posx] == 'E'){
		player->habilidade = 1;
		player->cor = BLACK;
	}
}

void VoltarAoNormal(Player *player, char matrix[][MAPA_MAX]){
	if (matrix[player->posy][player->posx] == '#'){
		player->habilidade = 0;
		player->cor = PINK;
	}
}
