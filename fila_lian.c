#include <stdio.h>

#define MAX 10

typedef struct fila
{
    int inicio;
    int fim;
    int vetor[MAX];
} Fila;

// Inicializa a fila
Fila inicializarFila()
{
    Fila q;
    q.inicio = 0;
    q.fim = 0;
    return q;
}

// Verifica se a fila está vazia
int estahVazia(Fila q)
{
    return q.inicio == q.fim;
}

// Verifica se a fila está cheia (lógica para fila circular)
int estahCheia(Fila q)
{
    return ((q.fim + 1) % MAX) == q.inicio;
}

// Enfileira um elemento na fila
void enfileirar(Fila *q, int valor, int *erro)
{
    if (estahCheia(*q))
    {
        *erro = 1; // Fila cheia
    }
    else
    {
        q->vetor[q->fim] = valor;
        // Lógica circular: faz o índice 'fim' voltar para 0 se chegar ao final do vetor
        q->fim = (q->fim + 1) % MAX;
        *erro = 0; // Sucesso
    }
}

// Desenfileira um elemento da fila
int desenfileirar(Fila *q, int *erro)
{
    if (estahVazia(*q))
    {
        *erro = 1; // Fila vazia
        return -1;
    }
    else
    {
        int valor = q->vetor[q->inicio];
        // Lógica circular: faz o índice 'inicio' voltar para 0 se chegar ao final do vetor
        q->inicio = (q->inicio + 1) % MAX;
        *erro = 0; // Sucesso
        return valor;
    }
}

// Função para mostrar o conteúdo da fila
void mostraFila(Fila q)
{
    if (estahVazia(q))
    {
        printf("\nA Fila esta vazia!\n");
        return;
    }

    int i = q.inicio;
    printf("\nFila: ");
    while (i != q.fim)
    {
        printf("%d ", q.vetor[i]);
        // Lógica circular para percorrer o vetor
        i = (i + 1) % MAX;
    }
    printf("\n");
}

// Função para encontrar um elemento na Fila
void encontrarElemento(Fila q, int elemento)
{
    if (estahVazia(q))
    {
        printf("\nImpossivel buscar: A Fila esta vazia!\n");
        return;
    }

    int count = 0;
    int i = q.inicio;
    while (i != q.fim)
    {
        if (elemento == q.vetor[i])
        {
            count++;
        }
        // Lógica circular para percorrer o vetor
        i = (i + 1) % MAX;
    }

    if (count > 0)
    {
        printf("\nO Elemento %d aparece %d vez(es) na Fila.\n", elemento, count);
    }
    else
    {
        printf("\nO Elemento %d nao foi encontrado na Fila.\n", elemento);
    }
}

// Função para exibir o menu
void exibirMenu()
{
    printf("\n===== MENU DA FILA =====\n");
    printf("1. Enfileirar elemento\n");
    printf("2. Desenfileirar elemento\n");
    printf("3. Mostrar conteudo da fila\n");
    printf("4. Encontrar elemento na fila\n");
    printf("0. Sair\n");
    printf("=========================\n");
    printf("Escolha uma opcao: ");
}

int main()
{
    Fila q = inicializarFila();
    int erro;
    int opcao;
    int valor;

    do
    {
        exibirMenu();
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            printf("Digite o valor para enfileirar: ");
            scanf("%d", &valor);
            enfileirar(&q, valor, &erro);
            if (erro)
            {
                printf("Erro: Fila Cheia! Nao foi possivel enfileirar %d\n", valor);
            }
            else
            {
                printf("Elemento %d adicionado com sucesso!\n", valor);
            }
            break;

        case 2:
            valor = desenfileirar(&q, &erro);
            if (erro)
            {
                printf("Erro: Fila Vazia! Nao foi possivel desenfileirar\n");
            }
            else
            {
                printf("Desenfileirado: %d\n", valor);
            }
            break;

        case 3:
            mostraFila(q);
            break;

        case 4:
            printf("Digite o valor a procurar: ");
            scanf("%d", &valor);
            encontrarElemento(q, valor);
            break;

        case 0:
            printf("Encerrando o programa...\n");
            break;

        default:
            printf("Opcao invalida! Tente novamente.\n");
            break;
        }
    } while (opcao != 0);

    return 0;
}