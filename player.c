#include "player.h"

// colocar na player.h depois
int CheckMove(){
	if(IsKeyPressed(KEY_W)){ return 1;}
	if(IsKeyPressed(KEY_A)){ return 1;}
	if(IsKeyPressed(KEY_S)){ return 1;}
	if(IsKeyPressed(KEY_D)){ return 1;}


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


