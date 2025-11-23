
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define ROWS 15
#define LANES 3

int carLane = 2;
int carRow  = ROWS - 1;

int obsLane[3];
int obsRow[3];

int coinLane = -1;
int coinRow  = -1;

int lives = 3;   // ★ DEFAULT LIVES = 3 ★
int score = 0;
int coins = 0;

// random lane 1–3
int randomLane() {
    return (rand() % 3) + 1;
}

// spawn obstacle
void spawnObstacle(int i) {
    obsLane[i] = randomLane();
    obsRow[i]  = 0;
}

// spawn coin randomly
void spawnCoin() {
    if (coinLane == -1 && rand() % 12 == 0) {
        coinLane = randomLane();
        coinRow  = 0;
    }
}

// draw game
void draw() {
    system("clear");

    printf("Lives: %d   Score: %d   Coins: %d\n", lives, score, coins);
    printf("----------------------\n");

    for (int r = 0; r < ROWS; r++) {
        printf("| ");

        for (int lane = 1; lane <= LANES; lane++) {
            char ch = ' ';

            // car
            if (r == carRow && lane == carLane)
                ch = 'A';

            // obstacle
            for (int i = 0; i < 3; i++) {
                if (obsRow[i] == r && obsLane[i] == lane)
                    ch = '#';
            }

            // coin
            if (coinLane == lane && coinRow == r)
                ch = 'O';

            printf("%c ", ch);
        }

        printf("|\n");
    }

    printf("----------------------\n");
}

int main() {
    srand(time(NULL));

    // initialize obstacles
    for (int i = 0; i < 3; i++) {
        obsLane[i] = randomLane();
        obsRow[i]  = -(i * 5);
    }

    while (1) {
        draw();

        printf("Move (a=left, d=right, s=stay): ");
        char move;
        scanf(" %c", &move);

        // move car
        if (move == 'a' && carLane > 1)
            carLane--;
        else if (move == 'd' && carLane < 3)
            carLane++;

        // move obstacles
        for (int i = 0; i < 3; i++) {
            obsRow[i]++;

            if (obsRow[i] >= ROWS) {
                spawnObstacle(i);
                score += 5;
            }

            // crash detection
            if (obsRow[i] == carRow && obsLane[i] == carLane) {
                lives--;
                printf("\n🔥 CRASH! Lost 1 life! Remaining Lives: %d\n", lives);
                sleep(1);

                spawnObstacle(i);

                // GAME OVER WHEN LIVES = 0
                if (lives <= 0) {
                    system("clear");
                    printf("\n====== GAME OVER ======\n");
                    printf("Score: %d\n", score);
                    printf("Coins: %d\n", coins);
                    printf("Final Score: %d\n", score + coins * 10);
                    return 0;
                }
            }
        }

        // move coin
        if (coinLane != -1) {
            coinRow++;

            if (coinRow >= ROWS)
                coinLane = -1;

            // collect coin
            if (coinRow == carRow && coinLane == carLane) {
                coins++;
                coinLane = -1;
            }
        } else {
            spawnCoin();
        }

        usleep(100000);
    }

    return 0;
}
