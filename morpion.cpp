

// Tic-Tac-Toe Game
#include <stdio.h>
#include <conio.h>
#include <windows.h>

#define TAILLE 3

char grille[TAILLE][TAILLE];
int tour; // 0 = joueur (X), 1 = IA (O)

void gotoxy(int x, int y) {
    COORD c = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void resetMorpion() {
    for (int i = 0; i < TAILLE; i++)
        for (int j = 0; j < TAILLE; j++)
            grille[i][j] = ' ';
    tour = 0;
}

void afficherMorpion() {
    gotoxy(0, 0);
    for (int i = 0; i < TAILLE; i++) {
        printf(" %c | %c | %c\n", grille[i][0], grille[i][1], grille[i][2]);
        if (i < TAILLE - 1) printf("-----------\n");
    }
}

int verifierGain(char joueur) {
    for (int i = 0; i < TAILLE; i++) {
        if ((grille[i][0] == joueur && grille[i][1] == joueur && grille[i][2] == joueur) ||
            (grille[0][i] == joueur && grille[1][i] == joueur && grille[2][i] == joueur))
            return 1;
    }
    if ((grille[0][0] == joueur && grille[1][1] == joueur && grille[2][2] == joueur) ||
        (grille[0][2] == joueur && grille[1][1] == joueur && grille[2][0] == joueur))
        return 1;
    return 0;
}

int morpionMain() {
    SetConsoleOutputCP(CP_UTF8);
    resetMorpion();
    
    while (1) {
        afficherMorpion();
        
        if (verifierGain('X')) { printf("\nVous gagnez!\n"); break; }
        if (verifierGain('O')) { printf("\nIA gagne!\n"); break; }
        
        if (tour == 0) {
            printf("\nVotre coup (0-8): ");
            int pos;
            scanf("%d", &pos);
            if (pos >= 0 && pos < 9 && grille[pos/3][pos%3] == ' ')
                grille[pos/3][pos%3] = 'X';
            tour = 1;
        } else {
            for (int i = 0; i < TAILLE; i++)
                for (int j = 0; j < TAILLE; j++)
                    if (grille[i][j] == ' ') {
                        grille[i][j] = 'O';
                        tour = 0;
                        goto next;
                    }
            next:;
        }
    }
    return 0;
}

int main() {
    morpionMain();
    return 0;
}