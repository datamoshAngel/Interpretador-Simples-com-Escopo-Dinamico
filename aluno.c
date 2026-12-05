#include "aluno.h"

// * Título * //
/* Descrição em detalhes */
// ? Subtrecho
// ! Aviso, nota importante
// TODO: A fazer
//// Descartado, ignorar

// * funcoes do programa *

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void executar() { // funcao responsavel por toda a execucao do programa
    
    //? Cria a pPilha de execucao
    Pilha* pPilha = criarPilha();

    //? Loop do programa
    bool programa = true;
    while (programa) {

        char texto[50];
        fgets(texto, 50, stdin);
        
        char comando[15];
        char varNome[15];
        char varConteudo[15];

        int op = interpretaTexto(texto, comando, varNome, varConteudo);

        switch (op) {
        /*
        **  1 -> 'begin'
        **  2 -> 'var'
        **  3 -> 'print'
        **  4 -> 'end'
        **  default -> invalido
        */
            case 1:   { //? abre um escopo novo

                opBegin(pPilha);
                break;

            } case 2: { //? altera ou cria uma variavel

                opVar(pPilha, varNome, varConteudo);
                break;

            } case 3: { //? printa o valor de uma variavel

                opPrint(pPilha, varNome, &programa);
                break;

            } case 4: { //? fecha o escopo atual

                opEnd(pPilha, &programa);
                break;

            } default:{ //? exibe mensagem de erro

                opErro(pPilha, &programa);
                break;

            }
        }
    }

    pPilha = destroiPilha(pPilha);
}

int interpretaTexto(char texto[50], char comando[15], char varNome[15], char varConteudo[15]) { // vai retornar um valor de 1 a 4 para qual comando realizar
    
    formataPalavra(texto);
    
    int i = 0; // indice texto
    int j = 0; // indice comando
    int k = 0; // indice nome
    int l = 0; // indice conteudo
    bool comandoAcabou = false;
    bool nomeAcabou = false;

    //* Le o comando, o nome da variavel e o conteudo (se tiver)
    while (i < 50) {
        if (texto[i] == '=') { // em 'var x = ola', pula o '=' e o espaco
            i += 2;
            continue;
        }
        if (texto[i] == ' ' || texto[i] == '\n' || texto[i] == '\0') { //? significa que uma palavra acabou
            if (!comandoAcabou) { // termina a palavra comando
                comando[j] = '\0';
                comandoAcabou = true;
            } else if (!nomeAcabou) { // termina o nome da variavel
                varNome[k] = '\0';
                nomeAcabou = true;
            } else { // termina o conteudo da variavel
                varConteudo[l] = '\0';
                break;
            }
            if (texto[i] == '\0' || texto[i] == '\n') { // significa que o texto terminou
                break;
            }
        }

        //? Copia os caracteres para formar as palavras
        else {
            if (!comandoAcabou) {
                comando[j] = texto[i];
                ++j;
            } else if (!nomeAcabou) {
                varNome[k] = texto[i];
                ++k;
            } else {
                varConteudo[l] = texto[i];
                ++l;
            }
        }

        ++i;
    }

    //* interpreta o comando e retorna o "op code"
    if (strcmp(comando, "begin") == 0) {
        return 1; // begin
    } else if (strcmp(comando, "var") == 0) {
        return 2; // var
    } else if (strcmp(comando, "print") == 0) {
        return 3; // print
    } else if (strcmp(comando, "end") == 0) {
        return 4; // end
    } else {
        return -1; // invalido
    }
}

void formataPalavra(char texto[50]) { // ira formatar a palavra para facilitar a leitura
    for (int i = 0; i < 50; i++) {
        if (texto[i] == '\0')
            return;
        if (65 <= texto[i] && texto[i] <= 90)
            texto[i] += 32;
    }
}

void opBegin(Pilha* pPilha) { // Abre um novo escopo
    adicionaPilha(pPilha);
}

void opVar(Pilha* pPilha, char nome[15], char var[15]) { // Procura e altera ou cria uma variavel
    if (!pPilha)
        return;

    //? Procura a variavel
    Celula* aux = pPilha->topo->prox;
    No* achouVar = noBusca(aux->raiz, aux->n, nome);
    if (achouVar) { //? Caso enconte: altera o valor
        strcpy(achouVar->var, var);
        return;
    } else //? Caso nao encontre: cria a variavel
        adicionaVar(aux->raiz, &aux->n, nome, var);    
}

void opPrint(Pilha* pPilha, char nome[15], bool* programa) { // Procura uma variavel e printa ela
    if (!pPilha) 
        return;

    Celula* aux = pPilha->topo->prox;
    No* achouVar;
    while(aux) {
        achouVar = noBusca(aux->raiz, aux->n, nome);
        if (achouVar) { //? Caso encontre, printa o valor
            printf("%s\n", achouVar->var);
            return;
        }
        else //? Caso nao encontre, continua procurando em outros escopos
            aux = aux->prox;
    }

    //? Caso nao exista a variavel
    printf("Variavel %s nao declarada\n", nome);
    *programa = false;
}

