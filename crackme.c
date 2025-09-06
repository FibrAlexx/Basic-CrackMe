#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ptrace.h>
#include <string.h>

int isDebuggerOn() {
    return ptrace(PTRACE_TRACEME, 0, NULL, NULL);
}

char grid[5][5] = {
    {'A','B','C','D','E'},
    {'F','G','H','I','J'},
    {'K','L','M','N','O'},
    {'P','Q','R','S','T'},
    {'U','V','W','X','Y'}
};

signed char move1[24] = {
    0xff, 0xff, 0x1, 0x2, 0x1, 0xfe,
    0xfe, 0x1, 0x2, 0x1, 0xff, 0xfe,
    0xff, 0x2, 0x2, 0xff, 0xff, 0xfe,
    0x1, 0xff, 0x2, 0x2, 0xff, 0x1
 };

signed char move2[24] = {
    0xfe, 0x2, 0x2, 0xff, 0xfe, 0xff,
    0x1, 0x2, 0x1, 0xfe, 0xfe, 0x1,
    0x2, 0x1, 0xff, 0xfe, 0x2, 0x1,
    0xfe, 0xfe, 0x1, 0xff, 0x2, 0x2
 };

void tour(char grid[5][5], unsigned char column, unsigned char row, char path[26]) {
    path[0] = grid[row][column];
    for (int i = 0; i < 0x18; i++) {
        row += move1[i];
        column += move2[i];
        path[i+1] = grid[row][column];
    }
    path[25] = '\0';
}

void print_grid(char input[]) {
    int used[26] = {0};
    for (int i = 0; i < strlen(input); i++) {
        if (input[i] >= 'A' && input[i] <= 'Y') {
            used[input[i] - 'A'] = 1;
        }
    }

    printf("  ________________________\n");
    for (int r = 0; r < 5; r++) {
        printf(" | ");
        for (int c = 0; c < 5; c++) {
            char ch = grid[r][c];
            if (used[ch - 'A']) {
                printf(" %c | ", ch);
            }
            else {
                printf("   | ");
            }
        }
        printf("\n |____|____|____|____|____|\n");
    }
    printf("\n");
}

int main() {
    unsigned char column = 0x2;
    unsigned char row = 0x2; 
    char path[26];
    char input[32];

    tour(grid, column, row, path);

    if (isDebuggerOn() != 0) {
        printf("No dynamic debugging allowed!\n");
    }

    printf("Input password : \n");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

	for (int i = 0; i < strlen(input); i++) {
        if (input[i] < 'A' || input[i] > 'Y') {
            printf("Invalid character!\n");
            exit(1);
        }
    }

    print_grid(input);

    if (strcmp(input, path) == 0) {
        printf("Well done!\n");     
    } else {
        printf("Wrong password!\n");
        exit(1);
    }

    return 0;
}