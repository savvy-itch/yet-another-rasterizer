/*
This rasterizer is loosely based on the one described by Gabriel Gambetta in "Computer Graphics from Scratch": 
https://gabrielgambetta.com/computer-graphics-from-scratch/
*/

#define SDL_MAIN_USE_CALLBACKS 1 /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_render.h>
#include <stdbool.h>

#include "models.h"
#include "render.h"
#include "utils.h"

#define APP_TITLE "Yet Another Rasterizer"

/* use renderer to draw into this window every frame. */
static SDL_Window *win = NULL;
static SDL_Renderer *renderer = NULL;
static SDL_Texture *texture = NULL;

bool is_rendered = false;
uint8_t buf[WIN_HEIGHT * 2 * WIN_WIDTH * 2];

/* Runs once at startup.
If this returns SDL_APP_CONTINUE, the app runs. If it returns SDL_APP_FAILURE, the app calls SDL_AppQuit and terminates.
*/
SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv)
{
  SDL_SetAppMetadata(APP_TITLE, "0.1", "com.yar.rasterizer");

  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  
  if (!SDL_CreateWindowAndRenderer(APP_TITLE, WIN_WIDTH, WIN_HEIGHT, SDL_WINDOW_RESIZABLE, &win, &renderer)) {
    SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  SDL_SetRenderLogicalPresentation(renderer, WIN_WIDTH, WIN_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

  Model cube = create_model((Vec3) {-1.5, 0, 7}, vertices, VERTICES_AMOUNT, triangles, TRIANGLES_AMOUNT);

  render_instance(cube, buf);

  // SDL_PIXELFORMAT_RGBA32 alias handles both little-endian and big-endian CPUs
  texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, WIN_WIDTH, WIN_HEIGHT);
  if (!texture) {
    SDL_Log("Couldn't create texture: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  return SDL_APP_CONTINUE;
}

/* Runs once per frame; the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
  uint64_t start = SDL_GetPerformanceCounter();
  // don't update static images
  if (!is_rendered) {
    SDL_UpdateTexture(texture, NULL, buf, WIN_WIDTH * 4); // 1px = 4 bytes
    is_rendered = true;
  }
  SDL_RenderTexture(renderer, texture, NULL, NULL);
  SDL_RenderPresent(renderer);
  uint64_t end = SDL_GetPerformanceCounter();
  float elapsed_ms = (end - start) / (float) SDL_GetPerformanceFrequency() * 1000.0f;
  SDL_Delay(16.666f - elapsed_ms); // cap tp 60 FPS
  return SDL_APP_CONTINUE;
}

/* Runs when a new event (mouse input, keypresses, etc.) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
  if (event->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }
  return SDL_APP_CONTINUE;
}

/* Runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
  // cleans up the window automatically
}
