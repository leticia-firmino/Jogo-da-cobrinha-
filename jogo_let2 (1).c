#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <windows.h>
#include <conio.h>

#define LARGURA 50
#define ALTURA  14
#define PAREDE  '#'
#define MACA    '@'
#define CABECA  'O'
#define CORPO   'o'

//Aqui é a matriz onde tudo será desenhado antes de ser printado na tela
char telaJogo[ALTURA][LARGURA + 1]; //o +1 é por causa do \0 do final

// Labirinto com paredes nas bordas e espaço no meio
char labirinto[ALTURA][LARGURA + 1] = 
{
    "##################################################",
    "#                                                #",
    "#                                                #",
    "#                                                #",
    "#                                                #",
    "#                                                #",
    "#                                                #",
    "#                                                #",
    "#                                                #",
    "#                                                #",
    "#                                                #",
    "#                                                #",
    "#                                                #",
    "##################################################"
};

//cobrinha => lista simplesmente encadeada
//representa a posição no jogo
struct sPOS
{
    int lin, col;
};

//essa estrutura é p/ um pedaço de cobra
struct sNODE {
    struct sPOS pos; //posição do pedaço da cobra
    struct sNODE *prox; //ponteiro para o próximo nó
};

struct sNODE *cobrinha = NULL; //ponteiro pra cabeça da cobra, como ta NULL, a cobra não existe ainda
struct sPOS maca;//guarda a posição da maçâ
int dlin = 0, dcol = 1;  //direção inicial

//Cria e retorna um novo nó com a posição passada
struct sNODE* novoNo(int lin, int col) { //retorna ponteiro p/ nó
    struct sNODE *n = malloc(sizeof(struct sNODE));
    n->pos.lin = lin;
    n->pos.col = col;
    n->prox = NULL; //inicialmete n se liga a ninguém, mas dps vai se ligar a cabeça pelo"pushCabeça"
    return n;
}

//coloca a cabeça da cobra(um novo segmento no começo)
void pushCabeca(int lin, int col){
    struct sNODE *n = novoNo(lin, col);
    n->prox = cobrinha; //faz a ligação do novo nó na antiga cabeça
    cobrinha = n;
}

//função para remover o último nó(a cauda), para a cobra não crescer infinitamente 
void popRabo(void) {
    if (!cobrinha) return;
    if (!cobrinha->prox) {
        free(cobrinha);
        cobrinha = NULL;
        return;
    }// se tiver só um nó ele libera e define cobrinha = NULL
    struct sNODE *p = cobrinha;
    while (p->prox->prox) p = p->prox;
    free(p->prox);
    p->prox = NULL;
}

//Percorre toda a lista e retorna 1 se algum segmento ocupa a linha ou a coluana, caso contrário 0
int posCobra(int lin, int col) {
    for (struct sNODE *p = cobrinha; p; p = p->prox)
        if (p->pos.lin == lin && p->pos.col == col) return 1;
    return 0;
}

//cria a "segunda tela",copianda cada elemento 
void copiarLabirintoParaTela(void) {
    for (int i = 0; i < ALTURA; i++) //percorre todas as linhas do tabuleiro
        strcpy(telaJogo[i], labirinto[i]); //copia uma string inteira
}

//coloca o @ na posição da maçã
void desenharMacaNaTela(void) {
    telaJogo[maca.lin][maca.col] = MACA;
}

//coloca a cobra na tela
void desenharCobraNaTela(void) {
    if (!cobrinha) return; //verificar se existe cobra
    //cobrinha->pos é a posição da cabeça no tabuleiro
    telaJogo[cobrinha->pos.lin][cobrinha->pos.col] = CABECA;// substitui o caractere do frame naquela posição pelo símbolo da cabeça
    for (struct sNODE *p = cobrinha->prox; p; p = p->prox)
        telaJogo[p->pos.lin][p->pos.col] = CORPO; //para cada segmento do corpo, marca o frame com o caractere de corpo
}

//limpa a tela e mostra o conteúdo atualizado
void imprimirTela(void) {
    for (int i = 0; i < 50; i++) printf("\n"); // “limpa” a tela
    for (int i = 0; i < ALTURA; i++)
        puts(telaJogo[i]); //função da biblioteca <stdio.h>. imprime a string passada como argumento no console
}

//gera uma nova posição para a maçã em um local livre
void gerarMaca(void) {
    int lin, col;
    do {
        //o rand gera um número aleatório
        lin = 1 + rand() % (ALTURA - 2); 
        col = 1 + rand() % (LARGURA - 2);
        //esse jeito de colocar evita que a maça ou a cobra fique em cima das paredes
        //o while repete o sorteio até não sair parede ou não esteja ocupada pela cobra
    } while (labirinto[lin][col] == PAREDE || posCobra(lin, col));
    maca.lin = lin;
    maca.col = col;
}

//coloca a cobra no centro da tela
void inicializarCobra(void) {
    //posiciona a cabeça da cobra no centro da tela
    int lin = ALTURA / 2;
    int col = LARGURA / 2;
    pushCabeca(lin, col); //cria um novo nó que é colocado na frente da lista(a cabeça)
    pushCabeca(lin, col - 1); //próximo segmento imediatamente à esquerda da cabeça
    pushCabeca(lin, col - 2); 
}

//lógica principal do jogo
int atualizarLogica(void) {
    int nlin = cobrinha->pos.lin + dlin;
    int ncol = cobrinha->pos.col + dcol;
    //nlin e ncol: nova posição da cabeça depois de andar.
    //dlin e dcol: direção atual da cobra

    if (labirinto[nlin][ncol] == PAREDE || posCobra(nlin, ncol))
        return 0; //é uma parede (#) ou algum segmento da cobra (posEhCobra()), o jogo acaba a cobra morre

    int comeu = (nlin == maca.lin && ncol == maca.col);//se a cabeça coincidir com a maça vai ser verdadeira(1)
    pushCabeca(nlin, ncol);//faz a cobra andar, criando um novo nó
    if (!comeu) popRabo();
    else gerarMaca(); // se comeu a maça não remove o rabo

    return 1;
}

//recebe uma tecla e converte a tecla e direção
void processarEntrada(char ent) {
    int ndlin = dlin, ndcol = dcol; //novas direções 
    //p mudar a direção
    if (ent == 'w') { ndlin = -1; ndcol = 0; } //cima
    else if (ent == 's') { ndlin = 1; ndcol = 0; } //baixo
    else if (ent == 'a') { ndlin = 0; ndcol = -1; }//esq
    else if (ent == 'd') { ndlin = 0; ndcol = 1; }//dir
    if (!(ndlin == -dlin && ndcol == -dcol)) {
        dlin = ndlin;
        dcol = ndcol;
    }
}

//função principal
int main() {
srand(time(NULL));

    // 1 - copiar labirinto

    while (1) {
    inicializarCobra();
    gerarMaca();
    copiarLabirintoParaTela();
    desenharMacaNaTela();
    desenharCobraNaTela();
    imprimirTela();
        if (_kbhit()) {
        char ent=_getch(); //lê comando
        if (ent == 'q') break; //encerra se digitar q

        // 2 - processar entrada
        
        processarEntrada(ent);
        }
        // 2.1-2.3 e 3 - atualizar jogo
        if (!atualizarLogica()) {
            printf("\nGame Over!\n");
            break;
        }

        // 4 - redesenhar
        copiarLabirintoParaTela();
        desenharMacaNaTela();
        desenharCobraNaTela();
        imprimirTela();
    
        Sleep(200);
    }

    while (cobrinha) popRabo(); //libera memória
    return 0;
}