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
		if(VerificaMapa(mapa,player) == 1){fclose(arq); return 1;}
		printf("%d %d\n",mapa->alt,mapa->alt);
		printf("%d %d\n",player->max_energia, player->min_cristais);
		fclose(arq);
		return 0;
	}
}
int VerificaMapa(Mapa *mapa, Player *player){
int i= 0;
int j= 0;
int num_de_player= 0;
int numtotalchar = 0;

if( (mapa->alt<1) || (mapa->larg<1)){
			printf("Altura ou largura do mapa, menor que 1 \n");
	return 1;
}else if( (player->max_energia < 1) || (player->min_cristais <1)){
	printf("Energia maxima ou minimo de cristais  , menor que 1 \n");
	return 1;}
for(i=0;i<mapa->alt; i++){
	for( j=0; j<mapa->larg;j++){
		if(mapa->matrix[i][j] == ' '){printf("Espaço vazio na linha"); return 1;}
        else if(mapa->matrix[i][j] == 'S'){numtotalchar++;}
		else if(mapa->matrix[i][j] == 'C'){numtotalchar++;}
		else if(mapa->matrix[i][j] == 'A'){numtotalchar++;}
		else if(mapa->matrix[i][j] == 'R'){numtotalchar++;}
		else if(mapa->matrix[i][j] == 'E'){numtotalchar++;}
		else if(mapa->matrix[i][j] == '.'){numtotalchar++;}
		else if(mapa->matrix[i][j] == '#'){numtotalchar++;}
		else if(mapa->matrix[i][j] == 'P'){num_de_player++;numtotalchar++;}
		else {	printf("(%c) ",mapa->matrix[i][j]); printf("Mapa invalido, caracteres nao aceitos.\n"); return 1;}
	}
}
	if(numtotalchar != (mapa->alt * mapa->larg)){printf("Mapa com dimensoes erradas!\n");return 1;}
	if(num_de_player != 1){printf("Mapa invalido, mais ou menos que um player.\n"); return 1;}
	return 0;
		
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

