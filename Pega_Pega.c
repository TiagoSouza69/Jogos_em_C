#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "fogefoge.h"
#include "mapa.h"
#include "mapa.c"
#include "locale.h"

MAPA m;
POSICAO heroi;

int acabou() {
	POSICAO pos;

	int perdeu = !encontramapa(&m, &pos, HEROI);
	int ganhou = !encontramapa(&m, &pos, FANTASMA);

	return ganhou || perdeu;
}

int ehdirecao(char direcao) {
	return direcao == ESQUERDA ||
	       direcao == CIMA ||
	       direcao == BAIXO ||
	       direcao == DIREITA;
}

void move(char direcao) {
	if (!ehdirecao(direcao)) {
		return;
	}

	int proximox = heroi.x;
	int proximoy = heroi.y;

	switch (direcao) {
		case ESQUERDA:
			proximoy--;
			break;
		case CIMA:
			proximox--;
			break;
		case BAIXO:
			proximox++;
			break;
		case DIREITA:
			proximoy++;
			break;
	}

	if (!podeandar(&m, HEROI, proximox, proximoy)) {
		return;
	}
	
	if (treasure(&m, proximox, proximoy)){
		printf("Parabéns vc ganhou!!!", setlocale(LC_ALL,"Portuguese"));
		exit(0);
	}

	andanomapa(&m, heroi.x, heroi.y, proximox, proximoy);
	heroi.x = proximox;
	heroi.y = proximoy;
}

int praondefantasmavai(int xatual, int yatual, int* xdestino, int* ydestino) {
	int opcoes[4][2] = {
		{ xatual,     yatual + 1 },
		{ xatual + 1, yatual     },
		{ xatual,     yatual - 1 },
		{ xatual - 1, yatual     }
	};

	for (int i = 0; i < 10; i++) {
		int posicao = rand() % 4;

		if (podeandar(&m, FANTASMA, opcoes[posicao][0], opcoes[posicao][1])) {
			*xdestino = opcoes[posicao][0];
			*ydestino = opcoes[posicao][1];
			return 1;
		}
	}

	return 0;
}

void fantasmas() {
	MAPA copia;

	copiamapa(&copia, &m);

	for (int i = 0; i < copia.linhas; i++) {
		for (int j = 0; j < copia.colunas; j++) {
			if (copia.matriz[i][j] == FANTASMA) {
				int xdestino;
				int ydestino;

				if (praondefantasmavai(i, j, &xdestino, &ydestino)) {
					andanomapa(&m, i, j, xdestino, ydestino);
				}
			}
		}
	}

	liberamapa(&copia);
}

int main() {
	srand((unsigned int)time(NULL));

	lemapa(&m);
	encontramapa(&m, &heroi, HEROI);

	do {
		imprimemapa(&m);

		char comando;
		if (scanf(" %c", &comando) != 1) {
			break;
		}

		move(comando);
		fantasmas();
	} while (!acabou());

	liberamapa(&m);
	return 0;
}
