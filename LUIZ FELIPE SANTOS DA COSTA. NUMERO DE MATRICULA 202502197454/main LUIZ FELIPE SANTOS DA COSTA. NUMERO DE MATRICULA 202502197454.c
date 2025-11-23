#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPONENTES 20
#define NOME_LEN 30
#define TIPO_LEN 20

typedef struct {
    char nome[NOME_LEN];
    char tipo[TIPO_LEN];
    int prioridade; // 1..10
} Componente;

/* ---- Protótipos ---- */
void limparBuffer();
void lerStringSeguro(char *dest, int size, const char *prompt);
void mostrarComponentes(Componente arr[], int n);
void trocar(Componente *a, Componente *b);

/* Funções de ordenação - cada uma conta comparações via ponteiro */
void bubbleSortNome(Componente arr[], int n, long *comparacoes);
void insertionSortTipo(Componente arr[], int n, long *comparacoes);
void selectionSortPrioridade(Componente arr[], int n, long *comparacoes);

/* Busca binária por nome. Retorna índice ou -1. Também conta comparações */
int buscaBinariaPorNome(Componente arr[], int n, const char key[], long *comparacoesBus);

/* Medição de tempo e execução genérica de um algoritmo de ordenação */
double medirTempo(void (*algoritmo)(Componente[], int, long *), Componente arr[], int n, long *comparacoes);

/* Utilitárias */
void copiarComponentes(Componente src[], Componente dst[], int n);


