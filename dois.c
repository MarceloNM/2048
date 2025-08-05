#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
// linux #include <termios.h>
// linux #include <unistd.h>
#include <time.h>
#include <locale.h>
#include <math.h>

#define COLUNADUPLA 186 // '║'   // 186
#define LINHADUPLA 205 // '═'    // 205
#define CRUZSIMPLES 197 // '┼'    // 197
#define COLUNASIMPLES 179 // '│'  // 179
#define LINHASIMPLES 196 // '─'   // 196
#define CANTOINFDIRD 188 // '╝'   // 188
#define CANTOSUPDIRD 187 // '╗'  // 187   
#define CANTOSUPESQD 201 // '╔'   // 201 
#define CANTOINFESQD 200 // '╚'   // 200

#define TABULEIRO 16
#define LINHA 4


typedef struct estado{
  char nome[20];
  int sumpontos;
  int maxpontos;
  char mancha[TABULEIRO+2]; 
} Estado;

// int jogo[TABULEIRO];  // array global com estado do jogo
int jogo[LINHA][LINHA];   // matriz global com estado do jogo
int vazio[TABULEIRO];
int cores[] = {100,37,36,35,34,33,32,31,106,105,104,103,102,101,46,45,41};

Estado este;


void linhad(void) {
    for (int i = 1; i < 24; i++) {
      printf("%c",LINHADUPLA); 
    }
}
void linhas(void) {
    for (int i = 1; i < 24; i++) {
      printf("%c",LINHASIMPLES); 
    }
}
void linhasv(void) {
    for (int i = 1; i < 4; i++) {
      printf("     %c", COLUNASIMPLES); 
    }
}
void linhav(void) {
    for (int i = 1; i < 24; i++) {
      if (i %6) printf("%c", LINHASIMPLES);
      else printf("%c", CRUZSIMPLES); 
    }
}


void quadro(void) {
    // system("clear");
    // linux printf("\e[H\e[2J");
    printf("\033[H\033[2J");       // limpa o ecrã
/*    printf("-------------------------");
    printf("\n|     |     |     |     |");
    printf("\n-------------------------");
    printf("\n|     |     |     |     |");
    printf("\n-------------------------");
    printf("\n|     |     |     |     |");
    printf("\n-------------------------");
    printf("\n|     |     |     |     |");
    printf("\n-------------------------\n"); */

    printf("%c", CANTOSUPESQD);
    linhad();
    printf("%c", CANTOSUPDIRD);
    for (int i = 2; i < 5; i++) {
      printf("\n%c", COLUNADUPLA);
      linhasv();
      printf("     %c", COLUNADUPLA);
      printf("\n%c", COLUNADUPLA);
      linhav();
      printf("%c", COLUNADUPLA);
    }
    printf("\n%c", COLUNADUPLA);
    linhasv();
    printf("     %c", COLUNADUPLA);
    printf("\n%c", CANTOINFESQD);
    linhad();
    printf("%c", CANTOINFDIRD);
} 

void copiaStr(char* dest, char* orig) {
  int i = 0;
  do {
    dest[i] = orig[i];
    i++;
  } while (orig[i] != '\0');
}

void lerEstado(void) {
  copiaStr(este.nome, "Miguel");
  este.sumpontos = 0;
  este.maxpontos = 0;
  copiaStr(este.mancha, "0000000000000000"); // mudar para binário
  // printf("Nome: %s %s", este.nome, este.mancha);   // teste
  printf("\033[11;2HNome: %s", este.nome);   // teste
}

int comparaMancha(char* m0, char* m1) {
  int iguais = 1;
  int i = 0;
  do {
    iguais = m0[i] == m1[i];
    i++;
  } while (m0[i] != '\0' && iguais);
  return iguais;
}

void manchar(void) {
  int l, c;
  for (int i = 0; i < TABULEIRO; i++) {
    l = i /4;
    c = i %4;
    este.mancha[i] = jogo[l][c] > 0 ? '1' : '0';
    if (jogo[l][c] > este.maxpontos) este.maxpontos = jogo[l][c];
  }
}

int q248(void){  // probabilidade de '4' 10 %; '2' 90%
  int sorte;
  sorte = rand() % 100;
  sorte = sorte > 90 ? 4 : 2;
  return sorte;
}

