#include <stdio.h>
#include "raylib.h"
#include "player.h"

#define CC  (Color){52, 56, 66, 255 }      // Cinza para Caverna
#define MT  (Color){ 122, 86, 62, 255 }      // Marrom de Trilha


int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
	const int screenWidth = 1440;
	const int screenHeight = 720;
	Mapa mapa;
	FILE *arq;

	Player player = {
		0, 	//posição x (horizontal, colunas)
		0, 	//posição y (vertical, linhas)
		25,	//quantidade de energia do jogador
		0, 	//quantidade de cristais do jogador 
		PINK, 	//cor do jogador
		0,	//estado do jogador	
		0	//turno do jogador
	};


	InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");
    
	//abrindo arquivo do mapa
	arq = fopen("mapa.txt","r");
	if(arq == NULL){
		printf("Erro de abertura, encerrando...\n");
	return 0;
	}
    
	//lendo valores do arquivo
	fscanf(arq, "%d ",&mapa.alt);
	fscanf(arq, "%d ",&mapa.larg);

	//tirar dps
	printf("Altura: %d\n",mapa.alt);
	printf("Largura: %d\n",mapa.larg);

	for(int i=0; i<mapa.alt; i++){
		for (int j=0; j<mapa.larg+1; j++){
			mapa.matrix[i][j] = getc(arq);
		}
	}

	print_matrix(mapa);

	//pegando posição do jogador
	PegarPosicao(&player, &mapa);

	SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
	//--------------------------------------------------------------------------------------

	// Main game loop
	while (!WindowShouldClose()){  // Checa se o valor que determina saida mudo
		// Update
        	//----------------------------------------------------------------------------------
        	// TODO: Update your variables here
		//----------------------------------------------------------------------------------

        	// Draw
        	//----------------------------------------------------------------------------------
        	BeginDrawing();
		
		ClearBackground(RAYWHITE);

		// Desenhado elementos do mapa (parede, chao, itens, jogador)
		desenha_mapa(mapa);
		DrawRectangle(player.posx*90, player.posy*90, 90, 90, player.cor);
		
		// Lógica central do jogo
		// é aqui onde se realiza os movimentos do jogador, interação com o mapa 
		// e outras ações.
		// O loop do jogo muda conforme o estado do jogo.
		if(player.estado == NORMAL){
			if (EhValido(&player, &mapa)){	
				Move(&player);
				TiraEnergia(&player);
				ComeCristal(&player, &mapa);
				RecuperaEnergia(&player, &mapa);
				Armadilha(&player, &mapa);
				Vitoria(&player, &mapa);
				EventoEspecial(&player, &mapa);
				player.turno++;

				//debugging
				MostraStatus(&player, &mapa);
				printf("Turno %d\n",player.turno);
			} else if (HaInput()){
				player.estado = INVALIDO;
			}
		}else if(player.estado == ESCAVACAO) {
			if(HaInput()){
				Move(&player);
				TiraEnergia(&player);
				ComeCristal(&player, &mapa);
				RecuperaEnergia(&player, &mapa);
				Armadilha(&player, &mapa);
				Vitoria(&player, &mapa);
				VoltarAoNormal(&player, &mapa);

				//debugging
				MostraStatus(&player, &mapa);
				printf("Turno %d\n",player.turno);
			}
		}else if(player.estado == INVALIDO){
			DrawText("Movimento invalido" , 480, 50, 40, MAROON);
			if (EhValido(&player, &mapa)){ //se houver algum movimento valido						       
				player.estado = NORMAL;//o estado do player volta ao normal
				AtualizaJogo(&player, &mapa);
			}
		}
			

			if(player.energia <= 0){
				CloseWindow(); 
				return 0;
			}
		 DrawText("Cristais 0/3", 1150, 10, 40, BLACK); 
		DrawText("Energia 25/25", 1150, 50, 40, BLACK);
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
