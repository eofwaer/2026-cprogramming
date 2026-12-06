
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "bingo.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main(void)
{
    int again;

    // Windows 콘솔 한글 인코딩 설정
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    // 난수 생성 초기화
    srand((unsigned int)time(NULL));

    do
    {
        printf("\n========================================\n");
        printf("          숫자 빙고 게임 v2.0\n");
        printf("========================================\n");
        printf("사용자 vs 컴퓨터\n");
        printf("1~50 중 25개의 숫자로 빙고판을 구성합니다.\n");
        printf("먼저 5줄을 완성하면 승리합니다.\n");
        printf("P: 사용자 선택 / C: 컴퓨터 선택\n");
        printf("P와 C 모두 빙고 판정에 포함됩니다.\n");

        // 게임 실행
        playGame();

        // 재시작 여부 확인
        printf("\n다시 시작하시겠습니까?\n");
        printf("1. 재시작\n");
        printf("0. 종료\n");

        again = readNumber(0, 1);

    } while (again == 1);

    printf("\n게임을 종료합니다.\n");

    return 0;
}
