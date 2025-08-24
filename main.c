#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int nivel;

    printf("----- JOGO DA FORCA -----");
    while (1){
        printf("\nEscolha o nivel de dificuldade do jogo;\n 1. 10 tentativas, 2. 8 tentaivas 3. 6 tentativas: ");
        scanf("%d", &nivel);
        if (nivel > 0 && nivel < 4) {
            break;
        } else {
            printf("\nNivel invalido, tente novamente.");
        }
    }

    char segredo[30], revelado[30];
    char chute;
    int erros = 0, i, j, t, letra;
    int vitorias[2] = {0, 0}, adivinho, tentativas[] = {0, 10, 8, 6};
    int rodadas;

    printf("\nDigite o numero de rodadas: ");
    scanf("%d", &rodadas);

    for (i = 0; i < rodadas; i ++) {
        int enforcador = (i % 2) + 1;
        if (enforcador == 1) {
            adivinho = 2;
        } else {
            adivinho = 1;
        }

        char chutesAnteriores[26] = "";
        int totalChutes = 0;

        printf("\n----- Rodada #%d -----", i + 1);
        printf("\nJogador #%d digite o segredo da forca: ", enforcador);
        setbuf(stdin, NULL);
        fgets(segredo, sizeof(segredo), stdin);
        segredo[strcspn(segredo, "\n")] = 0;

        int tamanho_segredo = strlen(segredo);
        for (t = 0; t < tamanho_segredo; t++) {
            revelado [t] = '_';
        }
        revelado[tamanho_segredo] = '\0';

        erros = 0;

        while(erros < tentativas[nivel] && strcmp(segredo, revelado) != 0){
            printf("\nA palavra e: %s", revelado);
            printf("\nQuantidade de chutes restantes: %d", tentativas[nivel] - erros);
            printf("\nChutes anteriores: %s", chutesAnteriores);
            printf("\nJogador #%d digite seu chute: ", adivinho);
            scanf(" %c", &chute);

            if (strchr(chutesAnteriores, chute) != NULL) {
            printf("Voce ja chutou a letra '%c'. Tente novamente\n", chute);
            continue;
            }
            chutesAnteriores[totalChutes] = chute;
            totalChutes++;
            chutesAnteriores[totalChutes] = '\0';


            int letra_encontrada = 0;
            for (letra = 0; letra < tamanho_segredo; letra ++) {
                if (chute == segredo[letra]) {
                    revelado[letra] = chute;
                    letra_encontrada = 1;
                }
            }
            if(letra_encontrada == 0) {
                printf("\nLetra errada, tente novamente");
                erros ++;
            }
        }

        if (strcmp(segredo, revelado) == 0) {
            printf("\nJogador #%d venceu a rodada! A palavra era: %s\n", adivinho, segredo);
            vitorias[adivinho - 1] ++;
        } else {
            printf("\nJogador #%d perdeu a rodada! A palavra era: %s\n", adivinho, segredo);
            vitorias[enforcador - 1]++;
        }
    }

    printf ("\n----- FIM DE JOGO -----");
    if (vitorias[0] > vitorias[1]) {
        printf ("\nJogador #1 venceu o jogo!!");
    }
    if (vitorias[1] > vitorias[0]) {
        printf ("\nJogador #2 venceu o jogo!!");
    }
    if (vitorias[1] == vitorias[0]) {
        printf ("\nEmpate!!");
    }

    return 0;
}
