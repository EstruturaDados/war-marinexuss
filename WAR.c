#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Estrutura de um território
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// Sorteia uma missão e atribui ao jogador
void atribuirMissao(char** missao, char* missoes[], int total) {
    int i = rand() % total;
    *missao = (char*) malloc(strlen(missoes[i]) + 1);
    strcpy(*missao, missoes[i]);
}

// Mostra a missão do jogador
void exibirMissao(char* missao) {
    printf("Sua missão: %s\n\n", missao);
}

// Ataque simples entre territórios
void atacar(Territorio* atacante, Territorio* defensor) {
    int dadoA = rand() % 6 + 1;
    int dadoD = rand() % 6 + 1;

    printf("%s (%d tropas) ataca %s (%d tropas)\n",
           atacante->nome, atacante->tropas, defensor->nome, defensor->tropas);

    if(dadoA > dadoD) {
        printf("Ataque bem-sucedido!\n");
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = atacante->tropas / 2;
    } else {
        printf("Ataque falhou!\n");
        atacante->tropas -= 1;
    }
    printf("\n");
}

// Mostra todos os territórios
void exibirMapa(Territorio* mapa, int tamanho) {
    printf("Mapa atual:\n");
    for(int i=0; i<tamanho; i++) {
        printf("%s - Cor: %s - Tropas: %d\n", mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
    printf("\n");
}

// Verifica se a missão foi cumprida (exemplo simples)
int verificarMissao(char* missao, Territorio* mapa, int tamanho) {
    if(strcmp(missao, "Conquistar 3 territorios seguidos") == 0) {
        int cont = 0;
        for(int i=0; i<tamanho; i++) {
            if(strcmp(mapa[i].cor, "Verde") == 0) cont++;
            else cont = 0;

            if(cont >= 3) return 1;
        }
    }
    return 0;
}

// Libera memória alocada
void liberarMemoria(Territorio* mapa, char* missao) {
    free(mapa);
    free(missao);
}

int main() {
    srand(time(NULL)); // números aleatórios

    // Vetor de missões
    char* missoes[5] = {
        "Conquistar 3 territorios seguidos",
        "Eliminar todas as tropas da cor Vermelha",
        "Controlar todos os territorios de cor Azul",
        "Ter pelo menos 10 tropas em um unico territorio",
        "Conquistar 2 territorios adversarios seguidos"
    };

    int nTerritorios = 5;
    Territorio* mapa = (Territorio*) malloc(nTerritorios * sizeof(Territorio));

    // Inicializa territórios
    strcpy(mapa[0].nome, "Acre"); strcpy(mapa[0].cor, "Verde"); mapa[0].tropas = 3;
    strcpy(mapa[1].nome, "Bahia"); strcpy(mapa[1].cor, "Vermelha"); mapa[1].tropas = 2;
    strcpy(mapa[2].nome, "Ceara"); strcpy(mapa[2].cor, "Verde"); mapa[2].tropas = 1;
    strcpy(mapa[3].nome, "Distrito"); strcpy(mapa[3].cor, "Vermelha"); mapa[3].tropas = 2;
    strcpy(mapa[4].nome, "Espírito"); strcpy(mapa[4].cor, "Verde"); mapa[4].tropas = 2;

    char* missaoJogador = NULL;
    atribuirMissao(&missaoJogador, missoes, 5);
    exibirMissao(missaoJogador);

    // Turnos do jogo
    for(int turno=1; turno<=5; turno++) {
        printf("Turno %d\n", turno);
        exibirMapa(mapa, nTerritorios);
        atacar(&mapa[0], &mapa[1]);

        if(verificarMissao(missaoJogador, mapa, nTerritorios)) {
            printf("Parabéns! Missão cumprida!\n");
            break;
        }
    }

    liberarMemoria(mapa, missaoJogador);
    return 0;
}