void sorteio(int inicio){
  int nvazios = 0, l, c;
  int sorte;      // sorte tem o número a colocar no tabuleiro (2, 4 ou 8)
  int psort;      // psorte tem a posição onde o número sorteado vai ser colocado
  for (int i = 0; i < TABULEIRO; i++) {
    l = i/4;
    c = i%4;
    if (jogo[l][c] == 0) {
      vazio[nvazios] = i;     // posição vazia do quadro
      nvazios++;              // nº de posições vazias do quadro
    }
  }
  sorte = q248();
  este.sumpontos += sorte;
  psort = rand() % nvazios;
  este.mancha[psort] = '1';
  l = vazio[psort] /4;
  c = vazio[psort] %4;
  jogo[l][c] = sorte;
  if (inicio) {           // no início são precisos dois números
    // sorte = q248();
    sorteio(0);
  } 
}

void coloca(int linha, int coluna) {
  // int l = 2 + 2*(pos/4);
  // int c = 2 + 6*(pos%4);
  // printf("\033[%d;%dH%5d",l,c,jogo[pos]);
  int l = 2 + 2*linha;
  int c = 2 + 6*coluna;
  int cor;
  if (jogo[linha][coluna] == 0) printf("\033[%d;%dH%s", l, c, "     ");
  else {
    cor = log2(jogo[linha][coluna]);
    printf("\033[%dm", cores[cor]);
    printf("\033[%d;%dH%5d", l, c, jogo[linha][coluna]);
    printf("\033[0m");
  }
}

void preencheQuadro(void) {
  //for (int i = 0; i < TABULEIRO; i++) {
  //  coloca(i);
  // }
  for (int i = 0; i < LINHA; i++)
    for (int j = 0; j < LINHA; j++)
      //if (jogo[j][i] > 0) coloca(j, i);
      coloca(j, i);
  
  // printf("\033[10;1Hmancha: %s", este.mancha);  // teste
}

void iniciaJogo(void) {
//    jogo[0] = 2;
//    for (int i = 1; i < TABULEIRO; i++) jogo[i] = 0;
  for (int i = 0; i < LINHA; i++)
    for (int j = 0; j < LINHA; j++)
      jogo[j][i] = 0;
    sorteio(1);
//  sorteio(1);
  quadro();
  preencheQuadro();
}

void ecompacta(int l) {
  for (int j = 0; j < LINHA; j++) {  // para todas as colunas à esquerda da primeira
    for (int k = j; k < LINHA; k++) {
      if (jogo[l][j] == 0) {    // se há um buraco todas as colunas passam à esquerda
        for (int o = j; o < LINHA; o++)
          jogo[l][o] = jogo[l][o+1];
        jogo[l][LINHA-1] = 0;
      }
    } 
  }
}

void esquerda() {
  for (int l = 0; l < LINHA; l++) {  // para cada linha de todas
    ecompacta(l);
    if (jogo[l][0] == jogo[l][1]) {   // da esquerda para a direita
      jogo[l][0] += jogo[l][1];
      jogo[l][1] = 0;
    } else if (jogo[l][1] == jogo[l][2]){
      jogo[l][1] += jogo[l][2];
      jogo[l][2] = 0;
    }
    if (jogo[l][2] == jogo[l][3]) {
      jogo[l][2] += jogo[l][3];
      jogo[l][3] = 0;
    }
    ecompacta(l);
  }
}

void dcompacta(int l) {
  for (int j = LINHA -1; j > 0; j--) {  // para todas as colunas à direita da primeira
    for (int k = j; k > 0; k--) {
      if (jogo[l][j] == 0) {    // se há um buraco todas as colunas passam à direita
        for (int o = j; o > 0; o--)
          jogo[l][o] = jogo[l][o-1];
        jogo[l][0] = 0;
      }
    } 
  }
}

void direita() {
  for (int l = 0; l < LINHA; l++) {  // para cada linha de todas
    dcompacta(l);
    if (jogo[l][3] == jogo[l][2]) {   // da direita para a esquerda
      jogo[l][3] += jogo[l][2];
      jogo[l][2] = 0;
    } else if (jogo[l][2] == jogo[l][1]){
      jogo[l][2] += jogo[l][1];
      jogo[l][1] = 0;
    }
    if (jogo[l][1] == jogo[l][0]) {
      jogo[l][1] += jogo[l][0];
      jogo[l][0] = 0;
    }
    dcompacta(l);
  }
}

void ccompacta(int c){
  for (int j = 0; j < LINHA; j++) {  // para todas as cocunas à esquerda da primeira
    for (int k = j; k < LINHA; k++) {
      if (jogo[j][c] == 0) {    // se há um buraco todas as cocunas passam à esquerda
        for (int o = j; o < LINHA; o++)
          jogo[o][c] = jogo[o+1][c];
        jogo[LINHA-1][c] = 0;
      }
    } 
  }
}

