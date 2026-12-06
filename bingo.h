
#ifndef BINGO_H
#define BINGO_H

// 게임 기본 설정
#define BOARD_SIZE 5
#define MAX_NUMBER 50
#define WIN_LINES 5

// 숫자 선택 상태
#define PLAYER_MARK 1
#define COMPUTER_MARK 2

// 함수 선언
void initializePlayerBoard(int board[BOARD_SIZE][BOARD_SIZE]);
void initializeComputerBoard(int board[BOARD_SIZE][BOARD_SIZE]);

void printBoard(int board[BOARD_SIZE][BOARD_SIZE], int selected[]);

int countBingo(int board[BOARD_SIZE][BOARD_SIZE], int selected[], int show);

int selectComputerNumber(int board[BOARD_SIZE][BOARD_SIZE], int selected[]);

void printSelectedNumbers(int selected[]);

int readNumber(int min, int max);

void playGame(void);

#endif
