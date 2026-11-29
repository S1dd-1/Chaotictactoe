#include<stdio.h>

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
 
            turn = (turn == 2) ? 1 : 2;
        }
    }

    return 0;
}
