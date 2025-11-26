#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILA_CAP 5
#define PILHA_CAP 3

// Struct Peca com os campos: tipo (char) e id (int).
typedef struct {
    char tipo; // Ex: 'I', 'O', 'T', 'S', 'Z', 'J', 'L'
    int id;
} Peca;

/* -------------------------
   FILA CIRCULAR (cap 5)
   ------------------------- */
typedef struct {
    Peca dados[FILA_CAP];
    int front;   // índice do elemento da frente
    int rear;    // índice onde será inserido o próximo elemento
    int count;   // quantidade atual
} Fila;

void inicializarFila(Fila* f) {
    f->front = 0;
    f->rear = 0;
    f->count = 0;
}

int filaVazia(Fila* f) {
    return f->count == 0;
}

int filaCheia(Fila* f) {
    return f->count == FILA_CAP;
}

int enqueue(Fila* f, Peca p) {
    if (filaCheia(f)) return 0;
    f->dados[f->rear] = p;
    f->rear = (f->rear + 1) % FILA_CAP;
    f->count++;
    return 1;
}

int dequeue(Fila* f, Peca* out) {
    if (filaVazia(f)) return 0;
    *out = f->dados[f->front];
    f->front = (f->front + 1) % FILA_CAP;
    f->count--;
    return 1;
}

void mostrarFila(Fila* f) {
    printf("Fila (frente -> fim) [count=%d]:\n", f->count);
    if (filaVazia(f)) {
        printf("  <vazia>\n");
        return;
    }
    int idx = f->front;
    for (int i = 0; i < f->count; i++) {
        Peca p = f->dados[idx];
        printf("  [%d] id:%d tipo:%c\n", i + 1, p.id, p.tipo);
        idx = (idx + 1) % FILA_CAP;
    }
}

/* -------------------------
   PILHA LINEAR (cap 3)
   ------------------------- */
typedef struct {
    Peca dados[PILHA_CAP];
    int topo; // índice do próximo slot livre (topo == 0 => vazia)
} Pilha;

void inicializarPilha(Pilha* s) {
    s->topo = 0;
}

int pilhaVazia(Pilha* s) {
    return s->topo == 0;
}

int pilhaCheia(Pilha* s) {
    return s->topo == PILHA_CAP;
}

int push(Pilha* s, Peca p) {
    if (pilhaCheia(s)) return 0;
    s->dados[s->topo++] = p;
    return 1;
}

int pop(Pilha* s, Peca* out) {
    if (pilhaVazia(s)) return 0;
    *out = s->dados[--s->topo];
    return 1;
}

void mostrarPilha(Pilha* s) {
    printf("Pilha (topo -> base) [count=%d]:\n", s->topo);
    if (pilhaVazia(s)) {
        printf("  <vazia>\n");
        return;
    }
    for (int i = s->topo - 1, pos = 0; i >= 0; i--, pos++) {
        Peca p = s->dados[i];
        printf("  [%d] id:%d tipo:%c\n", pos + 1, p.id, p.tipo);
    }
}

/* -------------------------
   Geração automática de peças
   - tipo aleatório entre 7 tipos clássicos
   - id sequencial
   ------------------------- */
char tipos_validos[] = { 'I','O','T','S','Z','J','L' };
int proximo_id = 1;

Peca gerarPeca() {
    Peca p;
    int idx = rand() % (sizeof(tipos_validos) / sizeof(tipos_validos[0]));
    p.tipo = tipos_validos[idx];
    p.id = proximo_id++;
    return p;
}

/* -------------------------
   Operações avançadas pedidas
   4 - Trocar peça da frente da fila com o topo da pilha
   5 - Trocar os 3 primeiros da fila com as 3 peças da pilha
   ------------------------- */

   /* Troca direta entre frente da fila (se existir) e topo da pilha (se existir) */
int trocarFrenteComTopo(Fila* f, Pilha* s) {
    if (filaVazia(f)) {
        printf("Operação inválida: fila vazia.\n");
        return 0;
    }
    if (pilhaVazia(s)) {
        printf("Operação inválida: pilha vazia.\n");
        return 0;
    }
    // índice do topo atual na pilha é s->topo - 1
    int idxTopo = s->topo - 1;
    Peca tmp = f->dados[f->front];
    f->dados[f->front] = s->dados[idxTopo];
    s->dados[idxTopo] = tmp;
    return 1;
}

/* Troca os 3 primeiros da fila (em ordem de frente) com as 3 peças da pilha (topo->base) */
/* Requisitos: pilha deve ter exatamente 3 peças e fila ao menos 3. */
int trocarTres(Fila* f, Pilha* s) {
    if (s->topo != 3) {
        printf("Operação inválida: pilha deve ter exatamente 3 peças (tem %d).\n", s->topo);
        return 0;
    }
    if (f->count < 3) {
        printf("Operação inválida: fila deve ter ao menos 3 peças (tem %d).\n", f->count);
        return 0;
    }
    // Vamos trocar: fila[front + 0,1,2] (circular) com s->dados[2,1,0] (topo->base)
    for (int i = 0; i < 3; i++) {
        int idxFila = (f->front + i) % FILA_CAP;
        int idxPilha = (s->topo - 1) - i; // 2,1,0
        Peca tmp = f->dados[idxFila];
        f->dados[idxFila] = s->dados[idxPilha];
        s->dados[idxPilha] = tmp;
    }
    return 1;
}

