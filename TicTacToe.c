
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define EMPTY ' '
#define HUMAN 'X'
#define COMPUTER 'O'

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[96m"
#define GREEN   "\033[92m"
#define RED     "\033[91m"
#define YELLOW  "\033[93m"
#define MAGENTA "\033[95m"
#define WHITE   "\033[97m"
#define DIM     "\033[90m"

typedef struct {
    int xWins;
    int oWins;
    int draws;
} Scoreboard;

char board[9];
Scoreboard scores = {0, 0, 0};

int mode = 1;
int difficulty = 3;
int moves = 0;

void enableColors(void) {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modeFlags = 0;

    if (GetConsoleMode(h, &modeFlags)) {
        SetConsoleMode(h, modeFlags | 0x0004);
    }
#endif
}

void clearScreen(void) {
    printf("\033[2J\033[H");
}

void pauseScreen(void) {
    printf("\n" DIM "Press ENTER to continue..." RESET);
    while (getchar() != '\n');
}

void initializeBoard(void) {
    for (int i = 0; i < 9; i++) {
        board[i] = EMPTY;
    }
    moves = 0;
}

void printHeader(void) {
    printf(CYAN BOLD);
    printf("================================================\n");
    printf("              T I C - T A C - T O E             \n");
    printf("================================================\n");
    printf(RESET);
    printf(DIM "              THE CLASSIC GAME                  \n\n" RESET);
}

void printScoreboard(void) {
    printf(BOLD " SCOREBOARD\n" RESET);
    printf("  " GREEN "X Wins: %-4d" RESET, scores.xWins);
    printf("  " RED "O Wins: %-4d" RESET, scores.oWins);
    printf("  " YELLOW "Draws: %-4d\n\n" RESET, scores.draws);
}

void printBoard(void) {
    printf("\n");

    for (int row = 0; row < 3; row++) {
        printf("             ");

        for (int col = 0; col < 3; col++) {
            int i = row * 3 + col;

            if (board[i] == 'X')
                printf(GREEN BOLD " X " RESET);
            else if (board[i] == 'O')
                printf(RED BOLD " O " RESET);
            else
                printf(DIM " %d " RESET, i + 1);

            if (col < 2)
                printf(CYAN "|" RESET);
        }

        printf("\n");

        if (row < 2)
            printf("             ---+---+---\n");
    }

    printf("\n");
}

char checkWinner(void) {
    const int lines[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };

    for (int i = 0; i < 8; i++) {
        int a = lines[i][0];
        int b = lines[i][1];
        int c = lines[i][2];

        if (board[a] != EMPTY &&
            board[a] == board[b] &&
            board[b] == board[c]) {
            return board[a];
        }
    }

    return EMPTY;
}

int isDraw(void) {
    return moves == 9 && checkWinner() == EMPTY;
}

int isValidMove(int position) {
    return position >= 0 &&
           position < 9 &&
           board[position] == EMPTY;
}

int getMove(char player) {
    int position;

    while (1) {
        printf(BOLD "%c's turn. Enter position (1-9): " RESET,
               player);

        if (scanf("%d", &position) != 1) {
            printf(RED "Invalid input. Enter a number.\n" RESET);

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        while (getchar() != '\n');

        position--;

        if (isValidMove(position))
            return position;

        printf(RED "Invalid position. Try again.\n" RESET);
    }
}

void makeMove(int position, char player) {
    board[position] = player;
    moves++;
}

int findWinningMove(char player) {
    for (int i = 0; i < 9; i++) {
        if (board[i] == EMPTY) {
            board[i] = player;

            if (checkWinner() == player) {
                board[i] = EMPTY;
                return i;
            }

            board[i] = EMPTY;
        }
    }

    return -1;
}

int minimax(int depth, int maximizing) {
    char winner = checkWinner();

    if (winner == COMPUTER)
        return 10 - depth;

    if (winner == HUMAN)
        return depth - 10;

    if (moves == 9)
        return 0;

    if (maximizing) {
        int best = -1000;

        for (int i = 0; i < 9; i++) {
            if (board[i] == EMPTY) {
                board[i] = COMPUTER;
                moves++;

                int score = minimax(depth + 1, 0);

                board[i] = EMPTY;
                moves--;

                if (score > best)
                    best = score;
            }
        }

        return best;
    }

    int best = 1000;

    for (int i = 0; i < 9; i++) {
        if (board[i] == EMPTY) {
            board[i] = HUMAN;
            moves++;

            int score = minimax(depth + 1, 1);

            board[i] = EMPTY;
            moves--;

            if (score < best)
                best = score;
        }
    }

    return best;
}

int findBestMove(void) {
    int bestScore = -1000;
    int bestMove = -1;

    for (int i = 0; i < 9; i++) {
        if (board[i] == EMPTY) {
            board[i] = COMPUTER;
            moves++;

            int score = minimax(0, 0);

            board[i] = EMPTY;
            moves--;

            if (score > bestScore) {
                bestScore = score;
                bestMove = i;
            }
        }
    }

    return bestMove;
}

int randomMove(void) {
    int available[9];
    int count = 0;

    for (int i = 0; i < 9; i++) {
        if (board[i] == EMPTY)
            available[count++] = i;
    }

    if (count == 0)
        return -1;

    return available[rand() % count];
}

int computerMove(void) {
    int position;

    if (difficulty == 1)
        return randomMove();

    position = findWinningMove(COMPUTER);

    if (position != -1)
        return position;

    if (difficulty == 2) {
        position = findWinningMove(HUMAN);

        if (position != -1)
            return position;

        return randomMove();
    }

    return findBestMove();
}

void announceResult(char winner) {
    if (winner == 'X') {
        printf(GREEN BOLD "\n  X WINS! Congratulations!\n" RESET);
        scores.xWins++;
    } else if (winner == 'O') {
        printf(RED BOLD "\n  O WINS! Congratulations!\n" RESET);
        scores.oWins++;
    } else {
        printf(YELLOW BOLD "\n  IT'S A DRAW!\n" RESET);
        scores.draws++;
    }
}

int askReplay(void) {
    char answer;

    printf("\n" BOLD "Play another round? (Y/N): " RESET);

    while (scanf(" %c", &answer) != 1) {
        printf("Enter Y or N: ");
    }

    while (getchar() != '\n');

    return answer == 'Y' || answer == 'y';
}

void playGame(void) {
    initializeBoard();

    char currentPlayer = HUMAN;
    char winner = EMPTY;

    while (winner == EMPTY && moves < 9) {
        clearScreen();
        printHeader();
        printScoreboard();

        printf(BOLD " MODE: %s\n" RESET,
               mode == 1 ? "PLAYER VS COMPUTER" : "TWO PLAYERS");

        if (mode == 1) {
            printf(DIM "  You are X | Computer is O\n" RESET);

            if (difficulty == 1)
                printf(DIM "  Difficulty: Easy\n" RESET);
            else if (difficulty == 2)
                printf(DIM "  Difficulty: Medium\n" RESET);
            else
                printf(DIM "  Difficulty: Impossible\n" RESET);
        }

        printBoard();

        int position;

        if (mode == 1 && currentPlayer == COMPUTER) {
            printf(MAGENTA "Computer is thinking...\n" RESET);
            position = computerMove();
        } else {
            position = getMove(currentPlayer);
        }

        makeMove(position, currentPlayer);

        winner = checkWinner();

        if (winner != EMPTY || moves == 9)
            break;

        currentPlayer = currentPlayer == 'X' ? 'O' : 'X';
    }

    clearScreen();
    printHeader();
    printScoreboard();
    printBoard();

    announceResult(winner);
    pauseScreen();
}

int selectDifficulty(void) {
    int choice;

    while (1) {
        clearScreen();
        printHeader();

        printf(BOLD " SELECT DIFFICULTY\n\n" RESET);
        printf("  1. Easy       - Random moves\n");
        printf("  2. Medium     - Wins and blocks\n");
        printf("  3. Impossible - Minimax AI\n\n");
        printf("  Select (1-3): ");

        if (scanf("%d", &choice) == 1 &&
            choice >= 1 && choice <= 3) {
            while (getchar() != '\n');
            return choice;
        }

        printf(RED "\nInvalid choice.\n" RESET);

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
}

int main(void) {
    enableColors();
    srand((unsigned int)time(NULL));

    while (1) {
        clearScreen();
        printHeader();

        printScoreboard();

        printf(BOLD " MAIN MENU\n\n" RESET);
        printf("  1. Play against Computer\n");
        printf("  2. Two Player Mode\n");
        printf("  3. Reset Scoreboard\n");
        printf("  4. Exit Game\n\n");

        printf("  Select an option: ");

        int choice;

        if (scanf("%d", &choice) != 1) {
            printf(RED "Invalid input.\n" RESET);

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            pauseScreen();
            continue;
        }

        while (getchar() != '\n');

        switch (choice) {
            case 1:
                mode = 1;
                difficulty = selectDifficulty();

                do {
                    playGame();
                } while (askReplay());

                break;

            case 2:
                mode = 2;

                do {
                    playGame();
                } while (askReplay());

                break;

            case 3:
                scores.xWins = 0;
                scores.oWins = 0;
                scores.draws = 0;

                printf(GREEN "\nScoreboard reset successfully.\n" RESET);
                pauseScreen();
                break;

            case 4:
                clearScreen();

                printf(CYAN BOLD);
                printf("\n  Thanks for playing!\n");
                printf("  See you next time.\n\n");
                printf(RESET);

                return 0;

            default:
                printf(RED "\nInvalid option. Choose 1-4.\n" RESET);
                pauseScreen();
        }
    }

    return 0;
}
