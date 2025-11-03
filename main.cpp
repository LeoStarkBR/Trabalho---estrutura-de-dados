#include <stdio.h>
#include <stdlib.h>

/* ---------- ESTRUTURA DO NÓ ---------- */
typedef struct No {
    int valor;
    struct No* esq;
    struct No* dir;
    int altura;  // usado para calcular fator de balanceamento
} No;

/* ---------- FUNÇÕES BÁSICAS ---------- */

// altura do nó (NULL tem altura 0)
int altura(No* n) {
    if (n == NULL) return 0;
    return n->altura;
}

// maior entre dois inteiros (para recalcular alturas)
int max(int a, int b) {
    return (a > b) ? a : b;
}

// cria um novo nó com o valor
No* novoNo(int valor) {
    No* n = (No*) malloc(sizeof(No));
    n->valor  = valor;
    n->esq    = NULL;
    n->dir    = NULL;
    n->altura = 1; // nó novo nasce com altura 1
    return n;
}

/* ---------- ROTAÇÕES (AJUSTE AVL) ---------- */

// rotação simples para a direita
No* rotacaoDireita(No* y) {
    No* x  = y->esq;
    No* T2 = x->dir;

    x->dir = y;
    y->esq = T2;

    y->altura = 1 + max(altura(y->esq), altura(y->dir));
    x->altura = 1 + max(altura(x->esq), altura(x->dir));

    return x; // nova raiz desse pedaço
}

// rotação simples para a esquerda
No* rotacaoEsquerda(No* x) {
    No* y  = x->dir;
    No* T2 = y->esq;

    y->esq = x;
    x->dir = T2;

    x->altura = 1 + max(altura(x->esq), altura(x->dir));
    y->altura = 1 + max(altura(y->esq), altura(y->dir));

    return y; // nova raiz desse pedaço
}

/* ---------- BALANCEAMENTO ---------- */

// fator de balanceamento = altura(esq) - altura(dir)
int fator(No* n) {
    if (n == NULL) return 0;
    return altura(n->esq) - altura(n->dir);
}

/* ---------- INSERÇÃO ---------- */

No* inserir(No* raiz, int valor) {
    // 1) Inserção normal de ABB
    if (raiz == NULL) return novoNo(valor);

    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = inserir(raiz->dir, valor);
    } else {
        // valor duplicado? não insere (simplifica)
        return raiz;
    }

    // 2) Atualiza altura
    raiz->altura = 1 + max(altura(raiz->esq), altura(raiz->dir));

    // 3) Checa desbalanceamento e corrige (4 casos)
    int fb = fator(raiz);

    // Esquerda-Esquerda
    if (fb > 1 && valor < raiz->esq->valor)
        return rotacaoDireita(raiz);

    // Direita-Direita
    if (fb < -1 && valor > raiz->dir->valor)
        return rotacaoEsquerda(raiz);

    // Esquerda-Direita
    if (fb > 1 && valor > raiz->esq->valor) {
        raiz->esq = rotacaoEsquerda(raiz->esq);
        return rotacaoDireita(raiz);
    }

    // Direita-Esquerda
    if (fb < -1 && valor < raiz->dir->valor) {
        raiz->dir = rotacaoDireita(raiz->dir);
        return rotacaoEsquerda(raiz);
    }

    // sem rotação necessária
    return raiz;
}

/* ---------- REMOÇÃO ---------- */

// pega o nó com menor valor (vai sempre à esquerda)
No* menorNo(No* n) {
    No* atual = n;
    while (atual != NULL && atual->esq != NULL) {
        atual = atual->esq;
    }
    return atual;
}

