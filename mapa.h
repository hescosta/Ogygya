#define MAPA_MAX 256

typedef struct Mapa{
	int alt;
	int larg;
	char matrix[MAPA_MAX][MAPA_MAX];
}Mapa;

void print_matrix(Mapa mapa);

void desenha_mapa(Mapa mapa);
