#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mapa.h"
#include "fogefoge.h"

void alocamapa(MAPA* m) {
	m->matriz = malloc(sizeof(char*) * m->linhas);
	if (m->matriz == NULL) {
		printf("Erro na alocacao de memoria do mapa\n");
		exit(1);
	}

	for (int i = 0; i < m->linhas; i++) {
		m->matriz[i] = malloc(sizeof(char) * (m->colunas + 1));
		if (m->matriz[i] == NULL) {
			printf("Erro na alocacao de memoria da linha %d\n", i);
			for (int j = 0; j < i; j++) {
				free(m->matriz[j]);
			}
			free(m->matriz);
			m->matriz = NULL;
			exit(1);
		}
	}
}

void copiamapa(MAPA* destino, MAPA* origem) {
	destino->linhas = origem->linhas;
	destino->colunas = origem->colunas;
	alocamapa(destino);
	for (int i = 0; i < origem->linhas; i++) {
		strcpy(destino->matriz[i], origem->matriz[i]);
	}
}

void lemapa(MAPA* m) {
	FILE* f = fopen("mapa.txt", "r");
	if (f == NULL) {
		printf("Erro na leitura do mapa\n");
		exit(1);
	}

	if (fscanf(f, "%d %d", &(m->linhas), &(m->colunas)) != 2 ||
	    m->linhas <= 0 || m->colunas <= 0) {
		printf("Formato invalido no cabecalho de mapa.txt\n");
		fclose(f);
		exit(1);
	}

	alocamapa(m);

	char formato[32];
	snprintf(formato, sizeof(formato), "%%%ds", m->colunas);

	for (int i = 0; i < m->linhas; i++) {
		if (fscanf(f, formato, m->matriz[i]) != 1) {
			printf("Erro ao ler linha %d de mapa.txt\n", i);
			fclose(f);
			liberamapa(m);
			exit(1);
		}
	}

	fclose(f);
}

void liberamapa(MAPA* m) {
	if (m->matriz == NULL) {
		return;
	}

	for (int i = 0; i < m->linhas; i++) {
		free(m->matriz[i]);
	}

	free(m->matriz);
	m->matriz = NULL;
}

void imprimemapa(MAPA* m) {
	for (int i = 0; i < m->linhas; i++) {
		printf("%s\n", m->matriz[i]);
	}
}

int encontramapa(MAPA* m, POSICAO* p, char c) {
	for (int i = 0; i < m->linhas; i++) {
		for (int j = 0; j < m->colunas; j++) {
			if (m->matriz[i][j] == c) {
				p->x = i;
				p->y = j;
				return 1;
			}
		}
	}
	return 0;
}

int ehvalida(MAPA* m, int x, int y) {
	if (x < 0 || x >= m->linhas) {
		return 0;
	}
	if (y < 0 || y >= m->colunas) {
		return 0;
	}
	return 1;
}

int ehvazia(MAPA* m, int x, int y) {
	return m->matriz[x][y] == VAZIO;
}

int treasure(MAPA* m, int x, int y) {
	return m->matriz[x][y] == TESOURO;
}

int ehpersonagem(MAPA* m, char personagem, int x, int y) {
	return m->matriz[x][y] == personagem;
}

int ehparede(MAPA* m, int x, int y) {
	return m->matriz[x][y] == PAREDE_VERTICAL ||
	       m->matriz[x][y] == PAREDE_HORIZONTAL;
}

int podeandar(MAPA* m, char personagem, int x, int y) {
	return ehvalida(m, x, y) &&
	       !ehparede(m, x, y) &&
	       !ehpersonagem(m, personagem, x, y) &&
	       (ehvazia(m, x, y) || treasure(m, x, y));
}

void andanomapa(MAPA* m, int xorigem, int yorigem, int xdestino, int ydestino) {
	char personagem = m->matriz[xorigem][yorigem];
	m->matriz[xdestino][ydestino] = personagem;
	m->matriz[xorigem][yorigem] = VAZIO;
}
