#include<stdio.h>

/*   ============================================================
   CHAOTIC TIC-TAC-TOE
   ------------------------------------------------------------
   This file contains:
     1. The original Main.c game (board display, win check, loop)
     2. Random-event code merged in from "Correct chat gpt file.c"

   The original code has NOT been changed. The only additions are:
     - a self-contained pseudo-random number generator (no rand())
     - four random board events (MULTIPLY, SWAP, VANISH & NEW, CALM)
     - a trigger inside main() (marked "ADDED") that fires 0-3
       events after every legal move
     - a full-board draw check (marked "ADDED") because events can
       fill the board before the normal 9-move draw check is reached
   ============================================================ */

/* ------------------------------------------------------------
   ADDED: RANDOM-EVENT ENGINE (from "Correct chat gpt file.c")
   ------------------------------------------------------------
   We use our own little random generator instead of rand() so the
   event sequence is completely reproducible. Change the seed below
   if you want a different sequence of events. */

int seed = 12345;

// Forward declarations for the added helper functions
int  my_rand(void);
void flip(int *cell);
int  count_marks(int mat[3][3]);
void random_event(int mat[3][3], int player);

// * *Function to display the game in board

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

// win-condition :P
int checkWin(int mat[3][3])
{
    int i;

    for(i=0; i<3; i++)
    {
        // ts is rows
        if(mat[i][0] != 0 && mat[i][0] == mat[i][1] && mat[i][1] == mat[i][2])
        {
            return mat[i][0];
        }
        // ts is columns
        if(mat[0][i] != 0 && mat[0][i] == mat[1][i] && mat[1][i] == mat[2][i])
        {
            return mat[0][i];
        }
    }

    // ts is diagonals
    if(mat[1][1] != 0)
    {
        if(mat[0][0] == mat[1][1] && mat[1][1] == mat[2][2])
        {
            return mat[1][1];
        }
        if(mat[0][2] == mat[1][1] && mat[1][1] == mat[2][0])
        {
            return mat[1][1];
        }
    }

    return 0;
}

/* ============================================================
   ADDED: RANDOM-EVENT FUNCTIONS
   ============================================================ */

/* ~ starter random function
   A tiny linear-congruential generator. It needs no extra header
   and returns a value between 0 and 32767. */
int my_rand(void)
{
    seed = seed * 1103515245 + 12345;
    return (seed / 65536) & 32767;
}

/* ** Flipper
   Swaps a single mark: Player 1 becomes Player 2 and vice versa.
   Empty squares (0) are left alone. */
void flip(int *cell)
{
    if(*cell != 0)
        *cell = 3 - *cell;
}

/* ** Counter Boy
   Counts how many squares on the board are occupied.
   Used by the events and by the extra full-board draw check. */
int count_marks(int mat[3][3])
{
    int r, c, total = 0;

    for(r = 0; r < 3; r++){
        for(c = 0; c < 3; c++){
            if(mat[r][c] != 0)
                total++;
        }
    }
    return total;
}

/* ** Random Events
   Picks one of four events and applies it to the board:
     1. MULTIPLY     - an extra mark for the current player appears
     2. SWAP         - every mark on the board flips owner
     3. VANISH & NEW - a random occupied square is taken over
     4. CALM         - nothing happens

   Feel free to add more events to the switch below. */
void random_event(int mat[3][3], int player)
{
    int event = my_rand() % 4 + 1;
    int r, c;

    switch(event){
        case 1:
            printf("\n*** EVENT 1: MULTIPLY ***\n");
            /* The draft version stored the value 4 or 5 in the cell,
               but display() and checkWin() only understand 1 and 2.
               Instead, we keep the "multiply" idea and place a valid
               extra mark for the current player on a random EMPTY
               square. If the board is full, the event does nothing. */
            if(count_marks(mat) < 9){
                do{
                    r = my_rand() % 3;
                    c = my_rand() % 3;
                }while(mat[r][c] != 0);

                mat[r][c] = player;
                printf("A new mark for Player %d appeared at row %d, column %d!\n",
                       player, r + 1, c + 1);
            }
            else{
                printf("The board is full - the mark fizzled out.\n");
            }
            break;

        case 2:
            printf("\n*** EVENT 2: SWAP ***\n");
            /* Flip every occupied square, so Player 1 and Player 2
               effectively trade all of their marks. */
            for(r = 0; r < 3; r++){
                for(c = 0; c < 3; c++){
                    flip(&mat[r][c]);
                }
            }
            printf("Every mark on the board changed owner!\n");
            break;

        case 3:
            printf("\n*** EVENT 3: VANISH & NEW ***\n");
            /* Pick a random occupied square and give it to the
               current player. This keeps the number of marks the
               same, so the game can still be played to a draw. */
            if(count_marks(mat) > 0){
                do{
                    r = my_rand() % 3;
                    c = my_rand() % 3;
                }while(mat[r][c] == 0);

                mat[r][c] = player;
                printf("Player %d took over row %d, column %d!\n",
                       player, r + 1, c + 1);
            }
            else{
                printf("The board is empty - nothing to change.\n");
            }
            break;

        default:
            printf("\n*** EVENT 4: CALM ***\n");
            printf("Nothing happens this time...\n");
            break;
    }
}

/* ============================================================
   ORIGINAL MAIN.C GAME LOOP
   Additions are marked with "ADDED".
   ============================================================ */
int main(){
    int mat[3][3] = {0};
    int turn=1;
    int moves = 0; 

    while(1)
    {
        int choice;

        printf("Player %d's turn: ", turn);
        if(scanf("%d", &choice) != 1)
        {
            printf("Invalid entry\n\n");

            while(getchar() != '\n');
            continue;
        }

        // Placeholder: enter 00 to stop the game
        if(choice==0)
        {
            break;
        }
        if(choice/10-1 > 2 || choice/10-1<0 || choice%10-1>2 || choice%10-1<0)
        {
            printf("Invalid entry\n\n");
        }
        else if(mat[choice/10-1][choice%10-1]!=0)
        {
            printf("Space already occupied\n\n");
        }
        else
        {
            mat[choice/10-1][choice%10-1] = turn;
            moves++;

            /* ADDED: CHAOS TRIGGER
               After every legal move, roll 0-3 random events.
               my_rand() % 4 is used exactly like the ChatGPT file,
               so a turn can pass peacefully or change the whole
               board before it is displayed. */
            {
                int i;
                int events = my_rand() % 4;

                for(i = 0; i < events; i++){
                    random_event(mat, turn);
                }
            }

            display(mat);
 
            int winner = checkWin(mat);
            if(winner)
            {
                printf("Player %d wins!\n", winner);
                break;
            }
            if(moves == 9)
            {
                printf("It's a draw!\n");
                break;
            }

            /* ADDED: FULL-BOARD DRAW CHECK
               MULTIPLY events can add extra marks, so the board can
               become full before `moves` reaches 9. Without this
               check the game would get stuck asking for moves that
               can never be played. */
            if(count_marks(mat) == 9)
            {
                printf("It's a draw! (the board is full)\n");
                break;
            }
 
            turn = (turn == 2) ? 1 : 2;
        }
    }

    return 0;
}