No* remover(No* raiz, int valor) {
    if (raiz == NULL) return NULL;

    // 1) Remoção padrão ABB
    if (valor < raiz->valor) {
        raiz->esq = remover(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = remover(raiz->dir, valor);
    } else {
        // achou o nó a remover
        if (raiz->esq == NULL || raiz->dir == NULL) {
            // 0 ou 1 filho
            No* temp = (raiz->esq != NULL) ? raiz->esq : raiz->dir;
            if (temp == NULL) {
                // sem filhos
                free(raiz);
                return NULL;
            } else {
                // 1 filho: copia e libera
                *raiz = *temp;
                free(temp);
            }
        } else {
            // 2 filhos: pega sucessor (menor da direita)
            No* temp = menorNo(raiz->dir);
            raiz->valor = temp->valor;
            raiz->dir = remover(raiz->dir, temp->valor);
        }
    }

    // árvore pode ter ficado vazia
    if (raiz == NULL) return NULL;

    // 2) Atualiza altura
    raiz->altura = 1 + max(altura(raiz->esq), altura(raiz->dir));

    // 3) Rebalanceia (4 casos)
    int fb = fator(raiz);

    // Esquerda-Esquerda
    if (fb > 1 && fator(raiz->esq) >= 0)
        return rotacaoDireita(raiz);

    // Esquerda-Direita
    if (fb > 1 && fator(raiz->esq) < 0) {
        raiz->esq = rotacaoEsquerda(raiz->esq);
        return rotacaoDireita(raiz);
    }

    // Direita-Direita
    if (fb < -1 && fator(raiz->dir) <= 0)
        return rotacaoEsquerda(raiz);

    // Direita-Esquerda
    if (fb < -1 && fator(raiz->dir) > 0) {
        raiz->dir = rotacaoDireita(raiz->dir);
        return rotacaoEsquerda(raiz);
    }

    return raiz;
}

/* ---------- BUSCA ---------- */

No* buscar(No* raiz, int valor) {
    if (raiz == NULL) return NULL;
    if (valor == raiz->valor) return raiz;
    if (valor <  raiz->valor) return buscar(raiz->esq, valor);
    return buscar(raiz->dir, valor);
}

/* ---------- PERCURSOS ---------- */

// Pré-ordem: visita nó, esquerda, direita
void preOrdem(No* r) {
    if (r == NULL) return;
    printf("%d ", r->valor);
    preOrdem(r->esq);
    preOrdem(r->dir);
}

// In-ordem (simétrica): esquerda, nó, direita — sai ordenado
void emOrdem(No* r) {
    if (r == NULL) return;
    emOrdem(r->esq);
    printf("%d ", r->valor);
    emOrdem(r->dir);
}

// Pós-ordem: esquerda, direita, nó
void posOrdem(No* r) {
    if (r == NULL) return;
    posOrdem(r->esq);
    posOrdem(r->dir);
    printf("%d ", r->valor);
}

/* ---------- IMPRESSÃO "GRAFO" (DEITADA) ---------- */

void imprimirDeitada(No* r, int espaco) {
    if (r == NULL) return;
    espaco += 5;                 // aumenta recuo a cada nível
    imprimirDeitada(r->dir, espaco);

    printf("\n");
    for (int i = 5; i < espaco; i++) printf(" ");
    printf("%d\n", r->valor);

    imprimirDeitada(r->esq, espaco);
}

/* ---------- LIMPAR MEMÓRIA ---------- */

void liberar(No* r) {
    if (r == NULL) return;
    liberar(r->esq);
    liberar(r->dir);
    free(r);
}

/* ---------- MENU E MAIN ---------- */

void mostrarMenu() {
    printf("\n--- Menu Arvore AVL (Versao C Simples) ---\n");
    printf("1. Inserir elemento\n");
    printf("2. Excluir elemento\n");
    printf("3. Buscar elemento\n");
    printf("4. Editar elemento\n");
    printf("5. Exibir em Pre-ordem\n");
    printf("6. Exibir em Ordem Simetrica\n");
    printf("7. Exibir em Pos-ordem\n");
    printf("8. Exibir em formato de Grafo\n");
    printf("9. Balancear a arvore (Aviso)\n");
    printf("0. Sair\n");
    printf("Escolha uma opcao: ");
}

int main() {
    No* raiz = NULL;   // começa vazia
    int opcao, valor, novoValor;

    do {
        mostrarMenu();
        if (scanf("%d", &opcao) != 1) {
            // entrada inválida: limpa e continua
            int c; while ((c = getchar()) != '\n' && c != EOF) {}
            opcao = -1;
        }

        switch (opcao) {
            case 1: // inserir
                printf("Digite o valor a ser inserido: ");
                scanf("%d", &valor);
                if (buscar(raiz, valor) != NULL) {
                    printf("Ja existe %d na arvore. Nao insere duplicado.\n", valor);
                } else {
                    raiz = inserir(raiz, valor);
                    printf("Valor %d inserido.\n", valor);
                }
                break;

            case 2: // excluir
                printf("Digite o valor a ser excluido: ");
                scanf("%d", &valor);
                if (buscar(raiz, valor) == NULL) {
                    printf("Nao achei %d para excluir.\n", valor);
                } else {
                    raiz = remover(raiz, valor);
                    printf("Valor %d excluido.\n", valor);
                }
                break;

            case 3: // buscar
                printf("Digite o valor a ser buscado: ");
                scanf("%d", &valor);
                if (buscar(raiz, valor) != NULL) {
                    printf("O valor %d FOI encontrado.\n", valor);
                } else {
                    printf("O valor %d NAO foi encontrado.\n", valor);
                }
                break;

            case 4: // editar = trocar um valor por outro (remove e insere)
                printf("Digite o valor que deseja editar: ");
                scanf("%d", &valor);
                if (buscar(raiz, valor) == NULL) {
                    printf("Nao achei %d para editar.\n", valor);
                } else {
                    printf("Digite o novo valor: ");
                    scanf("%d", &novoValor);
                    if (buscar(raiz, novoValor) != NULL) {
                        printf("O novo valor (%d) ja existe. Edicao cancelada.\n", novoValor);
                    } else {
                        raiz = remover(raiz, valor);
                        raiz = inserir(raiz, novoValor);
                        printf("Valor %d alterado para %d.\n", valor, novoValor);
                    }
                }
                break;

            case 5: // pré-ordem
                if (raiz == NULL) {
                    printf("Arvore vazia.\n");
                } else {
                    printf("Pre-ordem: ");
                    preOrdem(raiz);
                    printf("\n");
                }
                break;

            case 6: // in-order (simétrica)
                if (raiz == NULL) {
                    printf("Arvore vazia.\n");
                } else {
                    printf("Ordem Simetrica: ");
                    emOrdem(raiz);
                    printf("\n");
                }
                break;

            case 7: // pós-ordem
                if (raiz == NULL) {
                    printf("Arvore vazia.\n");
                } else {
                    printf("Pos-ordem: ");
                    posOrdem(raiz);
                    printf("\n");
                }
                break;

            case 8: // “grafo” (deitada)
                if (raiz == NULL) {
                    printf("Arvore vazia.\n");
                } else {
                    printf("Exibindo arvore (leia de lado):\n");
                    imprimirDeitada(raiz, 0);
                }
                break;

            case 9: // aviso: AVL se balanceia sozinha
                printf("\nAVISO: A Arvore AVL se balanceia automaticamente!\n");
                printf("Toda insercao/remoção ja recalcula alturas e aplica rotacoes.\n");
                printf("Nao existe uma operacao manual de 'balancear'.\n");
                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opcao invalida! Tente novamente.\n");
        }

    } while (opcao != 0);

    // boa prática: liberar memória antes de sair
    liberar(raiz);
    return 0;
}