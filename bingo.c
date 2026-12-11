/*
 * 2026학년도 2학기 C프로그래밍 기말 프로젝트
 * 주제: 숫자 빙고 게임
 * 작성자: 박가은 (컴퓨터소프트웨어학부, 26121582)
 *
 * 컴파일: gcc bingo.c -o bingo -fexec-charset=CP949
 * 실행:   .\bingo
 */
#include <stdio.h>
#include <stdlib.h> // rand, srand
#include <time.h> // time
#define SIZE 5 // 빙고판 크기

// 빙고판을 1~25로 중복 없이 랜덤하게 채우기
void init_board(int board[SIZE][SIZE]){
    int used[25]={0}; // used[숫자-1]이 1이면 이미 넣은 숫자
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

// 빙고판 출력 (지워진 칸(0)은 X로 표시)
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

// 빙고판에서 num을 찾아 0으로 바꾸기 (숫자 지우기)
void mark_number(int board[][SIZE], int num){
    int i,j;
    for(i=0;i<SIZE;i++){
        for(j=0;j<SIZE;j++){
            if(board[i][j] == num)
                board[i][j] = 0;
        }
    }
}

// 사용자에게 숫자 입력받기 (범위 밖이거나 이미 부른 숫자면 다시 입력)
int input_number(int called[]){
    int num;
    while(1){
        printf("1~25 중 숫자 선택 > ");
        if(scanf("%d", &num)!= 1){
            while(getchar() != '\n');
            printf("숫자만 입력하세요.\n");
            continue;
        }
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

// 완성된 빙고 줄 개수 세기 (가로 5 + 세로 5 + 대각선 2 = 최대 12줄)
int count_bingo(int board[SIZE][SIZE]){
    int i,j;
    int count = 0;
    int line;

    // 가로줄 검사
    for(i=0;i<SIZE;i++){
        line = 0;
        for(j=0;j<SIZE;j++){
            if(board[i][j]==0)
                line++;
        }
        if(line==SIZE)
            count++;
    }
    // 세로줄 검사
    for(j=0;j<SIZE;j++){
        line = 0;
        for(i=0;i<SIZE;i++){
            if(board[i][j]==0)
                line++;
        }
        if(line==SIZE)
            count++;
    }

    // 대각선 ( \ 방향): 행과 열 번호가 같음
    line = 0;
    for(i=0;i<SIZE;i++){
        if(board[i][i]==0)
            line++;
    }
    if(line==SIZE)
        count++;
    // 대각선 ( / 방향): 행 + 열 = SIZE-1
    line = 0;
    for(i=0;i<SIZE;i++){
        if(board[i][SIZE-1-i]==0)
            line++;
    }
    if(line==SIZE)
        count++;

    return count;
}

// 컴퓨터가 숫자 고르기 (아직 안 부른 숫자 중에서 랜덤)
int computer_pick(int called[]){
    int num;
    num = rand() % 25 + 1;
    while(called[num-1]==1){
        num = rand() % 25 + 1;
    }
    called[num-1] = 1;
    return num;
}

// 승패 확인 (0: 계속, 1: 사용자 승리, 2: 컴퓨터 승리, 3: 무승부)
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

// 게임 한 판 진행, 결과(1 승리 / 2 패배 / 3 무승부)를 돌려줌
int play_game(void){
    int user[SIZE][SIZE];
    int computer[SIZE][SIZE];
    int called[25] = {0}; // 부른 숫자 기록 (사용자, 컴퓨터 공용)
    int num,result = 0;

    // 함수가 불릴 때마다 판과 called가 새로 만들어지므로 새 게임마다 자동 초기화됨
    init_board(user);
    init_board(computer);

    while(result==0){
        printf("\n[내 빙고판]\n");
        print_board(user);
        printf("내 빙고 수: %d\n", count_bingo(user));

        // 사용자 차례: 부른 숫자는 양쪽 판에서 지움
        num = input_number(called); 
        mark_number(user, num);
        mark_number(computer, num);

        result = check_result(user, computer);
        if(result!=0)
            break;
        // 컴퓨터 차례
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

    srand(time(NULL)); // 실행할 때마다 다른 난수가 나오도록 한 번만 설정

    while(1){
        printf("\n========== 빙고 게임 ==========\n");
        printf("1. 게임 시작\n");
        printf("2. 종료\n");
        printf("선택 > ");
        if(scanf("%d", &menu) != 1){
            while(getchar() != '\n');
            printf("1 또는 2를 입력하세요.\n");
            continue;
        }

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