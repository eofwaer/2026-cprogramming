
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "bingo.h"

// 한 줄 입력받기
static void readLine(char input[], int size)
{
    while (1)
    {
        if (fgets(input, size, stdin) == NULL)
            exit(0);

        if (strchr(input, '\n') != NULL || feof(stdin))
            return;

        // 너무 긴 입력은 남은 내용을 제거
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        printf("입력이 너무 깁니다. 다시 입력하세요.\n");
        printf(">> ");
    }
}

// 입력한 문자열을 정수로 변환하고 검사
static int parseNumbers(char input[], int numbers[],
                        int count, int min, int max)
{
    char *p = input;
    char *end;

    for (int i = 0; i < count; i++)
    {
        while (isspace((unsigned char)*p))
            p++;

        long value = strtol(p, &end, 10);

        if (p == end || value < min || value > max)
            return 0;

        // 숫자 사이에 공백이 있는지 확인
        if (*end != '\0' && !isspace((unsigned char)*end))
            return 0;

        numbers[i] = (int)value;
        p = end;
    }

    // 필요한 숫자보다 많이 입력했는지 검사
    while (isspace((unsigned char)*p))
        p++;

    return *p == '\0';
}

// 정수 한 개 입력
int readNumber(int min, int max)
{
    char input[256];
    int number;

    while (1)
    {
        printf(">> ");
        readLine(input, sizeof(input));

        if (parseNumbers(input, &number, 1, min, max))
            return number;

        printf("%d~%d 사이의 정수를 입력하세요.\n",
               min, max);
    }
}

// 사용자 빙고판 직접 작성
void initializePlayerBoard(int board[BOARD_SIZE][BOARD_SIZE])
{
    int used[MAX_NUMBER + 1] = {0};
    int numbers[BOARD_SIZE];
    char input[256];

    printf("\n========== 빙고판 작성 ==========\n");
    printf("1~50 사이의 숫자 25개를 입력하세요.\n");
    printf("한 줄에 숫자 5개씩 입력합니다.\n");
    printf("중복된 숫자는 사용할 수 없습니다.\n");
    printf("예시: 3 12 25 36 49\n\n");

    for (int i = 0; i < BOARD_SIZE; i++)
    {
        while (1)
        {
            int valid = 1;

            printf("%d번째 줄 입력: ", i + 1);

            readLine(input, sizeof(input));

            // 숫자 개수 및 범위 검사
            if (!parseNumbers(input, numbers, BOARD_SIZE,
                              1, MAX_NUMBER))
            {
                printf("1~50 사이의 정수 5개를 입력하세요.\n");
                continue;
            }

            // 이전에 입력한 숫자와 중복 검사
            for (int j = 0; j < BOARD_SIZE; j++)
            {
                if (used[numbers[j]])
                    valid = 0;

                // 현재 줄 내부의 중복 검사
                for (int k = 0; k < j; k++)
                {
                    if (numbers[j] == numbers[k])
                        valid = 0;
                }
            }

            if (!valid)
            {
                printf("중복된 숫자가 있습니다. 다시 입력하세요.\n");
                continue;
            }

            // 유효한 숫자를 빙고판에 저장
            for (int j = 0; j < BOARD_SIZE; j++)
            {
                board[i][j] = numbers[j];
                used[numbers[j]] = 1;
            }

            break;
        }
    }

    printf("\n사용자 빙고판 작성 완료!\n");
}

// 컴퓨터 빙고판 무작위 생성
void initializeComputerBoard(int board[BOARD_SIZE][BOARD_SIZE])
{
    int numbers[MAX_NUMBER];

    // 1~50 숫자 준비
    for (int i = 0; i < MAX_NUMBER; i++)
        numbers[i] = i + 1;

    // Fisher-Yates 방식으로 숫자 섞기
    for (int i = MAX_NUMBER - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // 섞은 숫자 중 25개를 빙고판에 배치
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            board[i][j] = numbers[i * BOARD_SIZE + j];
        }
    }

    printf("컴퓨터 빙고판 생성 완료!\n");
}

// 빙고판 출력
void printBoard(int board[BOARD_SIZE][BOARD_SIZE], int selected[])
{
    printf("+-----+-----+-----+-----+-----+\n");

    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            int number = board[i][j];

            // 사용자가 선택한 숫자
            if (selected[number] == PLAYER_MARK)
                printf("| P%02d ", number);

            // 컴퓨터가 선택한 숫자
            else if (selected[number] == COMPUTER_MARK)
                printf("| C%02d ", number);

            // 아직 선택하지 않은 숫자
            else
                printf("|  %02d ", number);
        }

        printf("|\n");
        printf("+-----+-----+-----+-----+-----+\n");
    }
}

