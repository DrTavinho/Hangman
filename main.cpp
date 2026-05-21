#define _WIN32_WINNT 0x0500	//precisa disso ANTES DE WINDOWS.H pra travar a redimensão da janela
#include <iostream>
#include <windows.h>
#include <time.h>
#include <conio.h>
#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <iostream>
#include <string.h>
#include <stdlib.h>

using namespace std;
HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

void h0(), h1(), h2(), h3(), h4(), h5(), h6(), getWords(), salvar(), rngPalavra(), printHangman();
void concatenar_letra(char texto[], char letra), gerar(), printDisplay(), hud(), printUtilizadas(), loadFromFile();


typedef struct {
    char n[256];
} estrutura;
estrutura palavra[9999];

FILE * fp;

int erros = 0, acertos = 0, streak = 0, hstreak = 0, quantPalavras, countAcertos, pontos, hpontos;
bool game = true;
char obj[256], utilizadas[27], erradas[27], acertas[27];

#include "Prints.h"

int main(int argc, char** argv) {
	
	time_t t;
	srand((unsigned) time(&t));
	setlocale(LC_ALL, "Portuguese");
	SetConsoleTextAttribute(h,15);
	
	SetConsoleTitle("Hangman - By: DrT");
	
	//mudar a forma da janela
    HWND wh = GetConsoleWindow();
    MoveWindow(wh, 200, 10, 450, 350, TRUE);
	
	//janela não pode ser redimensionada!
	HWND consoleWindow = GetConsoleWindow(); 
    SetWindowLong(consoleWindow, GWL_STYLE, GetWindowLong(consoleWindow, GWL_STYLE) & ~WS_MAXIMIZEBOX & ~WS_SIZEBOX);
	
	fp = fopen("palavras.txt", "a");
	fclose(fp);
	
	loadFromFile();
	salvar();
	
	getWords();
	
	gerar();
	
}

void gerar(){
	
	fflush(stdin);
	memset(utilizadas,0,sizeof(utilizadas));
	memset(erradas,0,sizeof(erradas));
	memset(acertas,0,sizeof(acertas));
	erros = 0;
	
	system("cls");
	rngPalavra();
	
	hud();
	
	while(game) {
		
		fflush(stdin);
		char ch = tolower(getch());
		
		if((ch >= 97 && ch <= 122)){
			
			if(strchr(utilizadas, ch) || strchr(erradas, ch)){ //apertou tecla ja usada
				
				//deixar vazar
				
			} else if(strchr(obj, ch) || strchr(obj, toupper(ch))){ //apertou tecla usada na palavra
				
				concatenar_letra(erradas, ' ');
				concatenar_letra(utilizadas, ch);
				concatenar_letra(acertas, ch);
				printf("%c", ch);
				
			} else { //errou
				concatenar_letra(erradas, ch);
				concatenar_letra(utilizadas, ch);
				erros++;
			}
			
			countAcertos = 0;
			
			for(int i = 0; i < strlen(obj); i++){
				if(obj[i] == 32){
					countAcertos++;
					//printf("\nespaco em %d\n", i);
					//system("pause");
				}
				for(int j = 0; j < strlen(acertas); j++){
					
					if(tolower(obj[i]) == acertas[j]){
						countAcertos++;
						//printf("\nacerto obj: %c letra: %c\n", obj[i], acertas[j]);
						//system("pause");
					}
				}
				
			}
			
		}
		
		system("cls");
		if(countAcertos == (strlen(obj)-2)){
			streak++;
			if(streak > hstreak) {
				hstreak = streak;
			}
			
		}
		
		hud();
		//printf("Acertos: %d -- tamanho: %d\n", countAcertos, (strlen(obj)-2));
		
		if(countAcertos == (strlen(obj)-2)){
			if(erros == 0){
				pontos = pontos + 200;
			} else {
				pontos = pontos + (10 - erros)*10;
			}
			if(pontos > hpontos) {
				hpontos = pontos;
			}
			system("cls");
			hud();
			salvar();
			Sleep(1000);
			system("pause");
			gerar();
		}
		
	}
}

void hud(){
	//printf("----> %s", obj);  //mostrar resposta
	printHangman();
	printDisplay();
	//printf("Erros:      %s\n", erradas);
	printUtilizadas();
	
}

void printUtilizadas(){
	printf("    Utilizadas: ");
	
	for(int i = 0; i < strlen(utilizadas); i++){
		if(strchr(acertas, utilizadas[i])){
			SetConsoleTextAttribute(h,2);
		} else {
			SetConsoleTextAttribute(h,4);
		}
		printf("%c", toupper(utilizadas[i]));
	}
	SetConsoleTextAttribute(h,15);
	printf("\n");
}

