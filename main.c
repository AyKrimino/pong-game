#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>

#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720
#define PADEL_HEIGHT 200
#define PADEL_WIDTH 30
#define BALL_WIDTH 20
#define BALL_HEIGHT (BALL_WIDTH)

const int FPS = 60;
const int DELAY_TIME = 1000 / FPS;

const float SPEED = 10.0;


typedef enum PadelDirection {
    PLAYER_UP,
    PLAYER_DOWN,
} padel_direction_t;

typedef struct BallDirection {
    float x;
    float y;
} ball_direction_t;

typedef enum BallOwner {
    PLAYER1,
    PLAYER2,
    NONE,
} ball_owner_t;

typedef struct Ball {
    SDL_FRect ball;
    ball_owner_t ball_owner;
    ball_direction_t direction;
} ball_t;

void init_ball_for_padel1(
        ball_t *ball,
        SDL_FRect *padel
        ){
    ball->ball_owner = PLAYER1;
    ball->ball.y = padel->y + padel->h / 2 - ball->ball.h / 2;
    ball->ball.x = padel->x + padel->w + 1;
}

void init_ball_for_padel2(
        ball_t *ball,
        SDL_FRect *padel
        ){
    ball->ball_owner = PLAYER2;
    ball->ball.y = padel->y + padel->h / 2 - ball->ball.h / 2;
    ball->ball.x = padel->x - 1 - ball->ball.w;
}

void move_padel1(
        SDL_FRect *padel,
        padel_direction_t direction,
        ball_t *ball
        ) {
    float dir;
    switch (direction) {
        case PLAYER_UP:
            dir = -SPEED;
            break;
        case PLAYER_DOWN:
            dir = SPEED;
            break;
    }
    float next_y = padel->y + dir;
    if (next_y + padel->h > WINDOW_HEIGHT || next_y < 0) 
        return;
    padel->y += dir;
    if (ball->ball_owner == PLAYER1) {
        init_ball_for_padel1(ball, padel);
    }
}

void move_padel2(
        SDL_FRect *padel,
        padel_direction_t direction,
        ball_t *ball
        ) {
    float dir;
    switch (direction) {
        case PLAYER_UP:
            dir = -SPEED;
            break;
        case PLAYER_DOWN:
            dir = SPEED;
            break;
    }
    float next_y = padel->y + dir;
    if (next_y + padel->h > WINDOW_HEIGHT || next_y < 0) 
        return;
    padel->y += dir;
    if (ball->ball_owner == PLAYER2) {
        init_ball_for_padel2(ball, padel);
    }
}

void control_ball(
        ball_t *ball,
        SDL_FRect *padel1,
        SDL_FRect *padel2,
        uint8_t *player1_score,
        uint8_t *player2_score
        ) {
    if (ball->ball_owner != NONE) {
        return;
    }

    float next_x = ball->ball.x + ball->direction.x;
    float next_y = ball->ball.y + ball->direction.y;

    if (
            next_x < padel1->x + padel1->w &&
            next_y + ball->ball.h >= padel1->y &&
            next_y <= padel1->y + padel1->h
       ) {
        ball->direction.x = 10;
    }

    if (
            next_x > padel2->x && 
            next_y + ball->ball.h >= padel2->y &&
            next_y <= padel2->y + padel2->h
       ) {
        ball->direction.x = -10;
    }

    ball->ball.x += ball->direction.x;
    ball->ball.y += ball->direction.y;

    if (ball->ball.x > WINDOW_WIDTH) {
        (*player1_score)++;
        ball->direction.x = -10;
        printf("player1 %d - %d player2\n", *player1_score, *player2_score);
        init_ball_for_padel2(ball, padel2);
        return;
    } else if (ball->ball.x < 0) {
        (*player2_score)++;
        ball->direction.x = 10;
        printf("player1 %d - %d player2\n", *player1_score, *player2_score);
        init_ball_for_padel1(ball, padel1);
        return;
    }
}

int main(void) {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL Init failed: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    window = SDL_CreateWindow(
            "KRIMINO's Pong",
            WINDOW_WIDTH,
            WINDOW_HEIGHT,
            0
            );

    if (window == NULL) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    renderer = SDL_CreateRenderer(
            window,
            NULL
            );

    if (renderer == NULL) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Texture *texture = SDL_CreateTexture(
            renderer,
            SDL_PIXELFORMAT_XRGB8888,
            SDL_TEXTUREACCESS_STREAMING,
            WINDOW_WIDTH,
            WINDOW_HEIGHT
            );

    if (texture == NULL) {
        fprintf(stderr, "SDL_CreateTexture failed: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_SetTextureScaleMode(
            texture,
            SDL_SCALEMODE_NEAREST
            );

    SDL_FRect padel1 = (SDL_FRect) {
        .x = 40,
        .y = (float)WINDOW_HEIGHT - 1.5 * (float)PADEL_HEIGHT,
        .w = PADEL_WIDTH,
        .h = PADEL_HEIGHT
    };

    SDL_FRect padel2 = (SDL_FRect) {
        .x = WINDOW_WIDTH - PADEL_WIDTH * 2, 
        .y = 0.5 * (float)PADEL_HEIGHT,
        .w = PADEL_WIDTH,
        .h = PADEL_HEIGHT
    };

    SDL_FRect centered_border = (SDL_FRect) {
        .x = (float)WINDOW_WIDTH / 2,
        .y = 0,
        .w = 1,
        .h = WINDOW_HEIGHT 
    };

    ball_t ball = (ball_t) {
        .ball = (SDL_FRect) {
            .w = 20,
            .h = 20
        },
        .ball_owner = PLAYER1,
        .direction = {
            .x = 10,
            .y = 0
        }
    };

    init_ball_for_padel1(&ball, &padel1);

    uint8_t player1_score = 0;
    uint8_t player2_score = 0;

    uint8_t running = 1;
    uint32_t frame_start;
    int frame_time;

    while (running) {
        frame_start = SDL_GetTicks();

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = 0;
            }
            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                if (event.button.button == SDL_BUTTON_LEFT) {
                    ball.ball_owner = NONE;
                }
            }
            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.scancode == SDL_SCANCODE_UP) {
                    move_padel1(
                            &padel1,
                            // -10,
                            PLAYER_UP,
                            &ball
                            );
                }
                if (event.key.scancode == SDL_SCANCODE_DOWN) {
                    move_padel1(
                            &padel1,
                            // 10,
                            PLAYER_DOWN,
                            &ball
                            );
                }
                if (event.key.scancode == SDL_SCANCODE_K) {
                    move_padel2(
                            &padel2,
                            // -10,
                            PLAYER_UP,
                            &ball
                            );
                }
                if (event.key.scancode == SDL_SCANCODE_J) {
                    move_padel2(
                            &padel2,
                            // 10,
                            PLAYER_DOWN,
                            &ball
                            );
                }
            }
        }

        control_ball(
                &ball,
                &padel1,
                &padel2,
                &player1_score,
                &player2_score
                );

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        SDL_RenderFillRect(renderer, &padel1);
        SDL_RenderFillRect(renderer, &padel2);
        SDL_RenderFillRect(renderer, &centered_border);
        SDL_RenderFillRect(renderer, &ball.ball);

        SDL_RenderPresent(renderer);

        frame_time = SDL_GetTicks() - frame_start;
        if (frame_time < DELAY_TIME) {
            SDL_Delay(DELAY_TIME - frame_time);
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}
