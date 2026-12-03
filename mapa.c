#include <stdio.h>
#include "mapa.h"
#include "raylib.h"
#define CC  (Color){52, 56, 66, 255 }      // Cinza para Caverna
#define MT  (Color){ 122, 86, 62, 255 }      // Marrom de Trilha


void print_matrix(int alt, int larg, char matrix[MAPA_MAX][MAPA_MAX]){
	for(int i=0; i<alt; i++){
		for(int j=0; j<larg; j++){
			printf("%c ",matrix[i][j]);
		}
		printf("\n");
	}
}

void desenha_mapa(int larg, int alt, char matrix[][MAPA_MAX]){
	for (int i=0; i<larg; i++){
		for (int j=0; j<alt; j++){
			if(matrix[j][i]=='#'){
				DrawRectangle(i*90, j*90, 90, 90, CC);
			}else if(matrix[j][i]=='C'){
				DrawRectangle(i*90, j*90, 90, 90, YELLOW);
			}else if(matrix[j][i]=='R'){
				DrawRectangle(i*90, j*90, 90, 90, GREEN);
			}else if(matrix[j][i]=='A'){
				DrawRectangle(i*90, j*90, 90, 90, RED);
			}else if(matrix[j][i]=='E'){
				DrawRectangle(i*90, j*90, 90, 90, PURPLE);
			}else if(matrix[j][i]=='S'){
				DrawRectangle(i*90, j*90, 90, 90, BLUE);
			}else{
				DrawRectangle(i*90, j*90, 90, 90, MT);
			}
		}
	}
}	