void printDisplay(){
	
	printf("\n    Letras: %d\t--- ",strlen(obj)-2);
	for(int i = 0; i < (strlen(obj)-2); i++){
		
		if(strchr(acertas, tolower(obj[i]))){
			printf("%c", toupper(obj[i]));
		} else if(obj[i] == 32) {
			printf(" ");
		} else {
			printf("?");
		}
		
	}
	printf(" ---\n\n");
	
}

void getWords(){
	
	char *filename = "palavras.txt";
	FILE *fp = fopen(filename, "rb");
	
	if(fp == NULL){
		printf("Error");
		return;
	}
	
	const unsigned MAX_LENGTH = 256;
	char buffer[MAX_LENGTH];
	
	quantPalavras = 0;
	while(fgets(buffer, MAX_LENGTH, fp)){
		strcpy(palavra[quantPalavras].n, buffer);
		quantPalavras++;
	}
	
	fclose(fp);
	
}

int hstreak2, streak2, hpontos2, pontos2;
void salvar() {	
	
	//criar arquivo se não existir
	fp = fopen("stats.txt", "a");
	fclose(fp);
	
	//ler informações e armazena-las
	fp = fopen("stats.txt", "r");
	
	//while (!feof (fpointer)) {
    	fscanf(fp, "%d", &hstreak2);
	//}
	
	fclose(fp);
	
	//atualizar informações com as do arquivo
	if(hstreak2 > hstreak) {
		hstreak = hstreak2;
	}
	
	if(hpontos2 > hpontos) {
		hpontos = hpontos2;
	}
	
	//mandar informações devolta ao arquivo
	fp = fopen("stats.txt", "w");
	fprintf(fp, "%d %d %d %d", hstreak, streak, hpontos, pontos);
	fclose(fp);
	
	//printf("\n%d", hstreak);
}

void loadFromFile(){
	
	//criar arquivo se não existir
	fp = fopen("stats.txt", "a");
	fclose(fp);
	
	//ler informações e armazena-las
	fp = fopen("stats.txt", "r");
	
	//while (!feof (fpointer)) {
    	fscanf(fp, "%d %d %d %d", &hstreak2, &streak2, &hpontos2, &pontos2);
	//}
	
	fclose(fp);
	
	//atualizar informações com as do arquivo
	if(hstreak2 > hstreak) {
		hstreak = hstreak2;
	}
	
	streak = streak2;
	pontos = pontos2;
	
	//mandar informações devolta ao arquivo
	fp = fopen("stats.txt", "w");
	fprintf(fp, "%d %d %d %d", hstreak, streak, hpontos, pontos);
	fclose(fp);
	
	//printf("\n%d", hstreak);
}

void printHangman() {
	
	SetConsoleTextAttribute(h,8);
	printf("\n\t\tZoom = Ctrl + scroll\n\t Tecle uma letra, não há acentuação\n");
	SetConsoleTextAttribute(h,15);
	printf("   Sequência de Vitória: %d", streak);
	if(streak >= 100){
		printf("  ");
	} else if(streak >= 10){
		printf("   ");
	} else{
		printf("    ");
	}
	printf("Pontos: %d\n   Maior Sequência: %d", pontos, hstreak);
	if(hstreak >= 100){
		printf("       ");
	} else if(hstreak >= 10){
		printf("        ");
	} else {
		printf("         ");
	}
	printf("Maior pontuação: %d\n", hpontos);

	switch(erros){
		
		case 0:
			h0();
		break;
		
		case 1:
			h1();
		break;
		
		case 2:
			h2();
		break;
		
		case 3:
			h3();
		break;
		
		case 4:
			h4();
		break;
		
		case 5:
			h5();
		break;
		
		case 6:
			h6();
		break;
		
		default:
			gameover();
			printDisplay();
			printf("    A palavra correta era: %s", obj);
			printUtilizadas();
			Sleep(1000);
			streak = 0;
			pontos = 0;
			salvar();
			system("pause");
			gerar();
		
	}
	
}

void rngPalavra() {
	
	int rng = (rand() % quantPalavras);
	
	strcpy(obj, palavra[rng].n);
	//strcpy(obj, "Rio de Janeiro");
	
}

void concatenar_letra(char texto[], char letra){
    int tamanho = strlen(texto);
    texto[tamanho] = letra;
    texto[tamanho + 1] = '\0'; //recolocar terminador
}

/*
	SetConsoleTextAttribute(h,15);

	0 = Black
	1 = Blue
	2 = Green
	3 = Aqua
	4 = Red
	5 = Purple
	6 = Yellow
	7 = White
	8 = Gray
	9 = Light Blue
	10 = Light Green
	11 = Light Aqua
	12 = Light Red
	13 = Light Purple
	14 = Light Yellow
	15 = Bright White
*/







