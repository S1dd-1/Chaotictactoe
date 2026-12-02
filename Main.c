#include <stdio.h>

//CHAOTIC TIC-TAC-TOE 


unsigned int seed = 12345;
FILE *history = NULL;   // move/event log file 

int  my_rand(void);
void flip(int *cell);
int  count_marks(int mat[3][3]);
int  count_owner(int mat[3][3], int player);
void random_event(int mat[3][3], int player);
void log_board(int mat[3][3]);

// Function to display the board 
void display(int mat[3][3]){
    int i, j;

    for(i=0; i<15; i++){
        for(j=0; j<3; j++){
            if(i==0||i==5||i==10){
                if(mat[i/5][j] == 2){
                    printf(" \\\\  // ");
                }
                else if(mat[i/5][j] == 1){
                    printf("  /--\\  ");
                }
                else{
                    printf("        ");
                }
            }
            else if (i==1||i==6||i==11){
                if(mat[i/5][j] == 2){
                    printf("  \\\\//  ");
                }
                else if(mat[i/5][j] == 1){
                    printf(" |    | ");
                }
                else{
                    printf("        ");
                }
            }
            else if(i==2||i==7||i==12){
                if(mat[i/5][j] == 2){
                    printf("  //\\\\  ");
                }
                else if(mat[i/5][j] == 1){
                    printf(" |    | ");
                }
                else{
                    printf("        ");
                }
            }
            else if(i==3||i==8||i==13){
                if(mat[i/5][j] == 2){
                    printf(" //  \\\\ ");
                }
                else if(mat[i/5][j] == 1){
                    printf("  \\--/  ");
                }
                else{
                    printf("        ");
                }
            }
            else if(i==4||i==9){
                printf("--------");
            }

            if(j<2){
                if(i==4||i==9)
                    printf("+");
                else if(i!=14)
                    printf("|");
            }
        }
        printf("\n");
    }
}

/* Win check.
   Returns 0 = nobody, 1 = Player 1, 2 = Player 2, 3 = BOTH have a line.
 */
int checkWin(int mat[3][3])
{
    int i;
    int found[3] = {0, 0, 0};

    for(i=0; i<3; i++)
    {
        /* rows */
        if(mat[i][0] != 0 && mat[i][0] == mat[i][1] && mat[i][1] == mat[i][2])
            found[mat[i][0]] = 1;
        /* columns */
        if(mat[0][i] != 0 && mat[0][i] == mat[1][i] && mat[1][i] == mat[2][i])
            found[mat[0][i]] = 1;
    }

    /* diagonals */
    if(mat[1][1] != 0)
    {
        if(mat[0][0] == mat[1][1] && mat[1][1] == mat[2][2])
            found[mat[1][1]] = 1;
        if(mat[0][2] == mat[1][1] && mat[1][1] == mat[2][0])
            found[mat[1][1]] = 1;
    }

    if(found[1] && found[2]) return 3;
    if(found[1]) return 1;
    if(found[2]) return 2;
    return 0;
}

//RANDOM-EVENT FUNCTIONS


int my_rand(void)
{
    seed = seed * 1103515245u + 12345u;
    return (int)((seed / 65536u) & 32767u);
}

//Swaps a single mark: Player 1 <-> Player 2. Empty squares untouched. 
void flip(int *cell)
{
    if(*cell != 0)
        *cell = 3 - *cell;
}

// Counts occupied squares. 
int count_marks(int mat[3][3])
{
    int r, c, total = 0;

    for(r = 0; r < 3; r++)
        for(c = 0; c < 3; c++)
            if(mat[r][c] != 0)
                total++;
    return total;
}

// Counts squares owned by one player. 
int count_owner(int mat[3][3], int player)
{
    int r, c, total = 0;

    for(r = 0; r < 3; r++)
        for(c = 0; c < 3; c++)
            if(mat[r][c] == player)
                total++;
    return total;
}

/* Board history file.
   O = Player 1, X = Player 2, . = empty */
void log_board(int mat[3][3])
{
    int r, c;
    for(r = 0; r < 3; r++){
        fprintf(history, "      ");
        for(c = 0; c < 3; c++){
            char ch = (mat[r][c] == 1) ? 'O' : (mat[r][c] == 2) ? 'X' : '.';
            fprintf(history, "%c ", ch);
        }
        fprintf(history, "\n");
    }
}

/* Random event (picks one of four events and applies it on the board)
     1. MULTIPLY     - an extra mark for the current player appears
     2. SWAP         - every mark on the board flips owner
     3. VANISH & NEW - one of the OPPONENT's marks is taken over
     4. CALM         - nothing happens */
