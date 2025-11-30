#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5

//----------------------------------------------------
// ESTRUTURA DA FILA (fila circular)
//----------------------------------------------------
typedef struct {
    int dados[MAX];
    int inicio;
    int fim;
    int tamanho;
} Fila;

void iniciarFila(Fila *f) {
    f->inicio = 0;
    f->fim = -1;
    f->tamanho = 0;
}

int filaCheia(Fila *f) {
    return f->tamanho == MAX;
}

int filaVazia(Fila *f) {
    return f->tamanho == 0;
}

void enfileirar(Fila *f, int valor) {
    if (filaCheia(f)) {
        printf("Fila cheia! Não é possível adicionar a peça.\n");
        return;
    }
    f->fim = (f->fim + 1) % MAX;
    f->dados[f->fim] = valor;
    f->tamanho++;
}

int desenfileirar(Fila *f) {
    if (filaVazia(f)) {
        printf("Fila vazia! Não há peça para jogar.\n");
        return -1;
    }
    int valor = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % MAX;
    f->tamanho--;
    return valor;
}

void exibirFila(Fila *f) {
    if (filaVazia(f)) {
        printf("Fila vazia!\n");
        return;
    }

    printf("Fila de próximas peças: ");
    int i = f->inicio;
    for (int c = 0; c < f->tamanho; c++) {
        printf("[%d] ", f->dados[i]);
        i = (i + 1) % MAX;
    }
    printf("\n");
}

//----------------------------------------------------
// ESTRUTURA DA PILHA
//----------------------------------------------------
typedef struct {
    int dados[MAX];
    int topo;
} Pilha;

void iniciarPilha(Pilha *p) {
    p->topo = -1;
}

int pilhaCheia(Pilha *p) {
    return p->topo == MAX - 1;
}

int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

void empilhar(Pilha *p, int valor) {
    if (pilhaCheia(p)) {
        printf("Pilha cheia! Não é possível reservar mais peças.\n");
        return;
    }
    p->dados[++p->topo] = valor;
}

int desempilhar(Pilha *p) {
    if (pilhaVazia(p)) {
        printf("Pilha vazia! Não há peça reservada.\n");
        return -1;
    }
    return p->dados[p->topo--];
}

void exibirPilha(Pilha *p) {
    if (pilhaVazia(p)) {
        printf("Pilha vazia!\n");
        return;
    }

    printf("Pilha de peças reservadas: ");
    for (int i = p->topo; i >= 0; i--) {
        printf("[%d] ", p->dados[i]);
    }
    printf("\n");
}

//----------------------------------------------------
// INTEGRAÇÃO FILA <-> PILHA
//----------------------------------------------------
void reservarPeça(Fila *fila, Pilha *pilha) {
    if (filaVazia(fila)) {
        printf("Não há peça na fila para reservar!\n");
        return;
    }
    int p = desenfileirar(fila);
    empilhar(pilha, p);
    printf("Peça %d reservada!\n", p);
}

void recuperarPeça(Fila *fila, Pilha *pilha) {
    if (pilhaVazia(pilha)) {
        printf("Não há peça reservada!\n");
        return;
    }
    int p = desempilhar(pilha);
    enfileirar(fila, p);
    printf("Peça %d retornou para a fila!\n", p);
}

//----------------------------------------------------
// MENU
//----------------------------------------------------
int main() {
    Fila fila;
    Pilha pilha;

    iniciarFila(&fila);
    iniciarPilha(&pilha);

    int opc, valor;

    do {
        printf("\n===== TETRIS STACK =====\n");
        printf("1 - Inserir peça na fila\n");
        printf("2 - Jogar peça (remover da fila)\n");
        printf("3 - Reservar peça (fila -> pilha)\n");
        printf("4 - Recuperar peça (pilha -> fila)\n");
        printf("5 - Exibir fila\n");
        printf("6 - Exibir pilha\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opc);

        switch (opc) {
            case 1:
                printf("Digite o número da peça: ");
                scanf("%d", &valor);
                enfileirar(&fila, valor);
                break;

            case 2:
                valor = desenfileirar(&fila);
                if (valor != -1)
                    printf("Peça jogada: %d\n", valor);
                break;

            case 3:
                reservarPeça(&fila, &pilha);
                break;

            case 4:
                recuperarPeça(&fila, &pilha);
                break;

            case 5:
                exibirFila(&fila);
                break;

            case 6:
                exibirPilha(&pilha);
                break;
        }

    } while (opc != 0);

    return 0;
}
