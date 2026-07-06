#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define n 24

char arr[n][n];
bool redLink[n][n], blackLink[n][n];

typedef enum 
{
    red = 0,
    black = 1,
    empty = 2,
} Player;
void playerturn(Player x){
    if(x==red) printf("[RED] type command/pin>>> ");
    else       printf("[BLACK] type command/pin>>> ");
}

void print_board(void){
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            char ch = arr[i][j];

            if (ch == 'r') {
                printf("\033[31m%2c\033[0m", ch);
            }
            else if (ch == 'b') {
                printf("\033[34m%2c\033[0m", ch);
            }
            else if (ch == 'R' && redLink[i][j]) {  
                printf("\033[1;31m%2c\033[0m", ch);
            }
            else if (ch == 'B' && blackLink[i][j]) { 
                printf("\033[1;34m%2c\033[0m", ch);
            }
            else {
                printf("%2c", ch);
            }
        }
        printf("\n");
    }
}

void grid_generate(void){
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            redLink[i][j] = false;
            blackLink[i][j] = false;

            if (j == 1 || j == n - 2 ) {
                arr[i][j] = 'r';
            }
            else if (i == 1 || i == n - 2 ) {
                arr[i][j] = 'b';
            }
            else {
                arr[i][j] = '.';
            }
        }
    }
    print_board();
}

void helpmenu(void){
    printf("\033[0;32m");
    printf("Commands\n");
    printf("\033[0m");
    printf("  show  -   prints the live board\n");
    printf("  help  -   shows this menu\n");
    printf("  quit  -   quit the program\n");
    printf("First type: c (command), or g (grid actions).\n\n");

    printf("\033[0;32m");
    printf("Grid actions (after typing g):\n");
    printf("\033[0m");
    printf("  p     - place a pin, then enter: r c\n");
    printf("  l     - link two pins, then enter: r1 c1 r2 c2\n\n");

    printf("\033[0;32m");
    printf("Some important points:\n");
    printf("\033[0m");
    printf("  - Only on an empty '.' cell can a pin be placed\n");
    printf("  - Pins must be inside rows/cols 2..%d (not on colored borders)\n", n-3);
    printf("\n");
}

bool inb(int r,int c){ return r>=0 && r<n && c>=0 && c<n; }

bool diff_knight(int r1, int c1, int r2, int c2){
    int rdiff =  r2-r1;
    if(rdiff<0) rdiff = -rdiff;
    int cdiff = c2 - c1;
    if(cdiff<0) cdiff = -cdiff;
    return (rdiff==1 && cdiff==2 )||(rdiff==2 && cdiff==1);
}

bool safe_place(Player p, int r, int c)
{
    (void)p; 
    if (!inb(r,c)) return false;

    if (r <= 1 || r >= n-2 || c <= 1 || c >= n-2) return false;

    if (arr[r][c] != '.') return false;

    return true;
}

bool place_pin(Player p, int r, int c){
    if (!safe_place(p,r,c)) return false;
    arr[r][c] = (p == red) ? 'R' : 'B';
    return true;
}

void safecoord(int r, int c){
    if(r<=1 || r>=n-2 || c<=1 || c>=n-2){
        printf("Invalid Input\n");
    }
}

bool linkBanao(Player p, int r1, int c1, int r2, int c2 ){
    if (!inb(r1,c1) || !inb(r2,c2)) return false;
    if (!diff_knight(r1, c1, r2, c2)) return false;

    if (p == red) {
        if (arr[r1][c1] != 'R' || arr[r2][c2] != 'R') return false;
        redLink[r1][c1] = true;
        redLink[r2][c2] = true;
    }
    else if (p == black) {
        if (arr[r1][c1] != 'B' || arr[r2][c2] != 'B') return false;
        blackLink[r1][c1] = true;
        blackLink[r2][c2] = true;
    }
    else {
        return false;
    }

    return true;
}

bool is_red_cell(int r, int c) {
    return arr[r][c] == 'R' || arr[r][c] == 'r';
}
bool is_black_cell(int r, int c) {
    return arr[r][c] == 'B' || arr[r][c] == 'b';
}

int dr[8] = { -2,-2,-1,-1, 1, 1, 2, 2 };
int dc[8] = { -1, 1,-2, 2,-2, 2,-1, 1 };

bool dfs_red(int r, int c, bool visited[n][n]) {
    if (!inb(r,c) || !is_red_cell(r,c) || visited[r][c])
        return false;

    visited[r][c] = true;
    if (c == n-2 && arr[r][c] == 'r')
        return true;

    for (int k = 0; k < 8; k++) {
        int nr = r + dr[k];
        int nc = c + dc[k];
        if (inb(nr,nc) && is_red_cell(nr,nc) && diff_knight(r,c,nr,nc)) {
            if (dfs_red(nr,nc,visited)) return true;
        }
    }
    return false;
}

