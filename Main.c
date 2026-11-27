
#include<stdio.h>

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
            else if(i==4||i==9||i==14){
                printf("--------");
            }

            if(j<2){
                if(i==4||i==9||i==14)
                    printf("+");
                else
                    printf("|");
            }
        }
        printf("\n");
    }
}

int main(){
    int mat[3][3]={2,1,0,
                   1,2,0,
                   0,2,1};

    display(mat);
    return 0;
}