void cima() {
  for (int c = 0; c < LINHA; c++) {  // para cada cinha de todas
    ccompacta(c);
    if (jogo[0][c] == jogo[1][c]) {   // da esquerda para a direita
      jogo[0][c] += jogo[1][c];
      jogo[1][c] = 0;
    } else if (jogo[1][c] == jogo[2][c]){
      jogo[1][c] += jogo[2][c];
      jogo[2][c] = 0;
    }
    if (jogo[2][c] == jogo[3][c]) {
      jogo[2][c] += jogo[3][c];
      jogo[3][c] = 0;
    }
    ccompacta(c);
  }
}

void bcompacta(int c){
  for (int j = LINHA -1; j > 0; j--) {  // para todas as colunas à direita da primeira
    for (int k = j; k > 0; k--) {
      if (jogo[j][c] == 0) {    // se há um buraco todas as colunas passam à direita
        for (int o = j; o > 0; o--)
          jogo[o][c] = jogo[o-1][c];
        jogo[0][c] = 0;
      }
    } 
  }
}

void baixo() {
  for (int c = 0; c < LINHA; c++) {  // para cada linha de todas
    bcompacta(c);
    if (jogo[3][c] == jogo[2][c]) {   // da direita para a esquerda
      jogo[3][c] += jogo[2][c];
      jogo[2][c] = 0;
    } else if (jogo[2][c] == jogo[1][c]){
      jogo[2][c] += jogo[1][c];
      jogo[1][c] = 0;
    }
    if (jogo[1][c] == jogo[0][c]) {
      jogo[1][c] += jogo[0][c];
      jogo[0][c] = 0;
    }
    bcompacta(c);
  }
}

void mostra(void){  // teste
  // printf("mostrado");
  for (int i = 0; i < LINHA; i++)
    for (int j = 0; j < LINHA; j++)
      printf("%d ", jogo[j][i]);
  
}


int main(void){
    // setlocale(LC_ALL, "");
    // linux struct termios oldt, newt;   // para iludir o terminal
    srand(time(NULL));

    iniciaJogo();

    int continuar = 1, salta = 0;
    char y = ' ';
    int l = 4;
    int c = 4;
    char manchaAntes[TABULEIRO+2]; 
    printf("\033[?25l");    // desativa o cursor - para manter
    lerEstado();  // carrega dados iniciais do jogo 
    do {
        // Salva as configurações atuais do terminal
        // linux tcgetattr(STDIN_FILENO, &oldt);
        // linux newt = oldt;
        // Muda para o modo raw
        // linux newt.c_lflag &= ~(ICANON | ECHO);
        // linux tcsetattr(STDIN_FILENO, TCSANOW, &newt);

        //system("stty -echo");
        // linux y = getchar();
        y = _getch();
        //system("stty echo");

        // Restaura as configurações originais do terminal
        // linux tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        switch (y){
            case '0':       // sair
            continuar = 0;
            break;
            case '1':       // teste
            preencheQuadro();
            break;
            case '2':       // teste
            printf("iniciado");
            mostra();
            iniciaJogo();
            break;
            case '3':       // teste
            sorteio(1);
            break;
            case '4':       // teste
            lerEstado();
            break;
            case '5':       // teste
            manchar();
            break;
            // linux case 'a': case 'D':      // esquerda
            case 'a': case 75:      // esquerda
            esquerda();
            break;
            // linux case 's': case 'C':      // direita
            case 's': case 77:      // direita
            direita();
            break;
            // linux case 'w': case 'A':      // cima
            case 'w': case 72:      // cima
            cima();
            break;
            // linux case 'z': case 'B':      // baixo
            case 'z': case 80:      // baixo
            baixo();
            break;
            default:
              // printf("nada disso...");
              salta = 1;  // necessário no linux, inútil no windows
            break;
        }
        // printf("\033[%d;%dH",l,c);
        // printf("%c ", y);
        if (salta) salta = 0;
        else {
          manchar();
          if (comparaMancha(este.mancha, manchaAntes) == 0) sorteio(0);
          preencheQuadro();
          manchar();
          if (este.maxpontos == 2048) printf("Ganhou!!!!!");
          copiaStr(manchaAntes, este.mancha);
        }
    } while (continuar);
    printf("\033[?25h");  // ativa o cursor - para manter
    return 0;
}
