#include <stdio.h>
#include "player.h"
#define MAX_STRING 100

int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
	const int screenWidth = 1440;
	const int screenHeight = 720;
	//const int CENTRO_X = screenWidth / 2;
	//const int CENTRO_Y = screenHeight / 2;
	char cristalbuffer[MAX_STRING], 
	energiabuffer[MAX_STRING], 
	mincristalbuffer[MAX_STRING], 
	turnobuffer[MAX_STRING];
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
		VerificarSaida(&player);
		
		// Carrega o mapa (ou recarrega) e Reseta o player
		// talvez fosse melhor trocar o nome da funcao ConfigurarPlayer
		// para ResetarPlayer, mas enfim...
		if (player.estado == INICIO){
			CarregaMapa(&mapa, &player);
			ConfigurarPlayer(&player, &mapa);	
		
		// Realiza o ciclo normal de jogo: checa possível colisao, movimenta o player,
		// e calcula a interacao com os elementos do mapa
		}else if(player.estado == NORMAL){
			if (EhValido(&player, &mapa)){


				Move(&player, EhValido(&player, &mapa));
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
		
		// Permite que o jogador cave paredes, destrua paredes. Nao checa colisao,
		// mas checa se o player quebrou um bloco, se for o caso, o player volta ao NORMAL.
		}else if(player.estado == ESCAVACAO) {
			DrawText("Habilidade Ativa", 480, 20, 60, BLACK);
			if(HaInput()){
				Move(&player, HaInput());
				TiraEnergia(&player);
				ComeCristal(&player, &mapa);
				RecuperaEnergia(&player, &mapa);
				Armadilha(&player, &mapa);
				VerificaDerrota(&player);
				VerificaVitoria(&player, &mapa);
				VoltarAoNormal(&player, &mapa);
				player.turno++;

				//debugging
				MostraStatus(&player, &mapa);
				printf("Turno %d\n",player.turno);
			}

		//Desenha o texto de vitória, e abre o menu de jogar novamente ou sair.
		}else if (player.estado == VITORIA) {
			DrawText("VITORIA!!!", 500, 300, 100, DARKGREEN);
			JogarNovamente(&player);

		//Desenha o texto de derrota, e abre o menu de jogar novamente ou sair. 
		}else if (player.estado == DERROTA){
			DrawText("DERROTA!!!", 500, 300, 100, MAROON);
			JogarNovamente(&player);
		}else if(player.estado == DESISTENCIA){
			DrawText("DESISTENCIA!!!", 350, 300, 100,MAROON);
			JogarNovamente(&player);

		// Durante o estado INVALIDO, o alerta "Movimento invalido" eh desenhado na tela.
		// O player sai do estado INVALIDO quando um movimento valido eh detectado, atualizando
		// o jogo para um turno valido logo em seguida (se nao o usuario iria fazer um movimento 
		// valido e continuar parado por um turno, por isso eh necessario atualizar logo quando
		// um movimento valido for detectado)
		}else if(player.estado == INVALIDO){
			DrawText("Movimento invalido" , 480, 10, 40, MAROON);
			if (EhValido(&player, &mapa)){ //se houver algum movimento valido			     
				player.estado = NORMAL;//o estado do player volta ao normal
				AtualizaJogo(&player, &mapa);
			}

		// Sai do jogo, fecha a janela e encerra o programa. 
		}else if(player.estado == SAIDA){
			CloseWindow();
			return 0;
		}

		// tratando subestados	
		// esse subestado acontece quando o player entra na area de vitoria mas ainda não tem os cristais suficientes. 
		// Dessa forma, o player fica no subestado de MSG_CRISTAIS (mensagem dos cristais), o que faz um texto
		// aparecer na tela.
		// Essa foi a maneira que achamos para mostrar mensagens na tela sem utilizar delays. Tal tecnica é utilizada
		// em outras partes do código como no estado INVALIDO, por exemplo.
		if (player.subestado == MSG_CRISTAIS){
			
			snprintf(mincristalbuffer, 100, "Cristais insuficientes(%d necessarios)", player.min_cristais - player.cristais);
			DrawText("Cristais insuficientes(3 necessarios)", 350, 50, 40, MAROON);	
			if (mapa.matrix[player.posy][player.posx] != 'S'){
				player.subestado = NORMAL;
			}
		}

		
		//texto de status do jogo
		snprintf(turnobuffer, MAX_STRING, "Turno: %d", player.turno);
		snprintf(cristalbuffer, MAX_STRING, "Cristais %d/%d", player.cristais, player.min_cristais);
		snprintf(energiabuffer, MAX_STRING, "Energia %d/%d", player.energia, player.max_energia);

		DrawText(turnobuffer, 40, 50, 40, BLACK);
		DrawText(cristalbuffer, 1130, 10, 40, BLACK); 
		DrawText(energiabuffer, 1130, 50, 40, BLACK);

		 EndDrawing();

        	//----------------------------------------------------------------------------------
    	}

	// De-Initialization
	//--------------------------------------------------------------------------------------
	CloseWindow();        // Close window and OpenGL context
	//--------------------------------------------------------------------------------------

	return 0;
}
