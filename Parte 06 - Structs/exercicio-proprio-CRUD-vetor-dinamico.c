#include <stdio.h>
#include <stdlib.h>

typedef struct _produto {
    char nome[50];
    float preco;
} Produto;

int main() {
    int n = 3;

    Produto *produto = (Produto*) malloc(n * sizeof(Produto));

    // Cadastrar produtos.
    printf("---------- CADASTRAR PRODUTO ----------");
    for(int i = 0; i < n; i++) {
        printf("Digite o nome do produto %d: \n", i + 1);
        scanf("%49s", produto[i].nome);

        printf("Digite o preço do produto %d: \n", i + 1);
        scanf("%f", &produto[i].preco);
        puts("");
    }

    // Listar produtos.
    printf("---------- LISTAR PRODUTOS ----------");
    for(int i = 0; i < n; i++) {
        printf("Produto %d: %s\n", i + 1, produto[i].nome);
        printf("Preço: %d: %.2f\n", i + 1, produto[i].preco);
        puts("");
    }

    // Buscar produtos.
    int achouProduto = 1;
    char buscarProduto[50];
    int indice;

    printf("---------- BUSCAR PRODUTO ----------");
    printf("Digite o nome do produto: \n");
    scanf("%49s", &buscarProduto);
    
    do {
        for(int i = 0; i < n; i++) {
            if (strcmp(produto[i].nome, buscarProduto) == 0) {
                achouProduto = 1;
                indice = i;
            } else {
                printf("Produto não encontrado!\n");
                printf("Tente novamente\n");
            }       
        }
    } while (achouProduto == 0);

    // Atualizar produtos.
    int produtoEscolhido, opcaoEscolhidaAtualizar;

    printf("---------- ATUALIZAR PRODUTOS ----------");

    printf("Lista de produtos:\n");
    for (int i = 0; i < n; i++) // obs: não sei se por estar antes do novo "n = 5" pode exibir a quantidade antiga de "n = 3"
    {
        for(int i = 0; i < n; i++) {
            printf("Produto %d: %s\n", i + 1, produto[i].nome);
            printf("Preço: %d: %.2f\n", i + 1, produto[i].preco);
            puts("");
        }
    }

    printf("Digite o número do produto para atualizar: \n");
    scanf("%d", &produtoEscolhido);

    while (produtoEscolhido <= 0 || produtoEscolhido > n) {
        printf("Digite o número existente: \n");
        scanf("%d", &produtoEscolhido);
    }
    
    printf("O que deseja atualizar do produto %s: \n", produto[opcaoEscolhidaAtualizar].nome);
    printf("Digite (1) para nome \n");
    printf("Digite (2) para preço \n");
    scanf("%d", &opcaoEscolhidaAtualizar);

    while (opcaoEscolhidaAtualizar < 1 || opcaoEscolhidaAtualizar > 2) {
        printf("Digite uma opção válida: \n");
        scanf("%d", &opcaoEscolhidaAtualizar);   
    }

    if (opcaoEscolhidaAtualizar >= 1 && opcaoEscolhidaAtualizar <= 2) {
        if (opcaoEscolhidaAtualizar == 1) {
            printf("Digite o nome: ");
            scanf("%49s", produto[produtoEscolhido - 1].nome); 
        } 
        if (opcaoEscolhidaAtualizar == 2) {
            printf("Digite o preço: ");
            scanf("%f", &produto[produtoEscolhido - 1].preco); 
        }
    }
    
    // Excluir produtos.
    int produtoExcluir; // pelo indice

    printf("---------- EXCLUIR PRODUTOS ----------");
    printf("Lista de produtos:\n");
    for (int i = 0; i < n; i++) {
            printf("Produto %d: %s\n", i + 1, produto[i].nome);
            printf("Preço: %.2f\n", produto[i].preco);
            puts("");
    }
    
    printf("Digite o número do produto que deseja excluir: \n");
    scanf("%d", &produtoExcluir);

    int indiceExcluir = produtoExcluir - 1;

    while (indiceExcluir < 0 || indiceExcluir >= n) {
        printf("Número inválido!\n");
        printf("Tente novamente!\n");
        scanf("%d", &produtoExcluir);
        indiceExcluir = produtoExcluir - 1;
    }
    
    for (int i = indiceExcluir; i < n - 1; i++) {
            produto[i] = produto[i + 1];
        }
    n--;
    printf("Produto excluido com sucesso!\n");

    // Expandir o vetor conforme necessário.

    printf("---------- EXPANDIR PRODUTOS ----------");

    printf("Digite o novo quantidade de produtos: \n");
    scanf("%d", &n);

    Produto *temp = realloc(produto, n * sizeof(*produto));

    if (temp == NULL) {
        printf("Nao foi possivel aumentar o vetor.\n");
        free(produto);
        return 1;
    } else {
        produto = temp;
    }
}