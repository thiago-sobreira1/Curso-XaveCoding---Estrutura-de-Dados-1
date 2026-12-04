#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct _produto {
    char nome[50];
    float preco;
} Produto;

void listarProdutos(Produto *produto, int n) {
    printf("---------- LISTAR PRODUTOS ----------\n");
    for(int i = 0; i < n; i++) {
        printf("Produto %d: %s\n", i + 1, produto[i].nome);
        printf("Preço: %.2f\n", produto[i].preco);
        puts("");
    }
}

void cadastrarProduto(Produto *produto, int *n) {
    float validarPreco;
    int indice = *n;

    printf("----- CADASTRAR PRODUTO -----\n");
   
    printf("Digite o nome do produto %d: \n", indice + 1);
    scanf("%49s", produto[*n].nome);

    printf("Digite o preço: \n");
    scanf("%f", &validarPreco);
    puts("");

    while (validarPreco <= 0) {
        printf("Preço inválido!\n");
        printf("Tente novamente:\n");
        scanf("%f", &validarPreco);
    }
    
    produto[*n].preco = validarPreco;

    (*n)++;
}

void buscarProduto(Produto* produto, int n) {
    int achouProduto = 0;
    char busca_Produto[50];
    int indiceBuscarProduto;

    printf("----- BUSCAR PRODUTO -----\n");
    printf("Digite o nome do produto para pesquisar: \n");
    scanf("%49s", &busca_Produto);

    do {
        for(int i = 0; i < n; i++) {
            if (strcmp(produto[i].nome, busca_Produto) == 0) {
                achouProduto = 1;
                indiceBuscarProduto = i;
            }    
        }
        if (achouProduto == 0) {
            printf("Produto não encontrado!\n");
            printf("Tente novamente\n");
            scanf("%49s", busca_Produto);
        }   
    } while (achouProduto == 0);

    puts("");
    printf("Produto encontrado:\n");
    printf("Produto: %s\n", produto[indiceBuscarProduto].nome);
    printf("Preço: %.2f\n", produto[indiceBuscarProduto].preco);

    puts("");
}

void atualizarProduto(Produto *produto, int n) {
    int produtoEscolhido;
    int opcaoEscolhidaAtualizar;

    printf("----- ATUALIZAR PRODUTO -----\n");
    for(int i = 0; i < n; i++) {
        printf("Produto %d: %s\n", i + 1, produto[i].nome);
        printf("Preço: %.2f\n", produto[i].preco);
        puts("");
    }

    printf("Qual produto deseja atualizar (digite o número): \n");
    scanf("%d", &produtoEscolhido);

    while (produtoEscolhido < 0 || produtoEscolhido > n) {
        printf("Escolha um produto existente!\n");
        scanf("%d", &produtoEscolhido);
    }
    

    printf("\nO que deseja atualizar do produto: %s \n", produto[produtoEscolhido - 1].nome);
    printf("Digite (1) para nome \n");
    printf("Digite (2) para preço \n");
    scanf("%d", &opcaoEscolhidaAtualizar);

    while (opcaoEscolhidaAtualizar < 1 || opcaoEscolhidaAtualizar > 2) {
        printf("Digite uma opção válida: \n");
        scanf("%d", &opcaoEscolhidaAtualizar);   
    }

    if (opcaoEscolhidaAtualizar == 1) {
        printf("Digite o nome: ");
        scanf("%49s", produto[produtoEscolhido - 1].nome); 
    } 
    if (opcaoEscolhidaAtualizar == 2) {
        printf("Digite o preço: ");
        scanf("%f", &produto[produtoEscolhido - 1].preco); 
    }

    printf("\nPRODUTOS ATUALIZADOS: \n");
    for(int i = 0; i < n; i++) {
        printf("Produto %d: %s\n", i + 1, produto[i].nome);
        printf("Preço: %.2f\n", produto[i].preco);
        puts("");
    }
}

void excluirProduto(Produto *produto, int *n) {
    int produtoExcluir;

    printf("----- EXCLUIR PRODUTO -----\n");
    for(int i = 0; i < *n; i++) {
        printf("Produto %d: %s\n", i + 1, produto[i].nome);
        printf("Preço: %.2f\n", produto[i].preco);
        puts("");
    }

    printf("Digite o número do produto que deseja excluir: \n");
    scanf("%d", &produtoExcluir);

    int indiceExcluir = produtoExcluir - 1;

    while (indiceExcluir < 0 || indiceExcluir >= *n) {
        printf("Número inválido!\n");
        printf("Tente novamente!\n");
        scanf("%d", &produtoExcluir);
        indiceExcluir = produtoExcluir - 1;
    }

    for (int i = indiceExcluir; i < *n - 1; i++) {
            produto[i] = produto[i + 1];
    }

    (*n)--;

    printf("\nPRODUTOS ATUALIZADOS: \n");
    for(int i = 0; i < *n; i++) {
        printf("Produto %d: %s\n", i + 1, produto[i].nome);
        printf("Preço: %.2f\n", produto[i].preco);
        puts("");
    }
}


int main() {
    int n = 0;
    int capacidade = 3; 
    Produto *produto = (Produto*) malloc(capacidade * sizeof(Produto));

    // Cadastrar produtos
    cadastrarProduto(produto, &n);

    // Listar produtos
    listarProdutos(produto, n);

    // Buscar produto
    buscarProduto(produto, n);

    // Atualizar produto
    atualizarProduto(produto, n);

    // Excluir produto
    excluirProduto(produto, &n);
}