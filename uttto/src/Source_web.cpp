// Browser entry point for RayEngine V1.
// The native Windows executable uses a blocking loop. WebAssembly must return
// control to the browser between frames, so the same frame body is scheduled
// through emscripten_set_main_loop_arg().
#include <SDL.h>
#include <stdio.h>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "Game.h"
#include "Config.h"
#include "Maps.h"
#include "Slice.h"
#include "SDL_ttf.h"
#include "SDL_mixer.h"
#include "Chunk.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

using namespace std;

static void reportBrowser(const string& message) {
#ifdef __EMSCRIPTEN__
    EM_ASM({
        if (typeof window !== 'undefined' && window.__utttoDebugLog) {
            window.__utttoDebugLog('cpp', UTF8ToString($0));
        }
    }, message.c_str());
#else
    printf("[cpp] %s\n", message.c_str());
#endif
}

struct BrowserRuntime {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* screenLayerTexture = nullptr;
    SDL_Texture* UITexture = nullptr;
    SDL_Texture* debugTextTexture = nullptr;
    SDL_Texture* healthTexture = nullptr;
    SDL_Texture* moveTextTexture = nullptr;
    SDL_Texture* energyTexture = nullptr;

    SDL_Surface* debugTextSurface = nullptr;
    SDL_Surface* healthSurface = nullptr;
    SDL_Surface* moveTextSurface = nullptr;
    SDL_Surface* energySurface = nullptr;
    TTF_Font* debugFont = nullptr;

    Game* game = nullptr;
    vector<bool> inputVec = vector<bool>(23, false);
    bool fullscreen = false;
    bool running = true;

    string debugString = "debugString";
    string moveString = "moveString";
    string healthString = "healthString";
    string energyString = "energyString";

    SDL_Rect debugRect = {0, 0, (int)(WINDOWWIDTH / 1.25), WINDOWHEIGHT / 16};
    SDL_Rect healthRect = {WINDOWWIDTH / 2 - WINDOWWIDTH / 6 / 2,
                           WINDOWHEIGHT / 16, WINDOWWIDTH / 6, WINDOWHEIGHT / 18};
    SDL_Rect energyRect = {WINDOWWIDTH / 2 - WINDOWWIDTH / 6 / 2,
                           WINDOWHEIGHT / 16 + WINDOWHEIGHT / 18,
                           WINDOWWIDTH / 6, WINDOWHEIGHT / 18};
    SDL_Rect moveRect = {16, WINDOWHEIGHT - 64, 256, 64};

    int frameTime = 1;
    int totalFPS = 0;
    int averageFPS = 0;
};

static void destroyText(BrowserRuntime& runtime, SDL_Surface*& surface,
                        SDL_Texture*& texture) {
    if (surface) SDL_FreeSurface(surface);
    if (texture) SDL_DestroyTexture(texture);
    surface = nullptr;
    texture = nullptr;
}

static void refreshTextTextures(BrowserRuntime& runtime) {
    destroyText(runtime, runtime.debugTextSurface, runtime.debugTextTexture);
    destroyText(runtime, runtime.healthSurface, runtime.healthTexture);
    destroyText(runtime, runtime.moveTextSurface, runtime.moveTextTexture);
    destroyText(runtime, runtime.energySurface, runtime.energyTexture);

    SDL_Color debugColor = {255, 255, 255, 255};
    if (runtime.frameTime > 0 && 1000 / runtime.frameTime < fps) {
        debugColor = {255, 0, 0, 255};
    } else if (runtime.frameTime > 0 && 1000 / runtime.frameTime > 60) {
        debugColor = {0, 255, 0, 255};
    }

    runtime.debugTextSurface = TTF_RenderText_Solid(
        runtime.debugFont, runtime.debugString.c_str(), debugColor);
    runtime.healthSurface = TTF_RenderText_Solid(
        runtime.debugFont, runtime.healthString.c_str(), {255, 255, 255, 255});
    runtime.moveTextSurface = TTF_RenderText_Solid(
        runtime.debugFont, runtime.moveString.c_str(), {255, 255, 255, 255});
    runtime.energySurface = TTF_RenderText_Solid(
        runtime.debugFont, runtime.energyString.c_str(), {255, 255, 255, 255});

    runtime.debugTextTexture = SDL_CreateTextureFromSurface(
        runtime.renderer, runtime.debugTextSurface);
    runtime.healthTexture = SDL_CreateTextureFromSurface(
        runtime.renderer, runtime.healthSurface);
    runtime.moveTextTexture = SDL_CreateTextureFromSurface(
        runtime.renderer, runtime.moveTextSurface);
    runtime.energyTexture = SDL_CreateTextureFromSurface(
        runtime.renderer, runtime.energySurface);
}

