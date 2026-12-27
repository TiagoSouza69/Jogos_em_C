#ifndef FOGEFOGE_H
#define FOGEFOGE_H

#define CIMA 'w'
#define BAIXO 's'
#define DIREITA 'd'
#define ESQUERDA 'a'

#define HEROI '@'
#define VAZIO '.'
#define PAREDE_VERTICAL '|'
#define PAREDE_HORIZONTAL '-'
#define FANTASMA '^'
# define TESOURO '+'

int acabou();
void move(char direcao);
int ehdirecao(char direcao);
void fantasmas();

#endif // FOGEFOGE_H
