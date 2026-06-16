#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/arvore.h"

NoArvore* inserirNo(NoArvore* raiz, Livro* livro);
Livro* buscarNo(NoArvore* raiz, int codigo);
void emOrdem(NoArvore* raiz);
void preOrdem(NoArvore* raiz);
void posOrdem(NoArvore* raiz);
int contarNos(NoArvore* raiz);
int calcularAltura(NoArvore* raiz);
NoArvore* removerNo(NoArvore* raiz, int codigo);
NoArvore* menorNo(NoArvore* raiz);
int alturaNo(NoArvore* no);
int maximo(int a, int b);

int fatorBalanceamento(NoArvore* no);

NoArvore* rotacaoDireita(NoArvore* y);
NoArvore* rotacaoEsquerda(NoArvore* x);

NoArvore* balancear(NoArvore* no);

Arvore* criarArvore() {
    Arvore* arvore = (Arvore*) malloc(sizeof(Arvore));

    if (arvore == NULL) {
        printf("Erro ao alocar memoria da arvore.\n");
        return NULL;
    }

    arvore->raiz = NULL;

    return arvore;
}

NoArvore* criarNo(Livro* livro) {
    NoArvore* novo = (NoArvore*) malloc(sizeof(NoArvore));

    if (novo == NULL) {
        printf("Erro ao alocar memoria do no.\n");
        return NULL;
    }

    novo->livro = livro;
    novo->esquerda = NULL;
    novo->direita = NULL;
    novo->altura = 0;

    return novo;
}

void inserirLivroArvore(Arvore* arvore, Livro* livro) {
    if (arvore == NULL || livro == NULL) {
        return;
    }

    arvore->raiz = inserirNo(arvore->raiz, livro);
}

NoArvore* inserirNo(NoArvore* raiz, Livro* livro) {

    if (raiz == NULL) {
        return criarNo(livro);
    }

    if (livro->codigo < raiz->livro->codigo) {

        raiz->esquerda =
            inserirNo(raiz->esquerda, livro);
    }

    else if (livro->codigo > raiz->livro->codigo) {

        raiz->direita =
            inserirNo(raiz->direita, livro);
    }

    else {
        return raiz;
    }

    raiz->altura =
        1 + maximo(
            alturaNo(raiz->esquerda),
            alturaNo(raiz->direita)
        );

    return balancear(raiz);
}

Livro* buscarLivroArvore(Arvore* arvore, int codigo) {

    if (arvore == NULL) {
        return NULL;
    }

    if (arvore -> raiz == NULL) {
        return NULL;
    }

    return buscarNo(arvore->raiz, codigo);
}

Livro* buscarNo(NoArvore* raiz, int codigo) {

    if (raiz == NULL) {
        return NULL;
    }

    if (codigo == raiz->livro->codigo) {
        return raiz->livro;
    }

    if (codigo < raiz->livro->codigo) {
        return buscarNo(raiz->esquerda, codigo);
    }

    return buscarNo(raiz->direita, codigo);
}

NoArvore* menorNo(NoArvore* raiz) {
    while (raiz != NULL &&
           raiz->esquerda != NULL) {

        raiz = raiz->esquerda;
    }
    return raiz;
}

void removerLivroArvore(Arvore* arvore, int codigo) {
    if (arvore == NULL) {
        return;
    }
    arvore->raiz =
        removerNo(arvore->raiz, codigo);
}

NoArvore* removerNo(NoArvore* raiz, int codigo) {
    if (raiz == NULL) {
        return NULL;
    }

    if (codigo < raiz->livro->codigo) {
        raiz->esquerda = removerNo(raiz->esquerda, codigo);
    }
    else if (codigo > raiz->livro->codigo) {
        raiz->direita = removerNo(raiz->direita, codigo);
    }
    else {
        // CASO 1 e CASO 2: Nó sem filhos ou com apenas 1 filho
        if (raiz->esquerda == NULL || raiz->direita == NULL) {
            NoArvore* temp = raiz->esquerda ? raiz->esquerda : raiz->direita;
            
            if (temp == NULL) { 
                // CASO 1: Nó sem filhos (Folha)
                temp = raiz;
                raiz = NULL;
                // Como não há filhos para herdar o lugar, apagamos o livro e o nó
                free(temp->livro); 
                free(temp);        
            } else {
                // CASO 2: Nó com 1 filho
                // Libertar o livro do pai ANTES de herdar os dados do filho
                free(raiz->livro); 
                
                // Copia os ponteiros e o livro do filho para o nó atual
                *raiz = *temp; 
                
                free(temp); 
            }
        }
        // CASO 3: Nó com 2 filhos
        else {
            NoArvore* sucessor = menorNo(raiz->direita);
            int codigoSucessor = sucessor->livro->codigo;
            
            // CÓPIA PROFUNDA: Mantém-se inalterada (correta)
            raiz->livro->codigo = sucessor->livro->codigo;
            raiz->livro->ano = sucessor->livro->ano;
            raiz->livro->quantidadeTotal = sucessor->livro->quantidadeTotal;
            raiz->livro->quantidadeDisponivel = sucessor->livro->quantidadeDisponivel;
            strcpy(raiz->livro->titulo, sucessor->livro->titulo);
            strcpy(raiz->livro->autor, sucessor->livro->autor);

            raiz->direita = removerNo(raiz->direita, codigoSucessor);
        }
    }

    if (raiz == NULL) {
        return NULL;
    }

    raiz->altura = 1 + maximo(
        alturaNo(raiz->esquerda),
        alturaNo(raiz->direita)
    );

    return balancear(raiz);
}

