#include <stdio.h>
#include "player.h"


int CarregaMapa(Mapa *mapa, Player *player){
	FILE *arq;
	arq = fopen(ARQUIVO_MAPA, "r");

	if(arq == NULL){
		fclose(arq);
		printf("Erro de abertura na funcao carrega mapa \n");
		return 1;
	}else{
		if(fscanf(arq, "%d %d\n",&(mapa->alt),&(mapa->larg)) == 0){
			fclose(arq);
			return 1;	
		}
		if((fscanf(arq, "%d %d\n", &(player->max_energia), &(player->min_cristais))) == 0){
			fclose(arq);
			return 1;	
		}

		for(int i=0; i<mapa->alt; i++){
			for(int j=0; j<mapa->larg+1; j++){
				mapa->matrix[i][j] = getc(arq);
				printf("%c ",mapa->matrix[i][j]);
			}
		}
		printf("%d %d\n",mapa->alt,mapa->alt);
		printf("%d %d\n",player->max_energia, player->min_cristais);
		fclose(arq);
		return 0;
	}
}

void print_matrix(Mapa mapa){
	for(int i=0; i<mapa.alt; i++){
		for(int j=0; j<mapa.larg; j++){
			printf("%c ",mapa.matrix[i][j]);
		}
		printf("\n");
	}
}

void desenha_mapa(Mapa mapa){
	for (int i=0; i<mapa.larg; i++){
		for (int j=0; j<mapa.alt; j++){
			if(mapa.matrix[j][i]=='#'){
				DrawRectangle(i*90, j*90, 90, 90, CC);
			}else if(mapa.matrix[j][i]=='C'){
				DrawRectangle(i*90, j*90, 90, 90, YELLOW);
			}else if(mapa.matrix[j][i]=='R'){
				DrawRectangle(i*90, j*90, 90, 90, GREEN);
			}else if(mapa.matrix[j][i]=='A'){
				DrawRectangle(i*90, j*90, 90, 90, RED);
			}else if(mapa.matrix[j][i]=='E'){
				DrawRectangle(i*90, j*90, 90, 90, PURPLE);
			}else if(mapa.matrix[j][i]=='S'){
				DrawRectangle(i*90, j*90, 90, 90, BLUE);
			}else{
				DrawRectangle(i*90, j*90, 90, 90, MT);
			}
		}
	}
}	