int main() {
    Componente componentes[MAX_COMPONENTES];
    Componente trabalho[MAX_COMPONENTES]; // cópia para executar vários algoritmos sem perder original
    int n = 0;
    int opc;
    int ordenadoPorNome = 0; // flag para permitir busca binária
    srand((unsigned)time(NULL));

    printf("=== Sistema de Montagem de Torre - Cadastro e Ordenação ===\n");

    do {
        printf("\nMenu:\n");
        printf("1 - Cadastrar componente(s)\n");
        printf("2 - Mostrar componentes\n");
        printf("3 - Ordenar (Bubble por NOME)\n");
        printf("4 - Ordenar (Insertion por TIPO)\n");
        printf("5 - Ordenar (Selection por PRIORIDADE)\n");
        printf("6 - Busca binaria por NOME (apos ordenacao por nome)\n");
        printf("7 - Montagem final (exibir lista atual e confirmar componente-chave)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        if (scanf("%d", &opc) != 1) {
            printf("Entrada inválida. Saindo.\n");
            break;
        }
        
        limparBuffer();

        if (opc == 1) {
            if (n >= MAX_COMPONENTES) {
                printf("Limite de %d componentes já atingido.\n", MAX_COMPONENTES);
            } else {
                int qtd;
                printf("Quantos componentes deseja cadastrar (max %d)? ", MAX_COMPONENTES - n);
                if (scanf("%d", &qtd) != 1) {
                    printf("Entrada inválida.\n");
                    limparBuffer();
                    continue;
                }
                limparBuffer();
                if (qtd < 1) { printf("Quantidade inválida.\n"); continue; }
                if (qtd + n > MAX_COMPONENTES) {
                    printf("Excede limite. Só serão cadastrados %d.\n", MAX_COMPONENTES - n);
                    qtd = MAX_COMPONENTES - n;
                }
                for (int i = 0; i < qtd; ++i) {
                    printf("\nComponente %d:\n", n + 1);
                    lerStringSeguro(componentes[n].nome, NOME_LEN, "Nome: ");
                    lerStringSeguro(componentes[n].tipo, TIPO_LEN, "Tipo: ");
                    int p = 0;
                    do {
                        printf("Prioridade (1-10): ");
                        if (scanf("%d", &p) != 1) { limparBuffer(); p = 0; }
                        else limparBuffer();
                        if (p < 1 || p > 10) printf("Valor inválido. Tente novamente.\n");
                    
                        
                    } while (p < 1 || p > 10);
                    componentes[n].prioridade = p;
                    n++;
                    
                }
                ordenadoPorNome = 0; // qualquer alteração invalida ordenação por nome
                printf("\nCadastro concluído. Total de componentes: %d\n", n);
            }
        } else if (opc == 2) {
            if (n == 0) { printf("Nenhum componente cadastrado.\n"); }
            
            else mostrarComponentes(componentes, n);
            
        } else if (opc == 3) {
            
            if (n == 0) { printf("Nenhum componente para ordenar.\n"); continue; }
            copiarComponentes(componentes, trabalho, n);
            long comps = 0;
            double t = medirTempo(bubbleSortNome, trabalho, n, &comps);
            printf("\nResultado da ordenação (Bubble Sort por NOME):\n");
            mostrarComponentes(trabalho, n);
            printf("Comparações: %ld\n", comps);
            printf("Tempo (s): %.6f\n", t);
            
            // atualizar componente principal para esta ordenação
            copiarComponentes(trabalho, componentes, n);
            ordenadoPorNome = 1;
            
            
        } else if (opc == 4) {

             // Se não há componentes cadastrados, não há o que ordenar

            if (n == 0) { printf("Nenhum componente para ordenar.\n"); continue; }

            // Copia o vetor original para um vetor de trabalho,
            // garantindo que a ordenação não altere os dados originais diretamente
    
            copiarComponentes(componentes, trabalho, n);
            long comps = 0; // Contador de comparações

            double t = medirTempo(insertionSortTipo, trabalho, n, &comps);

            printf("\nResultado da ordenação (Insertion Sort por TIPO):\n");
            mostrarComponentes(trabalho, n);
            
            // Exibe estatísticas do processo
            printf("Comparações: %ld\n", comps);
            printf("Tempo (s): %.6f\n", t);
            copiarComponentes(trabalho, componentes, n);
            ordenadoPorNome = 0;
            
            
        } else if (opc == 5) {
            if (n == 0) { printf("Nenhum componente para ordenar.\n"); continue; }
            copiarComponentes(componentes, trabalho, n);
            long comps = 0;
            double t = medirTempo(selectionSortPrioridade, trabalho, n, &comps);
            printf("\nResultado da ordenação (Selection Sort por PRIORIDADE - crescente):\n");
            mostrarComponentes(trabalho, n);
            printf("Comparações: %ld\n", comps);
            printf("Tempo (s): %.6f\n", t);
            copiarComponentes(trabalho, componentes, n);
            ordenadoPorNome = 0;
            
        } else if (opc == 6) {
            if (n == 0) { printf("Nenhum componente cadastrado.\n"); continue; }
            if (!ordenadoPorNome) {
                printf("A busca binária exige que os componentes estejam ordenados por NOME.\n");
                printf("Execute a opção 3 primeiro (Bubble Sort por NOME).\n");
                continue;
            }
            char chave[NOME_LEN];
            lerStringSeguro(chave, NOME_LEN, "Nome a buscar (chave): ");
            long compsBus = 0;
            int idx = buscaBinariaPorNome(componentes, n, chave, &compsBus);
            if (idx >= 0) {
                printf("Componente encontrado no índice %d:\n", idx);
                printf("  Nome: %s | Tipo: %s | Prioridade: %d\n",
                       componentes[idx].nome, componentes[idx].tipo, componentes[idx].prioridade);
            } else {
                printf("Componente não encontrado.\n");
            }
            printf("Comparações na busca: %ld\n", compsBus);
        } else if (opc == 7) {

            if (n == 0) { printf("Nenhum componente cadastrado.\n"); continue; }

            printf("\n=== Montagem final ===\n");
            mostrarComponentes(componentes, n);
            
             // Lê o nome de um componente-chave para verificar se ele existe na montagem

            char chave[NOME_LEN];
            lerStringSeguro(chave, NOME_LEN, "Informe nome do componente-chave para confirmar presença (ou deixe vazio): ");

             // Se o usuário digitou algum nome
            if (strlen(chave) > 0) {
                if (!ordenadoPorNome) {
                    
                    // podemos fazer uma busca linear (rápida) para confirmar presença
                    int found = 0;
                    for (int i = 0; i < n; ++i)
                        if (strcmp(componentes[i].nome, chave) == 0) { found = 1; break; }
                    if (found) printf("Componente-chave \"%s\": PRESENTE (verificado por busca linear).\n", chave);
                    else printf("Componente-chave \"%s\": AUSENTE.\n", chave);
                } else {
                      // Executa busca binária pelo nome fornecido
                    long compsBus = 0;
                    int idx = buscaBinariaPorNome(componentes, n, chave, &compsBus);
                    if (idx >= 0) printf("Componente-chave \"%s\": PRESENTE (índice %d). Comparações: %ld\n", chave, idx, compsBus);
                    else printf("Componente-chave \"%s\": AUSENTE. Comparações: %ld\n", chave, compsBus);
                }
            } else {
                printf("Nenhum componente-chave informado.\n");
            }
        } else if (opc == 0) {
            printf("Saindo...\n");
        } else {
            printf("Opção inválida.\n");
        }

    } while (opc != 0);

    return 0;
}

