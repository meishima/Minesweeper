#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 960;

SDL_Window* window = NULL;
SDL_Surface* screenSurface = NULL;
SDL_Surface* EMPTYCELL = NULL;

bool init() {
    bool success = true;

    if(!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        success = false;
    }else {
        window = SDL_CreateWindow("Minesweeper", SCREEN_WIDTH, SCREEN_HEIGHT, 0);
        if(window == NULL) {
            SDL_Log("Window could not be created! SDL_Error %s\n", SDL_GetError());
            success = false;
        }else {
            screenSurface = SDL_GetWindowSurface(window);
        }
    }
    return success;
}

bool loadMedia() {
    bool success = true;
    EMPTYCELL = SDL_LoadBMP("textures/EMPTYCELL.bmp");
    if(EMPTYCELL == NULL) {
        SDL_Log("Unable to load image %s! SDL Error: %s\n", "textures/EMPTYCELL.bmp", SDL_GetError());
        success = false;
    }
    return success;
}

void close() {
    SDL_DestroySurface(EMPTYCELL);
    EMPTYCELL = NULL;

    SDL_DestroyWindow(window);
    window = NULL;

    SDL_Quit();
}

int main(int argc, char* args[]) {
    if(!init()) {
        SDL_Log("Failed to initialize\n");
    }else {
        if(!loadMedia()) {
            SDL_Log("Failed to load media!\n");
        }else {
            SDL_BlitSurface(EMPTYCELL, NULL, screenSurface, NULL);
            SDL_UpdateWindowSurface(window);

            // Shortcut to have window staying up
            SDL_Event e; bool quit = false; while(quit == false){while(SDL_PollEvent(&e)){if(e.type == SDL_EVENT_QUIT) quit = true;}}
        }
    }
    close();
    return 0;
}