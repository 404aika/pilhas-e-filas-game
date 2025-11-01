#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5

// Códigos de cor ANSI
#define RESET   "\033[0m"
#define PINK    "\033[1;35m"

// Estrutura da peça
typedef struct {
    char tipo; // Ex: 'I', 'O', 'T', 'L', 'S'
} Peca;

// ---------------- FILA ----------------
typedef struct {
    Peca pecas[MAX];
    int inicio, fim, quantidade;
} Fila;

void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = -1;
    f->quantidade = 0;
}

int filaVazia(Fila *f) {
    return f->quantidade == 0;
}

int filaCheia(Fila *f) {
    return f->quantidade == MAX;
}

void enfileirar(Fila *f, Peca p) {
    if (filaCheia(f)) {
        printf("⚠️  A fila está cheia!\n");
        return;
    }
    f->fim = (f->fim + 1) % MAX;
    f->pecas[f->fim] = p;
    f->quantidade++;
    printf("✅ Peça %c adicionada à fila!\n", p.tipo);
}

Peca desenfileirar(Fila *f) {
    Peca p = {' '};
    if (filaVazia(f)) {
        printf("⚠️  A fila está vazia!\n");
        return p;
    }
    p = f->pecas[f->inicio];
    f->inicio = (f->inicio + 1) % MAX;
    f->quantidade--;
    printf("🧩 Peça %c removida da fila!\n", p.tipo);
    return p;
}

void exibirFila(Fila *f) {
    if (filaVazia(f)) {
        printf("Fila: [vazia]\n");
        return;
    }
    printf("Fila: ");
    int i, idx = f->inicio;
    for (i = 0; i < f->quantidade; i++) {
        printf("[%c] ", f->pecas[idx].tipo);
        idx = (idx + 1) % MAX;
    }
    printf("\n");
}

// ---------------- PILHA ----------------
typedef struct {
    Peca pecas[MAX];
    int topo;
} Pilha;

void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

int pilhaCheia(Pilha *p) {
    return p->topo == MAX - 1;
}

void empilhar(Pilha *p, Peca x) {
    if (pilhaCheia(p)) {
        printf("⚠️  A pilha está cheia!\n");
        return;
    }
    p->pecas[++p->topo] = x;
    printf(PINK "💗 Peça %c guardada na pilha!\n" RESET, x.tipo);
}

Peca desempilhar(Pilha *p) {
    Peca x = {' '};
    if (pilhaVazia(p)) {
        printf("⚠️  A pilha está vazia!\n");
        return x;
    }
    x = p->pecas[p->topo--];
    printf(PINK "💗 Peça %c retirada da pilha!\n" RESET, x.tipo);
    return x;
}

void exibirPilha(Pilha *p) {
    if (pilhaVazia(p)) {
        printf(PINK "Pilha: [vazia]\n" RESET);
        return;
    }
    printf(PINK "Pilha: " RESET);
    for (int i = p->topo; i >= 0; i--) {
        printf(PINK "[%c] " RESET, p->pecas[i].tipo);
    }
    printf("\n");
}

// ---------------- INTEGRAÇÃO ----------------
void trocarPeca(Fila *f, Pilha *p) {
    if (filaVazia(f) || pilhaVazia(p)) {
        printf("⚠️  Não é possível trocar — verifique se há peças na fila e na pilha.\n");
        return;
    }

    // troca o primeiro da fila com o topo da pilha
    Peca temp = f->pecas[f->inicio];
    f->pecas[f->inicio] = p->pecas[p->topo];
    p->pecas[p->topo] = temp;

    printf("🔄 Peça da pilha e da fila foram trocadas!\n");
}

// ---------------- MENU ----------------
int main() {
    Fila fila;
    Pilha pilha;
    inicializarFila(&fila);
    inicializarPilha(&pilha);

    int opcao;
    do {
        printf("\n=== 🎮 TETRIS STACK ===\n");
        printf("1. Inserir peça na fila\n");
        printf("2. Remover peça da fila\n");
        printf("3. Guardar peça na pilha (rosa)\n");
        printf("4. Recuperar peça da pilha\n");
        printf("5. Trocar peça entre fila e pilha\n");
        printf("6. Exibir estruturas\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        getchar(); // limpa buffer

        Peca p;
        switch(opcao) {
            case 1:
                printf("Digite o tipo da peça (letra): ");
                scanf(" %c", &p.tipo);
                enfileirar(&fila, p);
                break;
            case 2:
                desenfileirar(&fila);
                break;
            case 3:
                printf("Digite o tipo da peça para guardar: ");
                scanf(" %c", &p.tipo);
                empilhar(&pilha, p);
                break;
            case 4:
                desempilhar(&pilha);
                break;
            case 5:
                trocarPeca(&fila, &pilha);
                break;
            case 6:
                printf("\n--- Estruturas Atuais ---\n");
                exibirFila(&fila);
                exibirPilha(&pilha);
                break;
            case 0:
                printf("Encerrando o programa...\n");
                break;
            default:
                printf("Opção inválida!\n");
        }
    } while(opcao != 0);

    return 0;
}
