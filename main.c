#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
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

void move_padel(SDL_FRect *padel, float movement) {
    float next_y = padel->y + movement;
    if (next_y + PADEL_HEIGHT > WINDOW_HEIGHT || next_y < 0) 
        return;
    padel->y += movement;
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
        .y = (float)WINDOW_HEIGHT / 2 - (float)PADEL_HEIGHT / 2,
        .w = PADEL_WIDTH,
        .h = PADEL_HEIGHT
    };

    SDL_FRect padel2 = (SDL_FRect) {
        .x = WINDOW_WIDTH - PADEL_WIDTH * 2, 
        .y = (float)WINDOW_HEIGHT / 2 - (float)PADEL_HEIGHT / 2,
        .w = PADEL_WIDTH,
        .h = PADEL_HEIGHT
    };

    SDL_FRect centered_border = (SDL_FRect) {
        .x = (float)WINDOW_WIDTH / 2,
        .y = 0,
        .w = 1,
        .h = WINDOW_HEIGHT 
    };

    uint8_t running = 1;
    uint32_t frame_start;
    int frame_time;

    while (running) {
        frame_start = SDL_GetTicks();

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = 0;
            }
            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.scancode == SDL_SCANCODE_UP) {
                    move_padel(
                            &padel1,
                            -10
                            );
                }
                if (event.key.scancode == SDL_SCANCODE_DOWN) {
                    move_padel(
                            &padel1,
                            10
                            );
                }
                if (event.key.scancode == SDL_SCANCODE_K) {
                    move_padel(
                            &padel2,
                            -10
                            );
                }
                if (event.key.scancode == SDL_SCANCODE_J) {
                    move_padel(
                            &padel2,
                            10
                            );
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        SDL_RenderFillRect(renderer, &padel1);
        SDL_RenderFillRect(renderer, &padel2);
        SDL_RenderFillRect(renderer, &centered_border);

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