void listarLivrosEmOrdem(Arvore* arvore) {

    if (arvore == NULL) {
        printf("Nenhum livro registrado.\n");
        return;
    }

    if (arvore -> raiz == NULL) {
        printf("Nenhum livro registrado.\n");
        return;
    }

    emOrdem(arvore->raiz);
}

void emOrdem(NoArvore* raiz) {

    if (raiz != NULL) {

        emOrdem(raiz->esquerda);

        printf("codigo: %d\n", raiz->livro->codigo);
        printf("titulo: %s\n", raiz->livro->titulo);
        printf("autor: %s\n", raiz->livro->autor);
        printf("ano: %d\n", raiz->livro->ano);
        printf("quantidade total: %d\n", raiz->livro->quantidadeTotal);
        printf("quantidade disponivel: %d\n\n",
               raiz->livro->quantidadeDisponivel);

        emOrdem(raiz->direita);
    }
}

void listarLivrosPreOrdem(Arvore* arvore) {

    if (arvore == NULL) {
        printf("Nenhum livro registrado.\n");
        return;
    }

    if (arvore -> raiz == NULL) {
        printf("Nenhum livro registrado.\n");
        return;
    }

    preOrdem(arvore->raiz);
}

void preOrdem(NoArvore* raiz) {

    if (raiz != NULL) {

        printf("codigo: %d - titulo: %s\n",
               raiz->livro->codigo,
               raiz->livro->titulo);

        preOrdem(raiz->esquerda);
        preOrdem(raiz->direita);
    }
}

void listarLivrosPosOrdem(Arvore* arvore) {

    if (arvore == NULL) {
        printf("Nenhum livro registrado.\n");
        return;
    }

    if (arvore -> raiz == NULL) {
        printf("Nenhum livro registrado.\n");
        return;
    }

    posOrdem(arvore->raiz);
}

void posOrdem(NoArvore* raiz) {

    if (raiz != NULL) {

        posOrdem(raiz->esquerda);
        posOrdem(raiz->direita);

        printf("codigo: %d - titulo: %s\n",
               raiz->livro->codigo,
               raiz->livro->titulo);
    }
}

int contarLivros(Arvore* arvore) {

    if (arvore == NULL) {
        return 0;
    }

    if (arvore -> raiz == NULL) {
        return 0;
    }

    return contarNos(arvore->raiz);
}

int contarNos(NoArvore* raiz) {

    if (raiz == NULL) {
        return 0;
    }

    return 1 + contarNos(raiz->esquerda)
             + contarNos(raiz->direita);
}

int calcularAlturaArvore(Arvore* arvore) {

    if (arvore == NULL) {
        return -1;
    }

    if (arvore -> raiz == NULL) {
        return -1;
    }

    return calcularAltura(arvore->raiz);
}

int calcularAltura(NoArvore* raiz) {
    if (raiz == NULL) {
        return -1;
    }
    return raiz->altura;
}
int alturaNo(NoArvore* no) {

    if (no == NULL) {
        return -1;
    }

    return no->altura;
}

int maximo(int a, int b) {

    if (a > b) {
        return a;
    }

    return b;
}

int fatorBalanceamento(NoArvore* no) {

    if (no == NULL) {
        return 0;
    }

    return alturaNo(no->esquerda)
         - alturaNo(no->direita);
}

NoArvore* rotacaoDireita(NoArvore* y) {

    NoArvore* x = y->esquerda;
    NoArvore* t2 = x->direita;

    x->direita = y;
    y->esquerda = t2;

    y->altura = 1 + maximo(
        alturaNo(y->esquerda),
        alturaNo(y->direita)
    );

    x->altura = 1 + maximo(
        alturaNo(x->esquerda),
        alturaNo(x->direita)
    );

    return x;
}

NoArvore* rotacaoEsquerda(NoArvore* x) {

    NoArvore* y = x->direita;
    NoArvore* t2 = y->esquerda;

    y->esquerda = x;
    x->direita = t2;

    x->altura = 1 + maximo(
        alturaNo(x->esquerda),
        alturaNo(x->direita)
    );

    y->altura = 1 + maximo(
        alturaNo(y->esquerda),
        alturaNo(y->direita)
    );

    return y;
}

NoArvore* balancear(NoArvore* no) {

    int fb = fatorBalanceamento(no);

    if (fb > 1 &&
        fatorBalanceamento(no->esquerda) >= 0) {

        return rotacaoDireita(no);
    }

    if (fb > 1 &&
        fatorBalanceamento(no->esquerda) < 0) {

        no->esquerda =
            rotacaoEsquerda(no->esquerda);

        return rotacaoDireita(no);
    }

    if (fb < -1 &&
        fatorBalanceamento(no->direita) <= 0) {

        return rotacaoEsquerda(no);
    }

    if (fb < -1 &&
        fatorBalanceamento(no->direita) > 0) {

        no->direita =
            rotacaoDireita(no->direita);

        return rotacaoEsquerda(no);
    }

    return no;
}