void random_event(int mat[3][3], int player)
{
    int event = my_rand() % 4 + 1;
    int r, c;

    switch(event){
        case 1:
            printf("\n*** EVENT 1: MULTIPLY ***\n");
            if(count_marks(mat) < 9){
                do{
                    r = my_rand() % 3;
                    c = my_rand() % 3;
                }while(mat[r][c] != 0);

                mat[r][c] = player;
                printf("A new mark for Player %d appeared at row %d, column %d!\n",
                       player, r + 1, c + 1);
                fprintf(history, "   EVENT MULTIPLY: extra mark for Player %d at row %d, col %d\n",
                        player, r + 1, c + 1);
            }
            else{
                printf("The board is full - the mark fizzled out.\n");
                fprintf(history, "   EVENT MULTIPLY: board full, fizzled out\n");
            }
            break;

        case 2:
            printf("\n*** EVENT 2: SWAP ***\n");
            for(r = 0; r < 3; r++)
                for(c = 0; c < 3; c++)
                    flip(&mat[r][c]);
            printf("Every mark on the board changed owner!\n");
            fprintf(history, "   EVENT SWAP: every mark changed owner\n");
            break;

        case 3:
            printf("\n*** EVENT 3: VANISH & NEW ***\n");
            {
                int opponent = 3 - player;
                int n = count_owner(mat, opponent);

                if(n > 0){
                    int k = my_rand() % n;
                    int done = 0;

                    for(r = 0; r < 3 && !done; r++){
                        for(c = 0; c < 3 && !done; c++){
                            if(mat[r][c] == opponent){
                                if(k == 0){
                                    mat[r][c] = player;
                                    printf("Player %d took over row %d, column %d!\n",
                                           player, r + 1, c + 1);
                                    fprintf(history, "   EVENT VANISH & NEW: Player %d took over row %d, col %d\n",
                                            player, r + 1, c + 1);
                                    done = 1;
                                }
                                k--;
                            }
                        }
                    }
                }
                else{
                    printf("The opponent has no marks - nothing to take over.\n");
                    fprintf(history, "   EVENT VANISH & NEW: opponent has no marks, nothing changed\n");
                }
            }
            break;

        default:
            printf("\n*** EVENT 4: CALM ***\n");
            printf("Nothing happens this time...\n");
            fprintf(history, "   EVENT CALM: nothing happened\n");
            break;
    }
}

//GAME LOOP 
int main(){
    int mat[3][3] = {{0}};
    int turn = 1;
    int moves = 0;

    history = fopen("history.txt", "w");
    if(history == NULL)
    {
        printf("Could not open history.txt\n");
        return 1;
    }
    fprintf(history, "=== CHAOTIC TIC-TAC-TOE HISTORY ===\n");
    fprintf(history, "Seed: %u\n\n", seed);

    printf("Enter moves as rowcolumn (e.g. 23 = row 2, column 3). Enter 0 to quit.\n\n");
    display(mat);  

    while(1)
    {
        int choice;
        int row, col;

        printf("Player %d's turn: ", turn);
        if(scanf("%d", &choice) != 1)
        {
            int ch;
            
            if(feof(stdin))
            {
                fprintf(history, "\nInput ended.\n");
                break;
            }
            printf("Invalid entry\n\n");
            while((ch = getchar()) != '\n' && ch != EOF);
            if(ch == EOF)
            {
                fprintf(history, "\nInput ended.\n");
                break;
            }
            continue;
        }

        // enter 0 to stop the game 
        if(choice == 0)
        {
            fprintf(history, "\nGame stopped by player.\n");
            break;
        }

        row = choice / 10 - 1;
        col = choice % 10 - 1;

        if(choice < 0 || row > 2 || row < 0 || col > 2 || col < 0)
        {
            printf("Invalid entry\n\n");
        }
        else if(mat[row][col] != 0)
        {
            printf("Space already occupied\n\n");
        }
        else
        {
            int winner;

            mat[row][col] = turn;
            moves++;

            
            fprintf(history, "Move %d: Player %d -> row %d, col %d\n",
                    moves, turn, row + 1, col + 1);

            
            random_event(mat, turn);

            log_board(mat);
            display(mat);

            winner = checkWin(mat);
            if(winner == 3)
            {
                printf("Both players have a line it's a draw!\n");
                fprintf(history, "\nResult: Draw (both players have a line)\n");
                break;
            }
            if(winner)
            {
                printf("Player %d wins!\n", winner);
                fprintf(history, "\nResult: Player %d wins!\n", winner);
                break;
            }

            
            if(count_marks(mat) == 9)
            {
                printf("It's a draw!\n");
                fprintf(history, "\nResult: Draw (board full)\n");
                break;
            }

            turn = (turn == 2) ? 1 : 2;
        }
    }

    fclose(history);   
    return 0;
}
