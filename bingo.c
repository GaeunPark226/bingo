#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 5

void init_board(int board[SIZE][SIZE]){
    int used[25]={};
    int i,j;
    int num;
    for(i=0;i<5;i++){
        for(j=0;j<5;j++){
            num = rand() % 25 + 1;
            while(used[num-1]==1){
                num = rand() % 25 + 1;
            }
            board[i][j] = num;
            used[num -1] = 1;
        }
    }

}

void print_board(int board[SIZE][SIZE]){
    int i,j;
    for(i=0;i<5;i++){
        for(j=0;j<5;j++){
            if(board[i][j]==0)
                printf("  X ");
            else
                printf("%3d ", board[i][j]);
        }
        printf("\n");
    }
}

void mark_number(int board[][SIZE], int num){
    int i,j;
    for(i=0;i<5;i++){
        for(j=0;j<5;j++){
            if(board[i][j] == num)
                board[i][j] = 0;
        }
    }
}

int input_number(int called[]){
    int num;
    while(1){
        printf("1~25 중 숫자 선택 > ");
        scanf("%d", &num);
        if(num < 1 || num > 25)
            printf("1~25 사이로 입력하세요.\n");
        else if (called[num-1] == 1)
            printf("이미 부른 숫자예요.\n");
        else
            break;
    }

    called[num-1] = 1;
    return num;
}

int main(void){
    int user[SIZE][SIZE];
    int computer[SIZE][SIZE];
    int called[25] = {0};
    int num,turn;

    srand(time(NULL));
    
    init_board(user);
    init_board(computer);

    for(turn=1;turn<=5;turn++){
        printf("\n[내 빙고판]\n");
        print_board(user);

        num = input_number(called);
        mark_number(user, num);
        mark_number(computer, num);
    }
    printf("\n[내 빙고판]\n");
    print_board(user);
    printf("\n[컴퓨터 빙고판 -  테스트용]\n");
    print_board(computer);

    return 0;
}
