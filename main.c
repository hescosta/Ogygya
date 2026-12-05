#include <stdio.h>
#include "raylib.h"
#include "mapa.h"
#include "player.h"

#define CC  (Color){52, 56, 66, 255 }      // Cinza para Caverna
#define MT  (Color){ 122, 86, 62, 255 }      // Marrom de Trilha

int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
	const int screenWidth = 1440;
	const int screenHeight = 720;
	int delay = 0;
	int dif1=0;
	int dif2=0;
	int larg, alt  , input = 0;
	int key=0;
	int count=0;
	int turno =0;
	char matrix[MAPA_MAX][MAPA_MAX] = {0};
	FILE *arq;

	Player player = {
		0, 	//posição x (horizontal, colunas)
		0, 	//posição y (vertical, linhas)
		25,	//quantidade de energia do jogador
		0, 	//quantidade de cristais do jogador 
		PINK, 	//cor do jogador
		0	//estado do jogador	
	};


	InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");
    
	//abrindo arquivo do mapa
	arq = fopen("mapa.txt","r");
	if(arq == NULL){
		printf("Erro de abertura, encerrando...\n");
	return 0;
	}
    
	//lendo valores do arquivo
	fscanf(arq, "%d ",&alt);
	fscanf(arq, "%d ",&larg);

	//tirar dps
	printf("Altura: %d\n",alt);
	printf("Largura: %d\n",larg);

	for(int i=0; i<alt; i++){
		for (int j=0; j<larg+1; j++){
			matrix[i][j] = getc(arq);
		}
	}
	
	print_matrix(alt, larg, matrix);

	//pegando posição do jogador
	PegarPosicao(&player, matrix, alt, larg);

	SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
	//--------------------------------------------------------------------------------------

	// Main game loop
	while (!WindowShouldClose()){  // Checa se o valor que determina saida mudou
		// Update
        	//----------------------------------------------------------------------------------
        	// TODO: Update your variables here
		//----------------------------------------------------------------------------------

        	// Draw
        	//----------------------------------------------------------------------------------
        	BeginDrawing();
        	ClearBackground(RAYWHITE);
        
		//Debugging: deletar depois
		if(HaInput()){
			printf("HaInput: %d\n",HaInput());
			printf("Energia: %d\n",player.energia);
			printf("Cristais: %d\n",player.cristais);
			printf("Estado: %d\n",player.estado);
			printf("Input: %d\n",input);
			printf(" Turno: %d\n", turno);
			input++;
			printf("dif1: %d \n", dif1 );
		}

		// Desenhado elementos do mapa (parede, chao, itens, jogador)
		desenha_mapa(larg, alt, matrix);
		DrawRectangle(player.posx*90, player.posy*90, 90, 90, player.cor);
		key = GetKeyPressed();

		// Lógica central do jogo
		// é aqui onde se realiza os movimentos do jogador, interação com o mapa 
		// e outras ações.
		// O loop do jogo muda conforme o estado do jogo.
		if(player.estado == 1) {
			if(HaInput()){
				Move(&player, alt, larg);
				TiraEnergia(&player);
				ComeCristal(&player, matrix);
				RecuperaEnergia(&player, matrix);
				Armadilha(&player, matrix);
				VoltarAoNormal(&player, matrix);
				turno++;
			}
		}else if(EhValido(player, matrix)==1){
			if (Move(&player, alt, larg)){ turno++;}
			TiraEnergia(&player);
			ComeCristal(&player, matrix);
			RecuperaEnergia(&player, matrix);
			Armadilha(&player, matrix);
			EventoEspecial(&player, matrix);
		}else{ 

	MovimentoInvalido(player,matrix, &delay, key);} 
			dif2 = dif1;
		dif1 = input - turno;
		dif2 = dif1 - dif2;
		if(dif2==1){delay = delay +120;} 
			if(player.energia <= 0){
				DrawText("Derrota", 480, 280, 120, BLACK);
				DrawText("Sair", 700, 400, 120, BLACK);
				if((IsKeyPressed(KEY_W)) ||
					(IsKeyPressed(KEY_A)) ||
					(IsKeyPressed( KEY_S)) ||
					(IsKeyPressed( KEY_D))){count=count+1;}
				if(count==2){
				CloseWindow(); 
				return 0;
			}}
		char cristals[15];
    snprintf(cristals, 15, " Cristais: %d/3", player.cristais);
			char energials[16]; 
    snprintf(energials, 16, " Energia: %d/25", player.energia);
		 DrawText (cristals, 1100, 10, 40, BLACK); 
		DrawText(energials , 1100, 50, 40, BLACK);
		Vitoria(&player, matrix);
	if(player.estado ==1){ DrawText("Habilidade Ativa", 480, 20, 60, BLACK);} 	
		 EndDrawing();

        	//----------------------------------------------------------------------------------
    	}

	// De-Initialization
	//--------------------------------------------------------------------------------------
	CloseWindow();        // Close window and OpenGL context
	//--------------------------------------------------------------------------------------

	return 0;
}
