#include "player.h"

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