bool dfs_black(int r, int c, bool visited[n][n]) {
    if (!inb(r,c) || !is_black_cell(r,c) || visited[r][c])
        return false;

    visited[r][c] = true;
    if (r == n-2 && arr[r][c] == 'b')
        return true;

    for (int k = 0; k < 8; k++) {
        int nr = r + dr[k];
        int nc = c + dc[k];
        if (inb(nr,nc) && is_black_cell(nr,nc) && diff_knight(r,c,nr,nc)) {
            if (dfs_black(nr,nc,visited)) return true;
        }
    }
    return false;
}

bool black_wins(void) {
    bool visited[n][n] = { false };
    for (int c = 0; c < n; c++) {
        if (arr[1][c] == 'b') {
            if (dfs_black(1, c, visited)) return true;
        }
    }
    return false;
}

bool red_wins(void) {
    bool visited[n][n] = { false };
    for (int r = 0; r < n; r++) {
        if (arr[r][1] == 'r') {
            if (dfs_red(r, 1, visited)) return true;
        }
    }
    return false;
}

int main(void)
{
    char p;               
    char action;          
    char command[100];
    int r, c, r1, c1, r2, c2;

    printf("\033[31m");//red ka ansi code
    printf(" /$$$$$$$$ /$$      /$$ /$$$$$$ /$$   /$$ /$$$$$$$$\n");
    printf("\033[34m");//blue ka ansi code
    printf("|__  $$__/| $$  /$ | $$|_  $$_/| $$  / $$|__  $$__/\n");
    printf("\033[31m");
    printf("   | $$   | $$ /$$$| $$  | $$  |  $$/ $$/   | $$   \n");
    printf("\033[34m");
    printf("   | $$   | $$/$$ $$ $$  | $$   \\  $$$$/    | $$   \n");
    printf("\033[31m");
    printf("   | $$   | $$$$_  $$$$  | $$    >$$  $$    | $$   \n");
    printf("\033[34m");
    printf("   | $$   | $$$/ \\  $$$  | $$   /$$/\\  $$   | $$   \n");
    printf("\033[31m");
    printf("   | $$   | $$/   \\  $$ /$$$$$$| $$  \\ $$   | $$   \n");
    printf("\033[34m");
    printf("   |__/   |__/     \\__/|______/|__/  |__/   |__/   \n");
    printf("\033[0m\n\n");

    grid_generate();
    printf("\nType 'c' for commands or 'g' for grid actions.\n");
    printf("Use 'c' then 'help' for help menu.\n\n");

    Player x = red;

    while(1){
        playerturn(x);
        printf("(c = command, g = grid): ");
        if (scanf(" %c", &p) != 1) break;

        if(p=='c'){
            printf("Enter command (help/show/quit): ");
            if (scanf(" %99s", command) != 1) continue;

            if(strcmp(command, "help")==0) {
                helpmenu();
                continue;
            }
            if(strcmp(command, "show")==0) {
                print_board();
                continue;
            }
            if(strcmp(command, "quit")==0){
                printf("Goodbye!\n");
                break;
            }
            printf("Unknown command.\n");
        }
        else if(p=='g'){
            printf("<<< p = place pin; l = link pins >>> ");
            if (scanf(" %c", &action) != 1) continue;

            if(action == 'p'){
                printf("Enter r c: ");
                if (scanf("%d %d", &r, &c) != 2) {
                    printf("Invalid input.\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    continue;
                }

                if (!place_pin(x, r, c)) {
                    printf("Invalid Input (out of range, on border, or not empty)\n");
                    continue;
                }

                print_board();

                if (x == red && red_wins()) {
                    printf("RED wins!\n");
                    break;
                }
                if (x == black && black_wins()) {
                    printf("BLACK wins!\n");
                    break;
                }

                x = (x == red) ? black : red;
            }
            else if(action =='l'){
                printf("Enter r1 c1 r2 c2 for linking: ");
                if (scanf("%d %d %d %d", &r1, &c1, &r2, &c2) != 4) {
                    printf("Invalid input.\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    continue;
                }

                if (!linkBanao(x, r1, c1, r2, c2)) {
                    printf("Invalid Link. Pins must be placed in a knight 'L' move.\n");
                    continue;
                }

                print_board();
                x = (x == red) ? black : red;
            }
            else {
                printf("Use p or l!\n");
            }
        }
        else {
            printf("Please type 'c' or 'g'.\n");
        }
    }

    return 0;
}
