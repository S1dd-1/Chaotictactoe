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

//? Main Function program to run the game

int main(){
    int mat[3][3] = {0};
    int turn=1;


    while(1){
        int choice;

        printf("Player %d's turn: ", turn);
        if(scanf("%d", &choice) != 1){
            printf("Invalid entry\n\n");

            while(getchar() != '\n');
            continue;
        }

        // Placeholder: enter 00 to stop the game
        if(choice==0){
            break;
        }
        if(choice/10-1 > 2 || choice/10-1<0 || choice%10-1>2 || choice%10-1<0){
            printf("Invalid entry\n\n");
        }
        else if(mat[choice/10-1][choice%10-1]!=0){
            printf("Space already occupied\n\n");
        }
        else{
            mat[choice/10-1][choice%10-1] = turn;
            turn = (turn == 2) ? 1 : 2;
            display(mat);
        }
    }

    return 0;
}
