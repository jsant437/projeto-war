#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

/* ====================== DECLARAÇÕES DE FUNÇÕES ====================== */
Territorio* cadastrarTerritorios(int qtd);
void exibirTerritorios(Territorio* mapa, int qtd);

void atacar(Territorio* atacante, Territorio* defensor);

void atribuirMissao(char* destino, char* missoes[], int totalMissoes);
void exibirMissao(const char* missao);
int verificarMissao(char* missao, Territorio* mapa, int tamanho);

void liberarMemoria(Territorio* mapa, char* missao1, char* missao2);


/* ============================ FUNÇÃO MAIN ============================ */
int main() {
    srand(time(NULL));

    /* ======== Vetor de missões ======== */
    char* missoes[] = {
        "Conquistar 2 territorios",
        "Eliminar todas as tropas da cor vermelha",
        "Controlar 3 territórios verdes",
        "Ter um território com mais de 10 tropas",
        "Reduzir qualquer inimigo para 0 tropas"
    };
    int totalMissoes = 5;

    /* ======== Cadastro e mapa ======== */
    int qtd;
    printf("Quantidade de territorios: ");
    scanf("%d", &qtd);
    getchar();

    Territorio* mapa = cadastrarTerritorios(qtd);

    /* ======== Missão dinâmica de cada jogador ======== */
    char* missao1 = (char*)malloc(100);
    char* missao2 = (char*)malloc(100);

    atribuirMissao(missao1, missoes, totalMissoes);
    atribuirMissao(missao2, missoes, totalMissoes);

    printf("\nJogador 1 - Sua missao: ");
    exibirMissao(missao1);

    printf("\nJogador 2 - Sua missao: ");
    exibirMissao(missao2);

    int turno = 1;

    /* ==================== LOOP DE BATALHA ==================== */
    while (1) {
        printf("\n===== TURNO DO JOGADOR %d =====\n", turno);

        exibirTerritorios(mapa, qtd);

        int atk, def;

        printf("\nEscolha território atacante (-1 para sair): ");
        scanf("%d", &atk);
        getchar();
        if (atk == -1) break;

        printf("Escolha território defensor: ");
        scanf("%d", &def);
        getchar();

        if (atk < 0 || atk >= qtd || def < 0 || def >= qtd) {
            printf("Índice inválido.\n");
            continue;
        }

        if (strcmp(mapa[atk].cor, mapa[def].cor) == 0) {
            printf("Você não pode atacar um território da mesma cor.\n");
            continue;
        }

        atacar(&mapa[atk], &mapa[def]);

        /* ===== Verificação de missões ===== */
        if (turno == 1 && verificarMissao(missao1, mapa, qtd)) {
            printf("\n*** JOGADOR 1 CUMPRIU SUA MISSAO! ***\n");
            break;
        }
        if (turno == 2 && verificarMissao(missao2, mapa, qtd)) {
            printf("\n*** JOGADOR 2 CUMPRIU SUA MISSAO! ***\n");
            break;
        }

        /* Alterna jogador */
        turno = (turno == 1 ? 2 : 1);
    }

    liberarMemoria(mapa, missao1, missao2);
    return 0;
}


/* ====================== FUNÇÃO: CADASTRO ====================== */
Territorio* cadastrarTerritorios(int qtd) {
    Territorio* mapa = (Territorio*)calloc(qtd, sizeof(Territorio));

    for (int i = 0; i < qtd; i++) {
        printf("\nCadastro do território %d\n", i);

        printf("Nome: ");
        fgets(mapa[i].nome, 30, stdin);
        mapa[i].nome[strcspn(mapa[i].nome, "\n")] = '\0';

        printf("Cor: ");
        fgets(mapa[i].cor, 10, stdin);
        mapa[i].cor[strcspn(mapa[i].cor, "\n")] = '\0';

        printf("Tropas: ");
        scanf("%d", &mapa[i].tropas);
        getchar();
    }

    return mapa;
}


/* ====================== FUNÇÃO: EXIBIÇÃO ====================== */
void exibirTerritorios(Territorio* mapa, int qtd) {
    for (int i = 0; i < qtd; i++) {
        printf("\nTerritório %d\n", i);
        printf("Nome: %s\n", mapa[i].nome);
        printf("Cor: %s\n", mapa[i].cor);
        printf("Tropas: %d", mapa[i].tropas);
    }
    printf("\n");
}


/* ====================== FUNÇÃO: ATAQUE ====================== */
void atacar(Territorio* atacante, Territorio* defensor) {
    int dAtk = (rand() % 6) + 1;
    int dDef = (rand() % 6) + 1;

    printf("\n%s (%s) atacou %s (%s)\n",
        atacante->nome, atacante->cor,
        defensor->nome, defensor->cor);

    printf("Ataque: %d | Defesa: %d\n", dAtk, dDef);

    if (dAtk > dDef) {
        printf("Ataque bem-sucedido! Território conquistado.\n");
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = atacante->tropas / 2;
    }
    else {
        printf("O defensor resistiu. O atacante perdeu 1 tropa.\n");
        if (atacante->tropas > 0) atacante->tropas--;
    }
}


/* ====================== FUNÇÃO: ATRIBUIR MISSÃO ====================== */
void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    int idx = rand() % totalMissoes;
    strcpy(destino, missoes[idx]);
}


/* ====================== FUNÇÃO: EXIBIR MISSÃO ====================== */
void exibirMissao(const char* missao) {
    printf("%s\n", missao);
}


/* ====================== FUNÇÃO: VERIFICAR MISSÃO ====================== */
int verificarMissao(char* missao, Territorio* mapa, int tamanho) {

    /* ===== MISSÃO 1: conquistar 2 territórios (qualquer cor repetida 2x) ===== */
    if (strstr(missao, "Conquistar 2") != NULL) {
        for (int i = 0; i < tamanho; i++) {
            for (int j = i + 1; j < tamanho; j++) {
                if (strcmp(mapa[i].cor, mapa[j].cor) == 0)
                    return 1;
            }
        }
    }

    /* ===== MISSÃO 2: eliminar vermelha ===== */
    if (strstr(missao, "vermelha") != NULL) {
        int existe = 0;
        for (int i = 0; i < tamanho; i++)
            if (strcmp(mapa[i].cor, "vermelha") == 0)
                existe = 1;
        if (!existe) return 1;
    }

    /* ===== MISSÃO 3: três verdes ===== */
    if (strstr(missao, "3 territórios verdes") != NULL) {
        int cont = 0;
        for (int i = 0; i < tamanho; i++)
            if (strcmp(mapa[i].cor, "verde") == 0)
                cont++;
        if (cont >= 3) return 1;
    }

    /* ===== MISSÃO 4: território com mais de 10 tropas ===== */
    if (strstr(missao, "mais de 10") != NULL) {
        for (int i = 0; i < tamanho; i++)
            if (mapa[i].tropas > 10)
                return 1;
    }

    /* ===== MISSÃO 5: reduzir a 0 tropas ===== */
    if (strstr(missao, "0 tropas") != NULL) {
        for (int i = 0; i < tamanho; i++)
            if (mapa[i].tropas == 0)
                return 1;
    }

    return 0;
}


/* ====================== FUNÇÃO: LIBERAR MEMÓRIA ====================== */
void liberarMemoria(Territorio* mapa, char* missao1, char* missao2) {
    free(mapa);
    free(missao1);
    free(missao2);
}
