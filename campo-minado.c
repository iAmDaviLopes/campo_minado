#include <stdio.h>
#include <stdlib.h>

int n, m; //n = LINHAS E m = COLUNAS
int tabuleiro[100][100]; //LINHAS E COLUNAS COMO 100 POR SER A QUANTIDADE MAXIMA 
int minas; //VARIAVEL QUE VAI SER UTILIZADA EM MAIS DE UMA FUNÇAO 
int qtdJogadas = 0; //VARIAVEL QUE VAI SER ATUALIZADA APOS CADA JOGADA

void tabAtt() {
	//FUNÇAO PARA ATUALIZAR O TABULEIRO JA COM AS MINAS E OS ESPAÇOS SEGUROS
	
	printf(" ");
	
	int i = 0;
	
	while(i < n) {
		printf(" %d", i + 1);
		i++;
	}
	printf(" \n");
	
	i = 0;
	while(i < n) {
		int j = 0;
		printf("%d", i + 1);
		while(j < m) { 
			if(tabuleiro[i][j] == 1) {
				printf(" x"); 
			}
			else {
				printf(" 0");
			}
			j++;
		}
		printf(" \n");
		i++;
	}
	printf("\n \n \n");
	
	//FIM DA IMPRESSAO DO TABULEIRO
	if(n * m - minas == qtdJogadas) {
		printf("FIM DE JOGO, VOCE VENCEU");
		return;
	}
	//JOGADOR SELECIONAR UMA COORDENADA 
	
	int posLinha, posColuna;
	printf("INSIRA UMA COORDENADA: ");
	scanf(" %dx%d", &posLinha, &posColuna);
	
	posLinha--;
	posColuna--;
	
	
	if (tabuleiro[posLinha][posColuna] == -1) {
		printf("AQUI TINHA UMA MINA\n");
		printf("GAME OVER BOOOOOOM");
		return;
	} 
	else if(tabuleiro[posLinha][posColuna] == 1) {
		printf("ESSA COORDENADA JA FOI REVELADA\n");
		tabAtt();
	}
	
	//posLinha >= n e posColuna >= m pois quando posto por exemplo no limite da matriz, ocorria erro
	//>= pq o indice comeca em 0
	else if(posLinha >= n || posLinha < 0 || posColuna >= m || posColuna < 0) {
		printf("ESSA COORDENADA NAO EXISTE\n");
		tabAtt();
	}
	else if(tabuleiro[posLinha][posColuna] == 0) {
		tabuleiro[posLinha][posColuna] = 1; 
		int qtdBombas = 0;
		int i = -1;
		while(i <= 1) {
			int j = -1;
			while(j <= 1) {
				if(tabuleiro[posLinha + i][posColuna + j] == - 1) {
					qtdBombas++;
				} 
				j++;
			}
			i++;
		}
		printf("HA %d BOMBAS POR PERTO\n", qtdBombas);
		qtdJogadas++;
			
		printf("\n");
			
		tabAtt();	
	}
}



void minasGerais() {
	//FUNÇAO PARA DECIDIR QUANTIDADE DE MINAS, BEM COMO SELECIONAR SUAS POSICOES 
	
	printf("QUANTIDADE DE POSICOES: %d\n \n", n * m);
	printf("INSIRA A QUANTIDADE DE MINAS: ");
	scanf(" %d", &minas);
	int i = minas;
	if(minas >= n * m) {
		printf("                QUANTIDADE NAO PERMITIDA\n");
		printf("A QUANTIDADE DE MINAS TEM QUE SER MENOR QUE A DE POSICOES NO TABULEIRO\n");
		minasGerais();
	}
	else if(minas <= 0) {
		printf("       QUANTIDADE INVALIDA\n"); 
		printf("EH NECESSARIO NO MINIMO UMA MINA NO JOGO\n");
		minasGerais();
	}
	else {
		while(i > 0) {
			int minaN, minaM;
			printf("SELECIONE A POSICAO DA MINA: ");
			scanf(" %dx%d", &minaN, &minaM);
			minaN--;
			minaM--;
		
			//>= pq o indice comeca em 0
		
			if(minaN >= n || minaM >= m || minaN < 0 || minaM < 0) {
				printf("INVALIDO\n");
				i++;
			}
			else if(tabuleiro[minaN][minaM] == -1) {
				printf("INVALIDO\n");
				printf("COORDENADA JA PREENCHIDA\n");
				i++;
			}
			else {
				tabuleiro[minaN][minaM] = -1;
			}
			i--;	
		}
		
	}
	getchar();
	system("cls");
	
	tabAtt();
}

void tab () {
	//FUNÇAO PARA DECIDIR O TAMANHO DO TAB
	
	printf(" \n");
	printf("tamanho do tab: ");
	scanf(" %dx%d", &n, &m);
	
	if(n != m) {
		printf("TAMANHO INVALIDO\n");
		printf("O NUMERO DE LINHAS E COLUNAS DEVEM SER IGUAIS\n");
		tab();
	}
	else if(n < 5 || n > 100) {
		printf("TAMANHO INVALIDO\n");
		printf("O MINIMO DO TABULEIRO DEVE SER TAMANHO 5 E O MAXIMO 100\n");
		tab();
	}
	else {
		printf(" ");
		int i = 0;
		while(i < n) {
			printf(" %d", i + 1);
			i++;
		}
		printf(" \n");
		i = 0;
		while(i < n) {
			int j = 0;
			printf("%d", i + 1);
			while(j < m) { 
				tabuleiro[i][j] = 0;
				printf(" 0"); 
				j++;
			}
			printf(" \n");
			i++;
		}
		printf("\n \n \n");
		minasGerais();
	}
}

void iniciar() {
	//FUNÇAO DECLARADA PARA INICIAR O JOGO
	printf("\n \n \n    deseja iniciar?\n");
	printf("sim (digite 1) | nao (digite 0) \n");
	printf("");
	int n;
	scanf("        %d", &n); 
	
	if(n == 0) {
		printf("    fechando o jogo");
		return;
	}
	else if(n == 1) {
		printf("    iniciando o jogo\n \n \n");
		
		tab();
	
	}
	else {
		printf("         erro");
		return;
	}
}

void main() {
	//COMEÇO 
	printf("     CAMPO MINADO   \n");
	iniciar();
}
