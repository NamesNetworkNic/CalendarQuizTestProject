
#include <SDL3/SDL_keycode.h>
#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

const int textSize = 64;
static char typed[textSize] = "Hello World";

void Render_Text(Uint8 r, Uint8 g, Uint8 b)
{
    const int charsize = SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE;

    /* as you can see from this, rendering draws over whatever was drawn before it. */
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);  /* black, full alpha */
    SDL_RenderClear(renderer);  /* start with a blank canvas. */

    SDL_SetRenderDrawColor(renderer, r, g, b, SDL_ALPHA_OPAQUE);  /* white, full alpha */
    SDL_RenderDebugText(renderer, 272, 100, ("%s", typed));

    /* put the newly-cleared rendering on the screen. */
    SDL_RenderPresent(renderer);
}

void Activate_Input_Field()
{
    /* Set the text area and start text input */
    bool text_input_complete = false;
    bool highlight = true;
    SDL_Rect area = { 272, 50, 300, 100 };
    int cursor = 0;
    SDL_SetTextInputArea(window, &area, cursor);
    SDL_StartTextInput(window);
    Render_Text(0, 0, 255);

    while (!text_input_complete)
    {
        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            /* user has pressed a key? */
            if (e.type == SDL_EVENT_KEY_DOWN)
            {
                /* the pressed key was Escape or Return? */
                if (e.key.key == SDLK_ESCAPE || e.key.key == SDLK_RETURN)
                {
                    SDL_StopTextInput(window);
                    text_input_complete = true;
                }
                else if (e.key.key == SDLK_BACKSPACE) // Key not detected?
                {
                    if (highlight) // DUPLICATE
                    {
                        memset(typed, 0, sizeof typed);
                        highlight = false;
                        Render_Text(255, 255, 255);
                    }
                }
            }   /* Handle arrow keys, etc. */
            else if (e.type == SDL_EVENT_TEXT_INPUT)
            {
                if (highlight)
                {
                    memset(typed, 0, sizeof typed);
                    highlight = false;
                }
                
                SDL_strlcat(typed, e.text.text, sizeof(typed));
                Render_Text(255, 255, 255);
            }
        }

        SDL_SetTextInputArea(window, &area, cursor);
    }
}

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetAppMetadata("Example Renderer Clear", "1.0", "com.example.renderer-clear");

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("examples/renderer/clear", 640, 480, SDL_WINDOW_RESIZABLE, &window, &renderer))
    {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer, 640, 480, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }

    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN)
    {
        Activate_Input_Field();
    }

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    Render_Text(250, 200, 200);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    /* SDL will clean up the window/renderer for us. */
}