static void renderFrame(void* userdata) {
    auto& runtime = *static_cast<BrowserRuntime*>(userdata);
    if (!runtime.running) {
#ifdef __EMSCRIPTEN__
        emscripten_cancel_main_loop();
#endif
        return;
    }

    const int startTicks = SDL_GetTicks();
    SDL_SetRenderTarget(runtime.renderer, runtime.screenLayerTexture);
    SDL_SetRenderDrawColor(runtime.renderer, 0, 255, 0, 255);
    SDL_RenderClear(runtime.renderer);

    SDL_Event event;
    while (SDL_PollEvent(&event) > 0) {
        if (getEvents(event, &runtime.inputVec, runtime.window,
                      runtime.fullscreen, runtime.game) == 1) {
            runtime.running = false;
        }
    }
    if (!runtime.running) return;

    Game& game = *runtime.game;
    const bool traceFirstFrame = (game.frame == 0);
    auto traceStage = [&](const char* stage) {
#ifdef __EMSCRIPTEN__
        if (traceFirstFrame) {
            reportBrowser(string("Frame 1: ") + stage);
        }
#else
        (void)stage;
#endif
    };

    traceStage("before simulation");
    game.collisions.clear();
    game.getCollisions();
    game.applyEntityVelocity();
    game.manageChunks();
    game.updateEffects();
    game.updateWalls();
    game.updateEntities();
    game.frame++;
    traceStage("after simulation");

    traceStage("before background");
    game.drawBackground(runtime.renderer);
    traceStage("after background");
    traceStage("before walls");
    game.drawWalls(runtime.renderer);
    traceStage("after walls");

    traceStage("before entities");
    for (size_t i = 0; i < game.loadedChunks.size(); i++) {
        for (size_t j = 0; j < game.loadedChunks[i].size(); j++) {
            game.drawEntities(runtime.renderer, game.loadedChunks[i][j]);
        }
    }
    traceStage("after entities");

    traceStage("before slices");
    for (size_t i = 0; i < game.sliceBuffer.size(); i++) {
        game.sortSlices(static_cast<int>(i));
        for (Slice* slice : game.sliceBuffer[i]) {
            if (slice->srcSurface != nullptr) {
                game.drawSliceOnPixels(slice);
            }
            delete slice;
        }
        game.sliceBuffer[i].clear();
    }
    traceStage("after slices");

    traceStage("before ceiling");
    game.drawCeiling(runtime.renderer);
    traceStage("after ceiling");
    traceStage("before floor");
    game.drawFloor(runtime.renderer);
    traceStage("after floor");
    SDL_UpdateTexture(runtime.screenLayerTexture, nullptr, game.pixels.data(),
                      SCREENWIDTH * sizeof(Uint32));
    traceStage("after screen texture update");
    game.drawDamageText(runtime.renderer, runtime.screenLayerTexture);
    std::fill(game.pixels.begin(), game.pixels.end(), 0);

    SDL_SetRenderTarget(runtime.renderer, nullptr);
    SDL_RenderCopy(runtime.renderer, game.backgroundLayerTexture, nullptr, nullptr);
    SDL_RenderCopy(runtime.renderer, runtime.screenLayerTexture, nullptr, nullptr);
    SDL_RenderCopy(runtime.renderer, runtime.UITexture, nullptr, nullptr);
    SDL_RenderCopy(runtime.renderer, runtime.debugTextTexture, nullptr, &runtime.debugRect);
    SDL_RenderCopy(runtime.renderer, runtime.healthTexture, nullptr, &runtime.healthRect);
    SDL_RenderCopy(runtime.renderer, runtime.energyTexture, nullptr, &runtime.energyRect);
    SDL_RenderCopy(runtime.renderer, runtime.moveTextTexture, nullptr, &runtime.moveRect);
    SDL_RenderPresent(runtime.renderer);
    traceStage("after present");

    runtime.frameTime = SDL_GetTicks() - startTicks;
#ifndef __EMSCRIPTEN__
    if (runtime.frameTime < minFrameTime) {
        SDL_Delay(minFrameTime - runtime.frameTime);
    }
#endif
    if (runtime.frameTime < 1) runtime.frameTime = 1;

    runtime.totalFPS += 1000 / runtime.frameTime;
    runtime.averageFPS = runtime.totalFPS / max(1, game.frame);
    if (game.frame % 128 == 0) {
        runtime.totalFPS = 0;
        game.frame /= 16;
    }

    runtime.debugString = "X: " + to_string((int)game.player->x) +
        " | Y: " + to_string((int)game.player->y) +
        " | A: " + to_string((int)(game.player->angle * (180 / M_PI))) +
        " |FPS~: " + to_string(runtime.averageFPS);
    runtime.healthString = "HP: " + to_string((int)game.player->health);
    runtime.energyString = "EN: " + to_string((int)game.player->energy);
    runtime.moveString = game.player->moves[game.player->moveIndex]->name;
#ifdef __EMSCRIPTEN__
    // HUD text does not need to be rebuilt on every animation frame. Doing
    // so repeatedly destroys and recreates SDL textures in the browser.
    if (game.frame == 1 || game.frame % 8 == 0) {
        if (game.frame == 1) reportBrowser("Frame 1: before HUD refresh");
        refreshTextTextures(runtime);
        if (game.frame == 1) reportBrowser("Frame 1: after HUD refresh");
    }
    if (game.frame == 1) {
        reportBrowser("First C++ render frame completed.");
    }
    if (game.frame == 1 || game.frame % 16 == 0) {
        EM_ASM({
            if (typeof window !== 'undefined' && window.__utttoDebugFrame) {
                window.__utttoDebugFrame($0);
            }
        }, game.frame);
    }
#else
    refreshTextTextures(runtime);
#endif
}