void opEnd(Pilha* pPilha, bool* programa) { // Fecha um escopo
    if (!pPilha)
        return;
    
    if (pilhaEhVazia(pPilha)) { //? escopo nao foi aberto
        printf("Escopo nao aberto\n");
        *programa = false;
    }
    else
        pilhaRemove(pPilha);
}

void opErro(Pilha* pPilha, bool* programa) { // Imprime uma mensagem de erro
    if (!pPilha)
        return;

    if (!pilhaEhVazia(pPilha))
        printf("Escopo nao fechado\n");
    *programa = false;
}

// * funcoes de pPilha **************************************

Pilha* criarPilha() { // alocara memoria para a pPilha
    Pilha* pPilha = (Pilha*) malloc(sizeof(Pilha));
    if (!pPilha)
        return NULL;
    pPilha->n = 0;

    pPilha->topo = (Celula*) malloc(sizeof(Celula));
    if (!pPilha->topo) {
        free(pPilha);
        return NULL;
    }
    pPilha->topo->n = 0;
    pPilha->topo->prox =  NULL;
    pPilha->topo->raiz = NULL;

    return pPilha;
}

bool adicionaPilha(Pilha* pPilha) { // adicionara um item (neste caso, a raiz de uma abb) a pPilha
    if (!pPilha)
        return false;

    Celula* nova = (Celula*) malloc(sizeof(Celula));
    if (!nova)
        return false;
    
    nova->raiz = criarEscopo();
    if (!nova->raiz) {
        free(nova);
        return false;
    }

    nova->n = 0;
    nova->prox = pPilha->topo->prox;
    pPilha->topo->prox = nova;
    ++pPilha->n;

    return true;
}

bool pilhaEhVazia(Pilha* pPilha) { // retorna se a pPilha eh vazia
    if (pPilha)
        return pPilha->n == 0;
    return false;
}

bool pilhaRemove(Pilha* pPilha) { // remove um item da pPilha
    if (!pPilha || pilhaEhVazia(pPilha))
        return false;
    
    Celula* remove = pPilha->topo->prox;
    pPilha->topo->prox = remove->prox;
    --pPilha->n;
    destroiEscopo(remove->raiz);
    free(remove);

    return true;
}

Pilha* destroiPilha(Pilha* pPilha) { // desaloca toda a memoria alocada
    while(pilhaRemove(pPilha));
    if (pPilha->topo)
        free(pPilha->topo);
    if (pPilha)
        free(pPilha);
    return NULL;
}

// * funcoes de ABB **************************************

No* criarEscopo() { // aloca memoria para a raiz de uma ABB
    No* raiz = (No*) malloc(sizeof(No));
    if (!raiz)
        return NULL;
    
    raiz->dir = NULL;
    raiz->esq = NULL;

    return raiz;
}

bool adicionaVar(No* pNo, int* n, char nome[15], char var[15]) { // adiciona um no na ABB
    //? eh o primeiro elemento da ABB (raiz)
    if ((*n) == 0) {
        strcpy(pNo->nome, nome);
        strcpy(pNo->var, var);
        ++(*n);
        return true;
    }

    //? confere se o no eh maior ou menor

    else if (strcmp(nome, pNo->nome) < 0) {
        //? se o proximo endereço for nulo, adiciona. caso contrario continua a busca
        if (pNo->esq == NULL) {
            
            No* novo = noCria(nome, var);
            if (!novo)
                return false;

            pNo->esq = novo;
            ++(*n);
            return true;
        } else {
            return adicionaVar(pNo->esq, n, nome, var);
        }

    } else if (strcmp(nome, pNo->nome) > 0) {
        //? se o proximo endereço for nulo, adiciona. caso contrario continua a busca
        if (pNo->dir == NULL) {
            
            No* novo = noCria(nome, var);
            if (!novo)
                return false;
                
            pNo->dir = novo;
            ++(*n);
            return true;
        } else {
            return adicionaVar(pNo->dir, n, nome, var);
        }
    } else {
        printf("Erro, variavel ja existente\n");
        return false;
    }
}

No* noCria(char nome[15], char var[15]) { // aloca memoria para um novo no
    No* novo = (No*) malloc(sizeof(No));
    if (!novo)
        return NULL;

    novo->dir = NULL;
    novo->esq = NULL;
    strcpy(novo->nome, nome);
    strcpy(novo->var, var);

    return novo;
}

No* noBusca(No* pNo, int n, char nome[15]) { // procura por um no na ABB e retorna ele se encontrar
    if (n == 0) // arvore eh vazia
        return NULL;
    if (!pNo) //? caso base: nao encontrou o no
        return pNo;
    else if (strcmp(nome, pNo->nome) < 0) //? se o no for maior vai pra esquerda
        return noBusca(pNo->esq, n, nome);
    else if (strcmp(nome, pNo->nome) > 0) //? se o no for menor vai pra direita
        return noBusca(pNo->dir, n, nome);
    else { //? se for igual, encontrou
        return pNo;
    }
}

void destroiEscopo(No* pNo) { // desaloca todos os nos da ABB
    if (!pNo)
        return;

    //? desaloca os filhos primeiro e depois o pai
    destroiEscopo(pNo->esq);
    destroiEscopo(pNo->dir);
    free(pNo);
} 