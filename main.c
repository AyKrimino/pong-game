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
#include <SDL3_ttf/SDL_ttf.h>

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

typedef struct Player {
    SDL_FRect padel;
    uint8_t score;
} player_t;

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
        player_t *player1,
        player_t *player2
        ) {
    if (ball->ball_owner != NONE) {
        return;
    }

    float next_x = ball->ball.x + ball->direction.x;
    float next_y = ball->ball.y + ball->direction.y;

    if (
            next_x < player1->padel.x + player1->padel.w &&
            next_y + ball->ball.h >= player1->padel.y &&
            next_y <= player1->padel.y + player1->padel.h
       ) {
        ball->direction.x = 10;
    }

    if (
            next_x > player2->padel.x && 
            next_y + ball->ball.h >= player2->padel.y &&
            next_y <= player2->padel.y + player2->padel.h
       ) {
        ball->direction.x = -10;
    }

    ball->ball.x += ball->direction.x;
    ball->ball.y += ball->direction.y;

    if (ball->ball.x > WINDOW_WIDTH) {
        player1->score++;
        ball->direction.x = -10;
        printf("player1 %d - %d player2\n", player1->score, player2->score);
        init_ball_for_padel2(ball, &player2->padel);
        return;
    } else if (ball->ball.x < 0) {
        player2->score++;
        ball->direction.x = 10;
        printf("player1 %d - %d player2\n", player1->score, player2->score);
        init_ball_for_padel1(ball, &player1->padel);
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

    player_t player1 = (player_t) {
        .padel = (SDL_FRect) {
            .x = 40,
            .y = (float)WINDOW_HEIGHT - 1.5 * (float)PADEL_HEIGHT,
            .w = PADEL_WIDTH,
            .h = PADEL_HEIGHT
        },
        .score = 0
    };

    player_t player2 = (player_t) {
        .padel = (SDL_FRect) {
            .x = WINDOW_WIDTH - PADEL_WIDTH * 2, 
            .y = 0.5 * (float)PADEL_HEIGHT,
            .w = PADEL_WIDTH,
            .h = PADEL_HEIGHT
        },
        .score = 0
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

    init_ball_for_padel1(&ball, &player1.padel);

   SDL_Color font_color = {
       .r = 255,
       .g = 255,
       .b = 255,
   };

   if (!TTF_Init()) {
        fprintf(stderr, "TTF_Init failed: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
   }

   TTF_Font *font = TTF_OpenFont("/usr/share/fonts/noto/NotoSans-Regular.ttf", 64.0f);
   if (font == NULL) {
        fprintf(stderr, "TTF_OpenFont failed: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return EXIT_FAILURE;
   }

   SDL_Surface *score_surface = TTF_RenderText_Blended(
           font,
           "0",
           0,
           font_color
           );
   if (score_surface == NULL) {
        fprintf(stderr, "TTF_RenderText_Blended failed: %s\n", SDL_GetError());
        TTF_CloseFont(font);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return EXIT_FAILURE;
   }

   SDL_Texture *score_texture = SDL_CreateTextureFromSurface(
           renderer,
           score_surface
           );

   SDL_FRect player1_score_rect = {
        .x = centered_border.x - score_surface->w - 20,
        .y = 10.0f,
        .w = (float)score_surface->w,
        .h = (float)score_surface->h
    };
   SDL_FRect player2_score_rect = {
        .x = centered_border.x + 20,
        .y = 10.0f,
        .w = (float)score_surface->w,
        .h = (float)score_surface->h
    };
    SDL_DestroySurface(score_surface);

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
                            &player1.padel,
                            PLAYER_UP,
                            &ball
                            );
                }
                if (event.key.scancode == SDL_SCANCODE_DOWN) {
                    move_padel1(
                            &player1.padel,
                            PLAYER_DOWN,
                            &ball
                            );
                }
                if (event.key.scancode == SDL_SCANCODE_K) {
                    move_padel2(
                            &player2.padel,
                            PLAYER_UP,
                            &ball
                            );
                }
                if (event.key.scancode == SDL_SCANCODE_J) {
                    move_padel2(
                            &player2.padel,
                            PLAYER_DOWN,
                            &ball
                            );
                }
            }
        }

        control_ball(
                &ball,
                &player1,
                &player2
                );

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        SDL_RenderTexture(
                renderer,
                score_texture,
                NULL,
                &player1_score_rect
                );
        SDL_RenderTexture(
                renderer,
                score_texture,
                NULL,
                &player2_score_rect
                );
        SDL_RenderFillRect(renderer, &player1.padel);
        SDL_RenderFillRect(renderer, &player2.padel);
        SDL_RenderFillRect(renderer, &centered_border);
        SDL_RenderFillRect(renderer, &ball.ball);

        SDL_RenderPresent(renderer);

        frame_time = SDL_GetTicks() - frame_start;
        if (frame_time < DELAY_TIME) {
            SDL_Delay(DELAY_TIME - frame_time);
        }
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_CloseFont(font);
    TTF_Quit();
    SDL_Quit();

    return EXIT_SUCCESS;
}
