#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 5

void init_board(int board[SIZE][SIZE]){
    int used[25]={0};
    int i,j;
    int num;
    for(i=0;i<SIZE;i++){
        for(j=0;j<SIZE;j++){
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
    for(i=0;i<SIZE;i++){
        for(j=0;j<SIZE;j++){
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
    for(i=0;i<SIZE;i++){
        for(j=0;j<SIZE;j++){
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

int count_bingo(int board[SIZE][SIZE]){
    int i,j;
    int count = 0;
    int line;

    for(i=0;i<SIZE;i++){
        line = 0;
        for(j=0;j<SIZE;j++){
            if(board[i][j]==0)
                line++;
        }
        if(line==SIZE)
            count++;
    }
    for(j=0;j<SIZE;j++){
        line = 0;
        for(i=0;i<SIZE;i++){
            if(board[i][j]==0)
                line++;
        }
        if(line==SIZE)
            count++;
    }

    line = 0;
    for(i=0;i<SIZE;i++){
        if(board[i][i]==0)
            line++;
    }
    if(line==SIZE)
        count++;
    
    line = 0;
    for(i=0;i<SIZE;i++){
        if(board[i][SIZE-1-i]==0)
            line++;
    }
    if(line==SIZE)
        count++;

    return count;
}
int computer_pick(int called[]){
    int num;
    num = rand() % 25 + 1;
    while(called[num-1]==1){
        num = rand() % 25 + 1;
    }
    called[num-1] = 1;
    return num;
}
int check_result(int user[SIZE][SIZE], int computer[SIZE][SIZE]){
    int user_bingo = count_bingo(user);
    int com_bingo = count_bingo(computer);

    if(user_bingo>=5 && com_bingo>=5)
        return 3;
    else if(user_bingo>=5)
        return 1;
    else if(com_bingo>=5)
        return 2;
    else
        return 0;
}

int play_game(void){
    int user[SIZE][SIZE];
    int computer[SIZE][SIZE];
    int called[25] = {0};
    int num,result = 0;

    
    init_board(user);
    init_board(computer);

    while(result==0){
        printf("\n[내 빙고판]\n");
        print_board(user);
        printf("내 빙고 수: %d\n", count_bingo(user));

        num = input_number(called);
        mark_number(user, num);
        mark_number(computer, num);

        result = check_result(user, computer);
        if(result!=0)
            break;

        num = computer_pick(called);
        mark_number(user, num);
        mark_number(computer, num);
        printf("컴퓨터가 부른 숫자: %d\n", num);
        
        result = check_result(user, computer);
    }
    printf("\n========== 게임 종료 ==========\n");
    printf("\n[내 빙고판] 빙고 %d줄\n", count_bingo(user));
    print_board(user);
    printf("\n[컴퓨터 빙고판] 빙고 %d줄\n", count_bingo(computer));
    print_board(computer);

    if(result==1)
        printf("\n축하합니다! 당신이 이겼어요!\n");
    else if(result==2)
        printf("\n아쉽네요. 컴퓨터가 이겼어요!\n");
    else
        printf("\n무승부예요!\n");

    return result;
}

int main(void){
    int menu;
    int result;
    int win = 0, lose = 0, draw = 0;

    srand(time(NULL));

    while(1){
        printf("\n===== 빙고 게임 =====\n");
        printf("1. 게임 시작\n");
        printf("2. 종료\n");
        printf("선택 > ");
        scanf("%d", &menu);

        if(menu==1){
            result = play_game();
            if(result==1)
                win++;
            else if(result==2)
                lose++;
            else
                draw++;
            printf("\n현재 전적: %d승 %d패 %d무\n", win, lose, draw);
        }
        else if(menu==2){
            printf("\n게임을 종료합니다. 최종 전적: %d승 %d패 %d무\n", win, lose, draw);
            break;
        }
        else{
            printf("1 또는 2를 입력하세요.\n");
        }
    }
    return 0;
}