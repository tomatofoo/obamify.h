#include "SDL3/SDL.h"

#define OBAMIFY_H_IMPLEMENTATION
#include "obamify.h"
#undef OBAMIFY_H_IMPLEMENTATION


#define APPNAME "obamify.h demo"
#define WIDTH 640
#define HEIGHT 640
#define FLAGS 0

#define W 256
#define H 256
#define N 1e2

static SDL_Window *window;
static SDL_Surface *surface;
static bool running;


int main(int argc, char **argv) {
    /* init */
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_LogError(
            SDL_LOG_CATEGORY_ERROR,
            "Failed to initialize SDL: %s",
            SDL_GetError()
        );
        return 1;
    }
    window = SDL_CreateWindow(APPNAME, WIDTH, HEIGHT, FLAGS);
    if (window == NULL) {
        SDL_LogError(
            SDL_LOG_CATEGORY_VIDEO,
            "Failed to create window: %s",
            SDL_GetError()
        );
        return 1;
    }
    surface = SDL_GetWindowSurface(window);
    if (surface == NULL) {
        SDL_LogError(
            SDL_LOG_CATEGORY_VIDEO,
            "Failed to get window surface: %s",
            SDL_GetError()
        );
        return 1;
    }

    SDL_Surface *surf;
    surf = SDL_LoadPNG("images/source.png");
    SDL_Surface *src = SDL_ConvertSurface(surf, SDL_PIXELFORMAT_ARGB8888);
    if (src == NULL) {
        SDL_LogError(
            SDL_LOG_CATEGORY_VIDEO,
            "Failed to convert surface: %s",
            SDL_GetError()
        );
        return 1;
    }
    SDL_DestroySurface(surf);
    surf = SDL_LoadPNG("images/obama.png");
    SDL_Surface *tgt = SDL_ConvertSurface(surf, SDL_PIXELFORMAT_ARGB8888);
    if (tgt == NULL) {
        SDL_LogError(
            SDL_LOG_CATEGORY_VIDEO,
            "Failed to convert surface: %s",
            SDL_GetError()
        );
        return 1;
    }
    SDL_DestroySurface(surf);
    
    /* pixel access */
    uint32_t *tgtbuf = tgt->pixels;
    uint32_t *srcbuf = src->pixels;
    if (srcbuf == NULL || tgtbuf == NULL) {
        SDL_LogError(
            SDL_LOG_CATEGORY_VIDEO,
            "Failed to access surface"
        );
        return 1;
    }
    
    /* obamify init */
    obm_config config = {
        .c = 1,
        .d = 1,
        .maxdist = 20,
    };
    obm_data *data = obm_new(srcbuf, srcbuf, W, H);
    
    /* mainloop */
    running = 1;
    SDL_Event event;
    while (running) {
        /* event loop */
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    running = 0;
                    break;
                default:
                    break;
            }
        }
    
        for (size_t i = 0; i < 1e2; i++) {
            obm_next(config, data, tgtbuf, N, NULL);
        }
        SDL_BlitSurfaceScaled(src, NULL, surface, NULL, SDL_SCALEMODE_NEAREST);
        SDL_UpdateWindowSurface(window);
    }
    
    obm_destroy(data);
    SDL_DestroySurface(src);
    SDL_DestroySurface(tgt);
    SDL_DestroyWindow(window);
}