/* -------------------------
   MAIN: menu e fluxo solicitado
   - Manter fila sempre com 5 peças (repondo após remoções)
   ------------------------- */
int main() {
    srand((unsigned)time(NULL));

    Fila fila;
    Pilha pilha;
    inicializarFila(&fila);
    inicializarPilha(&pilha);

    // preencher fila inicialmente com 5 peças geradas automaticamente
    for (int i = 0; i < FILA_CAP; i++) {
        Peca p = gerarPeca();
        enqueue(&fila, p);
    }

    int opcao;
    Peca temp;

    do {
        printf("\n===== DESAFIO TETRIS STACK =====\n");
        mostrarFila(&fila);
        mostrarPilha(&pilha);
        printf("\nMenu:\n");
        printf(" 1 - Jogar peça (remover da frente)\n");
        printf(" 2 - Enviar peça da fila para a reserva (pilha)\n");
        printf(" 3 - Usar peça da reserva (remover do topo da pilha)\n");
        printf(" 4 - Trocar peça da frente da fila com o topo da pilha\n");
        printf(" 5 - Trocar os 3 primeiros da fila com as 3 da pilha\n");
        printf(" 0 - Sair\n");
        printf("Escolha: ");
        if (scanf("%d", &opcao) != 1) {
            // limpar entrada inválida
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("Entrada inválida. Digite um número.\n");
            continue;
        }

        switch (opcao) {
        case 1:
            // Jogar peça: remover da frente (dequeue) e repondo com nova peça
            if (dequeue(&fila, &temp)) {
                printf("Você jogou a peça id:%d tipo:%c\n", temp.id, temp.tipo);
                // após remoção, sempre inserir uma nova peça ao final da fila
                Peca nova = gerarPeca();
                if (!enqueue(&fila, nova)) {
                    // idealmente não acontece pois mantemos espaço, mas tratar
                    printf("Erro ao repor peça na fila (fila cheia).\n");
                }
                else {
                    printf("Nova peça gerada e adicionada ao fim: id:%d tipo:%c\n", nova.id, nova.tipo);
                }
            }
            else {
                printf("Fila vazia. Nada para jogar.\n");
            }
            break;

        case 2:
            // Enviar peça da frente da fila para a pilha (reserva)
            if (filaVazia(&fila)) {
                printf("Não há peças na fila para enviar.\n");
            }
            else if (pilhaCheia(&pilha)) {
                printf("A pilha de reserva está cheia. Não é possível empilhar.\n");
            }
            else {
                // remover da frente da fila e push na pilha
                if (dequeue(&fila, &temp)) {
                    if (push(&pilha, temp)) {
                        printf("Peça enviada para a reserva: id:%d tipo:%c\n", temp.id, temp.tipo);
                        // repor a fila com nova peça para manter sempre 5
                        Peca nova = gerarPeca();
                        if (!enqueue(&fila, nova)) {
                            printf("Erro ao repor peça na fila (fila cheia).\n");
                        }
                        else {
                            printf("Nova peça gerada e adicionada ao fim: id:%d tipo:%c\n", nova.id, nova.tipo);
                        }
                    }
                    else {
                        // se push falhar, reinserir de volta na frente (inserção na frente exige cuidado)
                        // Como fila é circular e perdemos front, precisamos reinserir: simplificar re-enqueue
                        // Aqui é improvável porque checamos pilhaCheia antes.
                        printf("Erro: não foi possível empilhar. Recolocando peça na fila.\n");
                        enqueue(&fila, temp); // tenta recolocar no final
                    }
                }
            }
            break;

        case 3:
            // Usar peça da reserva (pop)
            if (pop(&pilha, &temp)) {
                printf("Usou peça da reserva: id:%d tipo:%c\n", temp.id, temp.tipo);
                // NÃO repor a fila aqui porque usar da reserva não remove da fila.
            }
            else {
                printf("Pilha vazia. Não há peça de reserva para usar.\n");
            }
            break;

        case 4:
            // Trocar peça da frente com o topo da pilha
            if (trocarFrenteComTopo(&fila, &pilha)) {
                printf("Troca realizada entre frente da fila e topo da pilha.\n");
            }
            break;

        case 5:
            // Trocar 3 primeiros da fila com 3 da pilha
            if (trocarTres(&fila, &pilha)) {
                printf("Troca dos 3 primeiros da fila com as 3 peças da pilha realizada.\n");
            }
            break;

        case 0:
            printf("Saindo...\n");
            break;

        default:
            printf("Opção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}
