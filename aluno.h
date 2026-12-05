#ifndef ALUNO_H
#define ALUNO_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// * Título * //
/* Descrição em detalhes */
// ? Subtrecho
// ! Aviso, nota importante
// TODO: A fazer
//// Descartado, ignorar

// * TADs *

typedef struct no {
    char nome[15]; // chave: nome da variavel
    char var[15]; // conteudo da variavel
    struct no* esq;
    struct no* dir;
} No;

typedef struct celula {
    No* raiz;
    int n; // numero de elementos na arvore
    struct celula* prox;
} Celula;

typedef struct {
    Celula* topo;
    int n;
} Pilha;

// * Funcoes *
//? funcoes do programa
void executar(); // executa o programa
int interpretaTexto(char texto[50], char comando[15], char varNome[15], char varConteudo[15]); // interpreta a linha escrita
void formataPalavra(char texto[50]); // deixa as letras minusculas
void opBegin(Pilha* pPilha); // realiza o processo de abrir um escopo
void opVar(Pilha* pPilha, char nome[15], char var[15]); // realiza o processo de add ou alterar uma variavel
void opPrint(Pilha* pPilha, char nome[15], bool* programa); // realiza o processo de printar uma variavel
void opEnd(Pilha* pPilha, bool* programa); // realiza o processo de fechar um escopo
void opErro(Pilha* pPilha, bool* programa); // informa erro na execucao

//? funcoes de pilha
Pilha* criarPilha(); // alocara memoria para a pilha
bool adicionaPilha(Pilha* pPilha); // adicionara um item (neste caso, a raiz de uma abb) a pilha
bool pilhaEhVazia(Pilha* pPilha); // retorna se a pilha eh vazia
bool pilhaRemove(Pilha* pPilha); // remove um item da pilha
Pilha* destroiPilha(Pilha* pPilha); // desaloca toda a memoria alocada

//? funcoes de ABB
No* criarEscopo(); // aloca memoria para a raiz de uma ABB
bool adicionaVar(No* pNo, int* n, char nome[15], char var[15]); // adiciona um no na ABB
No* noCria(char nome[15], char var[15]); // aloca memoria para um novo no
No* noBusca(No* pNo, int n, char nome[15]); // procura por um no na ABB e retorna ele se encontrar
void destroiEscopo(No* pNo); // desaloca todos os nos da ABB

#endif // ALUNO_H