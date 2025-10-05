#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

int main() {
  srand(time(NULL));

  char palavras[45][10] = {"abacate", "garrafa", "teclado", "controle", "monitor", "mouse", "microfone", "tablet", "celular", "mousepad", "roteador", "arame", "cama", "cadeira", "cabeceira", "criado", "ventilador", "camiseta", "short", "tapete", "porta", "gaveta", "computador", "armario", "sapato", "moeda", "chinelo", "santo", "som", "caderno", "caneta", "impressora", "biblia", "mala", "talco", "prezepio", "espelho", "flor", "janela", "persiana", "braco", "fone", "videogame"};
  char *palavra_aleatoria = &palavras[rand() % (43 - 0 + 1) + 0][0];
  size_t palength = strlen(palavra_aleatoria);
  char palavra_escondida[palength];
  char letras_tentadas[26];
  int lettersTried = 0;
  int c;
  int tentativas = palength;

  for (int i = 0; i < palength; i++) {
    palavra_escondida[i] = '-';
  }

  while (1) {
    int tracos = 0;
    int acertou = 0;

    printf("Palavra: ");
    for (int i = 0; i < palength; i++) {
      if (isalpha(palavra_escondida[i]) || palavra_escondida[i] == '-') {
        printf("%c", palavra_escondida[i]);
      } 
    }
    printf("\n");
    printf("Tentativas: %d\n", tentativas);
    printf("Letras tentadas: ");
    for (int i = 0; i < lettersTried; i++) {
      printf("%c", letras_tentadas[i]);
    }
    printf("\n");

    printf("\nDigite um letra: ");
    c = getchar();
    printf("\n");

    while (getchar() != '\n');
    
    int tried = 0;
    for (int i = 0; i < 26; i++) {
      if (c == letras_tentadas[i]) {
        printf("Letra já tentada.\n");
        sleep(1);
        system("clear");
        continue;
      } else {
        tried++;
      }
    }
    
    if (tried > lettersTried) {
      letras_tentadas[lettersTried] = c;
      lettersTried++;
    }

    for (int i = 0; i < palength; i++) {
      if (c == palavra_aleatoria[i]) {
        palavra_escondida[i] = c;
        acertou = 1;
      }
    }

    if (acertou == 0) {
      tentativas--;
    }
    if (tentativas  <= 0) {
      printf("Você perdeu. A palavra era: %s\n", palavra_aleatoria);
      break;
    }

    for (int i = 0; i < palength; i++) {
      if (palavra_escondida[i] == '-') {
        tracos++;
      }
    }

    if (tracos == 0) {
      printf("Palavra: %s\n", palavra_aleatoria);
      printf("PARABÉNS!!! Você adivinhou \"%s\" e venceu o jogo!!!\n", palavra_aleatoria);
      break; 
    }

    system("clear");
  }


}
