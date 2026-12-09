#include <stdio.h>
#include "player.h"

int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
	const int screenWidth = 1440;
	const int screenHeight = 720;
	//const int CENTRO_X = screenWidth / 2;
	//const int CENTRO_Y = screenHeight / 2;
	char cristalbuffer[30], energiabuffer[30], mincristalbuffer[30];
	Mapa mapa;

	Player player = {
		0, 	//posição x (horizontal, colunas)
		0, 	//posição y (vertical, linhas)
		0,	//quantidade de energia do jogador
		0,	//quantidade máxima de energia do jogador 
		0, 	//quantidade de cristais do jogador 
		0,	//quantidade minima de cristais para o jogador ganhar
		PINK, 	//cor do jogador
		INICIO,	//estado do jogador	
		0,	//subestado do jogador 
		0	//turno do jogador
	};


	InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");
    
    
	//lendo valores do arquivo
	if (CarregaMapa(&mapa, &player)){
		printf("Erro no carregamento do mapa\n");
		return 1;
	}

	//tirar dps
	printf("Altura: %d\n",mapa.alt);
	printf("Largura: %d\n",mapa.larg);

	
	//fechando arquivo do mapa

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
		
	
		VerificarDesistencia(&player);
		
		if (player.estado == INICIO){
			CarregaMapa(&mapa, &player);
			ConfigurarPlayer(&player, &mapa);	

		}else if(player.estado == NORMAL){
			if (EhValido(&player, &mapa)){


				Move(&player);
				TiraEnergia(&player);
				ComeCristal(&player, &mapa);
				RecuperaEnergia(&player, &mapa);
				Armadilha(&player, &mapa);
				VerificaDerrota(&player);
				VerificaVitoria(&player, &mapa);
				EventoEspecial(&player, &mapa);
				player.turno++;
				//debugging
				MostraStatus(&player, &mapa);
				printf("Turno %d\n",player.turno);
			} else if (HaInput()){
				player.estado = INVALIDO;
			}
		}else if(player.estado == ESCAVACAO) {
			DrawText("Habilidade Ativa", 480, 20, 60, BLACK);
			if(HaInput()){
				Move(&player);
				TiraEnergia(&player);
				ComeCristal(&player, &mapa);
				RecuperaEnergia(&player, &mapa);
				Armadilha(&player, &mapa);
				VerificaDerrota(&player);
				VerificaVitoria(&player, &mapa);
				VoltarAoNormal(&player, &mapa);

				//debugging
				MostraStatus(&player, &mapa);
				printf("Turno %d\n",player.turno);
			}

		}else if (player.estado == VITORIA) {
			DrawText("VITORIA!!!", 500, 300, 100, DARKGREEN);
			JogarNovamente(&player);

		}else if (player.estado == DERROTA){
			DrawText("DERROTA!!!", 500, 300, 100, MAROON);
			JogarNovamente(&player);		

		}else if(player.estado == INVALIDO){
			DrawText("Movimento invalido" , 480, 50, 40, MAROON);
			if (EhValido(&player, &mapa)){ //se houver algum movimento valido			     
				player.estado = NORMAL;//o estado do player volta ao normal
				AtualizaJogo(&player, &mapa);
			}
		}else if(player.estado == SAIDA){
			CloseWindow();
			return 0;
		}

		// tratando subestados	
		if (player.subestado == MSG_CRISTAIS){
			snprintf(mincristalbuffer, 100, "Cristais insuficientes(%d necessarios)", player.min_cristais - player.cristais);
			DrawText("Cristais insuficientes(3 necessarios)", 10, 300, 100, BLACK);	
			if (mapa.matrix[player.posy][player.posx] != 'S'){
				player.subestado = NORMAL;
			}
		}

		
		//texto de status do jogo
		snprintf(cristalbuffer, 30, "Cristais %d/%d", player.cristais, player.min_cristais);
		snprintf(energiabuffer, 30, "Energia %d/%d", player.energia, player.max_energia);

		 DrawText(cristalbuffer, 1150, 10, 40, BLACK); 
		DrawText(energiabuffer, 1150, 50, 40, BLACK);

		 EndDrawing();

        	//----------------------------------------------------------------------------------
    	}

	// De-Initialization
	//--------------------------------------------------------------------------------------
	CloseWindow();        // Close window and OpenGL context
	//--------------------------------------------------------------------------------------

	return 0;
}
