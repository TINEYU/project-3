#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int level;
    int score;
    int timeLeft;
    int moleIntervalMs;
    int bombCount;
    int targetScore;
} GameState;

void setupLevel(GameState *g) {
    g->score = 0;
    g->timeLeft = 30;

    switch (g->level) {
        case 1:
            g->moleIntervalMs = 1000;
            g->bombCount = 0;
            g->targetScore = 25;
            break;
        case 2:
            g->moleIntervalMs = 700;
            g->bombCount = 1;
            g->targetScore = 35;
            break;
        case 3:
            g->moleIntervalMs = 700;
            g->bombCount = 2;
            g->targetScore = 0;
            break;
    }
}

void printRule(GameState g) {
    printf("\n=== 第 %d 關（限時 %d 秒）===\n", g.level, g.timeLeft);
    printf("地鼠出現間隔：%d ms\n", g.moleIntervalMs);
    printf("同時出現炸彈數：%d 顆\n", g.bombCount);
    if (g.level < 3) {
        printf("過關目標：分數 > %d\n", g.targetScore);
    } else {
        printf("最終挑戰：閃避雙炸彈並取得高分！\n");
    }
    printf("============================\n\n");
}

void playLevel(GameState *g) {
    int grid[9];
    int choice;
    int rounds = 10;

    printRule(*g);

    for (int r = 1; r <= rounds; r++) {
        for (int i = 0; i < 9; i++) {
            grid[i] = 0;
        }

        int molePos = rand() % 9;
        grid[molePos] = 1;

        for (int b = 0; b < g->bombCount; b++) {
            int bombPos;
            do {
                bombPos = rand() % 9;
            } while (grid[bombPos] != 0);
            grid[bombPos] = 2;
        }

        printf("[回合 %d/%d] 目前分數：%d\n", r, rounds, g->score);
        for (int i = 0; i < 9; i++) {
            if (grid[i] == 1) {
                printf(" [地鼠:%d] ", i + 1);
            } else if (grid[i] == 2) {
                printf(" [炸彈:%d] ", i + 1);
            } else {
                printf(" [  %d  ] ", i + 1);
            }
            if ((i + 1) % 3 == 0) {
                printf("\n");
            }
        }

        printf("請輸入要敲擊的洞口編號 (1-9)：");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 9) {
            if (grid[choice - 1] == 1) {
                g->score += 1;
                printf("打中地鼠！分數 +1\n\n");
            } else if (grid[choice - 1] == 2) {
                g->score = (g->score > 0) ? g->score - 1 : 0;
                printf("踩到炸彈！分數 -1\n\n");
            } else {
                printf("打空了！\n\n");
            }
        } else {
            printf("無效輸入，跳過本回合！\n\n");
        }
    }

    printf("第 %d 關結束！最終分數：%d\n", g->level, g->score);
}

int main() {
    srand(time(NULL));
    GameState game;
    char cmd;

    printf("=================================\n");
    printf("       打地鼠反應力測試 (C)\n");
    printf("=================================\n");
    printf("1. 第 1 關：30秒 / 1地鼠 / 0炸彈\n");
    printf("2. 第 2 關：30秒 / 1地鼠 / 1炸彈\n");
    printf("3. 第 3 關：30秒 / 1地鼠 / 2炸彈\n");
    printf("請輸入要開始的關卡 (1-3)：");
    scanf("%d", &game.level);

    if (game.level < 1 || game.level > 3) {
        game.level = 1;
    }

    while (1) {
        setupLevel(&game);
        playLevel(&game);

        if (game.level < 3) {
            printf("是否前往下一關？(y/n)：");
            scanf(" %c", &cmd);
            if (cmd == 'y' || cmd == 'Y') {
                game.level++;
            } else {
                break;
            }
        } else {
            printf("恭喜完成所有關卡挑戰！\n");
            break;
        }
    }

    return 0;
}