/* ------------------ Implementações ------------------ */

/* Limpa o buffer stdin restante */
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Lê string com fgets e remove newline final */
void lerStringSeguro(char *dest, int size, const char *prompt) {
    printf("%s", prompt);
    if (fgets(dest, size, stdin) != NULL) {
        size_t len = strlen(dest);
         if (len > 0 && dest[len - 1] == '\n') {
            // Linha coube totalmente → remove o \n
            dest[len - 1] = '\0';
        } else {
            // Linha muito longa → limpar o restante do buffer
            limparBuffer();
        }
    } else {
        // em caso de erro, garantir string vazia
        dest[0] = '\0';
        limparBuffer();
    }
}

/* Exibe vetor de componentes formatado */
void mostrarComponentes(Componente arr[], int n) {
    printf("\nÍndice | %-*s | %-*s | Prioridade\n", NOME_LEN-1, "NOME", TIPO_LEN-1, "TIPO");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < n; ++i) {
        printf("%5d  | %-*s | %-*s | %9d\n", i, NOME_LEN-1, arr[i].nome, TIPO_LEN-1, arr[i].tipo, arr[i].prioridade);
    }
}

/* Troca dois componentes */
void trocar(Componente *a, Componente *b) {
    Componente tmp = *a;
    *a = *b;
    *b = tmp;
}

/* Bubble sort por nome (ordem alfabética crescente).
   Conta comparações de strings via strcmp e registra em 'comparacoes'. */
void bubbleSortNome(Componente arr[], int n, long *comparacoes) {
    *comparacoes = 0;
    for (int i = 0; i < n - 1; ++i) {
        int trocou = 0;
        for (int j = 0; j < n - 1 - i; ++j) {
            (*comparacoes)++;
            if (strcmp(arr[j].nome, arr[j+1].nome) > 0) {
                trocar(&arr[j], &arr[j+1]);
                trocou = 1;
            }
        }
        if (!trocou) break;
    }
}

/* Insertion sort por tipo (ordem alfabética crescente).
   Conta comparações via strcmp. */
void insertionSortTipo(Componente arr[], int n, long *comparacoes) {
    *comparacoes = 0;
    for (int i = 1; i < n; ++i) {
        Componente key = arr[i];
        int j = i - 1;
        // comparar tipos; enquanto j >= 0 e arr[j].tipo > key.tipo, desloca
        while (j >= 0) {
            (*comparacoes)++;
            if (strcmp(arr[j].tipo, key.tipo) > 0) {
                arr[j+1] = arr[j];
                j--;
            } else break;
        }
        arr[j+1] = key;
    }
}

/* Selection sort por prioridade (crescente: 1..10).
   Conta comparações numéricas. */
void selectionSortPrioridade(Componente arr[], int n, long *comparacoes) {
    *comparacoes = 0;
    for (int i = 0; i < n - 1; ++i) {
        int idxMin = i;
        for (int j = i + 1; j < n; ++j) {
            (*comparacoes)++;
            if (arr[j].prioridade < arr[idxMin].prioridade) {
                idxMin = j;
            }
        }
        if (idxMin != i) trocar(&arr[i], &arr[idxMin]);
    }
}

/* Busca binária por nome (arr deve estar ordenado por nome).
   Retorna índice do elemento ou -1 se não encontrado.
   Conta comparações de strcmp em comparacoesBus. */
int buscaBinariaPorNome(Componente arr[], int n, const char key[], long *comparacoesBus) {
    int left = 0, right = n - 1;
    *comparacoesBus = 0;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        (*comparacoesBus)++;
        int cmp = strcmp(arr[mid].nome, key);
        if (cmp == 0) return mid;
        else if (cmp < 0) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

/* Mede o tempo de execução de um algoritmo de ordenação que recebe (arr, n, &comparacoes).
   Retorna o tempo em segundos; sets comparacoes. */
double medirTempo(void (*algoritmo)(Componente[], int, long *), Componente arr[], int n, long *comparacoes) {
    clock_t start = clock();
    algoritmo(arr, n, comparacoes);
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}

/* Copia vetor de componentes */
void copiarComponentes(Componente src[], Componente dst[], int n) {
    for (int i = 0; i < n; ++i) dst[i] = src[i];
}