// 빙고 줄 개수 계산
int countBingo(int board[BOARD_SIZE][BOARD_SIZE],
               int selected[], int show)
{
    int count = 0;

    if (show)
        printf("완성된 줄:");

    // 가로 및 세로 검사
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        int row = 1;
        int col = 1;

        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (selected[board[i][j]] == 0)
                row = 0;

            if (selected[board[j][i]] == 0)
                col = 0;
        }

        if (row)
        {
            count++;

            if (show)
                printf(" [가로 %d]", i + 1);
        }

        if (col)
        {
            count++;

            if (show)
                printf(" [세로 %d]", i + 1);
        }
    }

    // 대각선 검사
    int diagonal1 = 1;
    int diagonal2 = 1;

    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (selected[board[i][i]] == 0)
            diagonal1 = 0;

        if (selected[board[i][BOARD_SIZE - 1 - i]] == 0)
            diagonal2 = 0;
    }

    if (diagonal1)
    {
        count++;

        if (show)
            printf(" [대각선 1]");
    }

    if (diagonal2)
    {
        count++;

        if (show)
            printf(" [대각선 2]");
    }

    if (show)
    {
        if (count == 0)
            printf(" 없음");

        printf("\n");
    }

    return count;
}

// 컴퓨터 숫자 선택
int selectComputerNumber(int board[BOARD_SIZE][BOARD_SIZE],
                         int selected[])
{
    int available[BOARD_SIZE * BOARD_SIZE];
    int count = 0;

    // 컴퓨터 빙고판에 남아 있는 숫자 확인
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            int number = board[i][j];

            if (selected[number] == 0)
                available[count++] = number;
        }
    }

    if (count == 0)
        return 0;

    // 남아 있는 숫자 중 무작위 선택
    return available[rand() % count];
}

// 지금까지 선택한 숫자 출력
void printSelectedNumbers(int selected[])
{
    int count = 0;

    printf("\n[선택된 숫자]\n");

    for (int i = 1; i <= MAX_NUMBER; i++)
    {
        if (selected[i] == PLAYER_MARK)
        {
            printf("P%02d ", i);
            count++;
        }
        else if (selected[i] == COMPUTER_MARK)
        {
            printf("C%02d ", i);
            count++;
        }

        if (selected[i] != 0 && count % 10 == 0)
            printf("\n");
    }

    if (count == 0)
        printf("없음\n");
    else if (count % 10 != 0)
        printf("\n");

    printf("선택된 숫자: %d / %d\n", count, MAX_NUMBER);
}

// 게임 전체 진행
void playGame(void)
{
    int player[BOARD_SIZE][BOARD_SIZE];
    int computer[BOARD_SIZE][BOARD_SIZE];

    // 0: 미선택, 1: 사용자, 2: 컴퓨터
    int selected[MAX_NUMBER + 1] = {0};

    int turn = 1;
    int number;
    int playerBingo;
    int computerBingo;

    // 사용자 및 컴퓨터 빙고판 생성
    initializePlayerBoard(player);
    initializeComputerBoard(computer);

    printf("\n게임을 시작합니다!\n");

    while (1)
    {
        printf("\n========== ROUND %02d ==========\n", turn);

        printf("\n[사용자 빙고판]\n");
        printBoard(player, selected);

        printf("사용자 빙고: %d / %d\n",
               countBingo(player, selected, 0),
               WIN_LINES);

        countBingo(player, selected, 1);

        printf("컴퓨터 빙고: %d / %d\n",
               countBingo(computer, selected, 0),
               WIN_LINES);

        // 지금까지 선택된 숫자 표시
        printSelectedNumbers(selected);

        // 홀수 턴: 사용자
        if (turn % 2 == 1)
        {
            printf("\n[사용자 차례]\n");
            printf("숫자를 선택하세요 (1~50).\n");

            while (1)
            {
                number = readNumber(1, MAX_NUMBER);

                if (selected[number] == 0)
                    break;

                printf("이미 선택된 숫자입니다.\n");
            }

            selected[number] = PLAYER_MARK;

            printf("사용자의 선택: %d\n", number);
        }

        // 짝수 턴: 컴퓨터
        else
        {
            printf("\n[컴퓨터 차례]\n");

            number = selectComputerNumber(computer, selected);

            if (number == 0)
            {
                printf("선택할 숫자가 없습니다.\n");
                break;
            }

            selected[number] = COMPUTER_MARK;

            printf("컴퓨터의 선택: %d\n", number);
        }

        // 양쪽 빙고판의 완성 줄 개수 계산
        playerBingo = countBingo(player, selected, 0);

        computerBingo = countBingo(computer, selected, 0);

        // 승패 판정
        if (playerBingo >= WIN_LINES ||
            computerBingo >= WIN_LINES)
        {
            printf("\n========== 게임 결과 ==========\n");

            printf("\n[사용자 빙고판]\n");
            printBoard(player, selected);
            countBingo(player, selected, 1);

            printf("\n[컴퓨터 빙고판]\n");
            printBoard(computer, selected);
            countBingo(computer, selected, 1);

            printf("\n사용자: %d줄\n", playerBingo);
            printf("컴퓨터: %d줄\n", computerBingo);
            printf("총 진행 턴: %d\n", turn);

            // 무승부
            if (playerBingo >= WIN_LINES &&
                computerBingo >= WIN_LINES)
            {
                printf("\n무승부입니다!\n");
            }

            // 사용자 승리
            else if (playerBingo >= WIN_LINES)
            {
                printf("\n사용자가 승리했습니다!\n");
            }

            // 컴퓨터 승리
            else
            {
                printf("\n컴퓨터가 승리했습니다!\n");
            }

            break;
        }

        turn++;
    }
}