int main() {
    BrowserRuntime runtime;
    reportBrowser("C++ main entered.");
    cout << info << endl;

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        reportBrowser(string("SDL_Init failed: ") + SDL_GetError());
        return 1;
    }
    reportBrowser("SDL initialized.");
    if (TTF_Init() != 0) {
        reportBrowser(string("TTF_Init failed: ") + TTF_GetError());
        return 1;
    }
    reportBrowser("SDL_ttf initialized.");

    runtime.window = SDL_CreateWindow(
        "RayEngine V1 [Have a great day!]", SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED, WINDOWWIDTH, WINDOWHEIGHT,
        SDL_WINDOW_SHOWN | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!runtime.window) {
        reportBrowser(string("SDL_CreateWindow failed: ") + SDL_GetError());
        return 1;
    }
    reportBrowser("SDL window created.");

    runtime.renderer = SDL_CreateRenderer(
        runtime.window, -1, SDL_RENDERER_ACCELERATED);
    if (!runtime.renderer) {
        reportBrowser(string("Accelerated SDL renderer unavailable: ") + SDL_GetError());
        SDL_ClearError();
        runtime.renderer = SDL_CreateRenderer(
            runtime.window, -1, SDL_RENDERER_SOFTWARE);
    }
    if (!runtime.renderer) {
        reportBrowser(string("Software SDL renderer unavailable: ") + SDL_GetError());
        SDL_ClearError();
        runtime.renderer = SDL_CreateRenderer(runtime.window, -1, 0);
    }
    if (!runtime.renderer) {
        reportBrowser(string("SDL_CreateRenderer failed: ") + SDL_GetError());
        return 1;
    }
    reportBrowser("SDL renderer created.");

    runtime.screenLayerTexture = SDL_CreateTexture(
        runtime.renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
        SCREENWIDTH, SCREENHEIGHT);
    if (!runtime.screenLayerTexture) {
        reportBrowser(string("SDL_CreateTexture failed: ") + SDL_GetError());
        return 1;
    }
    reportBrowser("Screen texture created.");

    if (Mix_OpenAudio(22050, MIX_DEFAULT_FORMAT, 2, 4096) != 0) {
        reportBrowser(string("Mix_OpenAudio failed: ") + Mix_GetError());
        return 1;
    }
    reportBrowser("SDL_mixer initialized.");
    Mix_AllocateChannels(1024);

    SDL_SetRenderDrawBlendMode(runtime.renderer, SDL_BLENDMODE_BLEND);
    SDL_SetTextureBlendMode(runtime.screenLayerTexture, SDL_BLENDMODE_BLEND);
    SDL_ShowCursor(SDL_DISABLE);

    runtime.debugFont = TTF_OpenFont("assets/fonts/PIXEARG_.TTF", 64);
    if (!runtime.debugFont) {
        reportBrowser(string("TTF_OpenFont failed: ") + TTF_GetError());
        return 1;
    }
    reportBrowser("Debug font loaded.");

    reportBrowser("Constructing Game.");
    runtime.game = new Game(runtime.renderer);
    reportBrowser("Game object constructed.");
    runtime.game->initializeGame("overworldMap", runtime.renderer, runtime.window);
    reportBrowser("Game map initialization returned.");
    if (SDL_GetError()[0] != '\0') {
        reportBrowser(string("SDL reported an asset/runtime warning: ") + SDL_GetError());
    }
    runtime.game->inputs = &runtime.inputVec;
    runtime.UITexture = SDL_CreateTextureFromSurface(
        runtime.renderer, runtime.game->UISurface);
    if (!runtime.UITexture) {
        reportBrowser(string("UI texture creation failed: ") + SDL_GetError());
    } else {
        reportBrowser("UI texture created.");
    }
    refreshTextTextures(runtime);
    reportBrowser("HUD textures created.");

#ifdef __EMSCRIPTEN__
    // 0 uses requestAnimationFrame. It avoids a busy-wait and lets the browser
    // render at its native refresh rate while keeping the 216x216 raycast cheap.
    reportBrowser("Entering browser render loop.");
    emscripten_set_main_loop_arg(renderFrame, &runtime, 0, 1);
#else
    while (runtime.running) renderFrame(&runtime);
#endif
    return 0;
}
