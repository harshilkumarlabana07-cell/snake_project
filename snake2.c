#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_W 20
#define GRID_H 20
#define MAX_CELLS (GRID_W * GRID_H)

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point snake[MAX_CELLS];
    int length;
    int dx;
    int dy;
    Point food;
    int score;
    int is_game_over;
} Game;

void spawn_food(Game *g) {
    int on_snake = 1;
    while (on_snake) {
        g->food.x = rand() % GRID_W;
        g->food.y = rand() % GRID_H;
        on_snake = 0;
        for (int i = 0; i < g->length; i++) {
            if (g->snake[i].x == g->food.x && g->snake[i].y == g->food.y) {
                on_snake = 1;
                break;
            }
        }
    }
}

void init_game(Game *g) {
    g->length = 3;
    g->snake[0] = (Point){10, 10};
    g->snake[1] = (Point){9, 10};
    g->snake[2] = (Point){8, 10};
    g->dx = 1;
    g->dy = 0;
    g->score = 0;
    g->is_game_over = 0;
    spawn_food(g);
}

int change_direction(Game *g, int ndx, int ndy) {
    // 180-degree reverse move block
    if (g->dx + ndx == 0 && g->dy + ndy == 0) {
        return 0;
    }
    g->dx = ndx;
    g->dy = ndy;
    return 1;
}

void step_game(Game *g) {
    if (g->is_game_over) return;

    Point next_head = {g->snake[0].x + g->dx, g->snake[0].y + g->dy};

    // Wall collision
    if (next_head.x < 0 || next_head.x >= GRID_W ||
        next_head.y < 0 || next_head.y >= GRID_H) {
        g->is_game_over = 1;
        return;
    }

    // Self collision
    for (int i = 0; i < g->length; i++) {
        if (g->snake[i].x == next_head.x && g->snake[i].y == next_head.y) {
            g->is_game_over = 1;
            return;
        }
    }

    // Body shift
    for (int i = g->length; i > 0; i--) {
        g->snake[i] = g->snake[i - 1];
    }
    g->snake[0] = next_head;

    // Food check
    if (next_head.x == g->food.x && next_head.y == g->food.y) {
        if (g->length < MAX_CELLS) {
            g->length++;
        }
        g->score += 10;
        spawn_food(g);
    }
}

int main(void) {
    srand((unsigned int)time(NULL));
    Game game;
    init_game(&game);

    printf("C Snake logic initialized! Grid: %dx%d, Initial length: %d\n",
           GRID_W, GRID_H, game.length);

    // Quick sample simulation steps
    for (int i = 0; i < 4; i++) {
        step_game(&game);
        printf("Step %d -> Head: (%d, %d), Score: %d, GameOver: %d\n",
               i + 1, game.snake[0].x, game.snake[0].y, game.score, game.is_game_over);
    }

    return 0;
}