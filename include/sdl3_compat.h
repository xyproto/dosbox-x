#ifndef DOSBOX_SDL3_COMPAT_H
#define DOSBOX_SDL3_COMPAT_H

#include "SDL.h"

#if defined(C_SDL3)
#define SDL_DISABLE 0
#define SDL_ENABLE 1
#define SDL_QUERY -1
#define SDL_RELEASED 0
#define SDL_PRESSED 1
#define SDL_SWSURFACE 0
#define SDL_WINDOW_SHOWN 0
#define SDL_WINDOW_FULLSCREEN_DESKTOP SDL_WINDOW_FULLSCREEN
#define SDL_INIT_TIMER 0
#define SDL_INIT_NOPARACHUTE 0

typedef struct SDL_Keysym {
    SDL_Scancode scancode;
    SDL_Keycode sym;
    SDL_Keymod mod;
} SDL_Keysym;

static inline SDL_Keysym SDL_KEYSYM(const SDL_KeyboardEvent &key) {
    SDL_Keysym keysym = { key.scancode, key.key, key.mod };
    return keysym;
}

SDL_Window* GFX_GetSDLWindow(void);

static inline int SDL_SetRelativeMouseMode(bool enabled) {
    return SDL_SetWindowRelativeMouseMode(GFX_GetSDLWindow(), enabled) ? 0 : -1;
}

static inline SDL_Surface *SDL_CreateRGBSurface(Uint32 flags, int width, int height, int depth, Uint32 Rmask, Uint32 Gmask, Uint32 Bmask, Uint32 Amask) {
    (void)flags;
    SDL_Surface *surface = SDL_CreateSurface(width, height, SDL_GetPixelFormatForMasks(depth, Rmask, Gmask, Bmask, Amask));
    if (surface != NULL && SDL_ISPIXELFORMAT_INDEXED(surface->format)) SDL_CreateSurfacePalette(surface);
    return surface;
}

static inline SDL_Surface *SDL_CreateRGBSurfaceFrom(void *pixels, int width, int height, int depth, int pitch, Uint32 Rmask, Uint32 Gmask, Uint32 Bmask, Uint32 Amask) {
    return SDL_CreateSurfaceFrom(width, height, SDL_GetPixelFormatForMasks(depth, Rmask, Gmask, Bmask, Amask), pixels, pitch);
}

#undef SDL_BlitScaled
#define SDL_BlitScaled(src, srcrect, dst, dstrect) (SDL_BlitSurfaceScaled((src), (srcrect), (dst), (dstrect), SDL_SCALEMODE_NEAREST) ? 0 : -1)

static inline int SDL_NumJoysticks(void) {
    int count = 0;
    SDL_JoystickID *joysticks = SDL_GetJoysticks(&count);
    SDL_free(joysticks);
    return count;
}

static inline SDL_JoystickID SDL3_JoystickIDForIndex(int index) {
    int count = 0;
    SDL_JoystickID id = 0;
    SDL_JoystickID *joysticks = SDL_GetJoysticks(&count);
    if (joysticks != NULL && index >= 0 && index < count) id = joysticks[index];
    SDL_free(joysticks);
    return id;
}

static inline const char *SDL_JoystickNameForIndex(int index) {
    return SDL_GetJoystickNameForID(SDL3_JoystickIDForIndex(index));
}

#undef SDL_JoystickOpen
static inline SDL_Joystick *SDL_JoystickOpen(int index) {
    SDL_JoystickID id = SDL3_JoystickIDForIndex(index);
    return id ? SDL_OpenJoystick(id) : NULL;
}

static inline int SDL_JoystickEventState(int state) {
    if (state == SDL_ENABLE || state == SDL_DISABLE) SDL_SetJoystickEventsEnabled(state == SDL_ENABLE);
    return SDL_JoystickEventsEnabled() ? SDL_ENABLE : SDL_DISABLE;
}

#define SDL_FAILED(x) (!(x))
#define SDL_WHEEL_Y(e) ((e).wheel.integer_y)
#define SDL_BUTTON_EVENT_STATE(b) ((b).down ? SDL_PRESSED : SDL_RELEASED)
#define SDL_FINGER_ID(f) ((f).fingerID)
#define SDL_TOUCH_ID(f) ((f).touchID)
#define SDL_WINDOW_EVENT_ID(e) ((e).type)
#define SDL_IS_WINDOW_EVENT(e) ((e).type >= SDL_EVENT_WINDOW_FIRST && (e).type <= SDL_EVENT_WINDOW_LAST)
#define SDL_CASE_WINDOWEVENT \
    case SDL_EVENT_WINDOW_SHOWN: case SDL_EVENT_WINDOW_HIDDEN: case SDL_EVENT_WINDOW_EXPOSED: \
    case SDL_EVENT_WINDOW_MOVED: case SDL_EVENT_WINDOW_RESIZED: case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED: \
    case SDL_EVENT_WINDOW_METAL_VIEW_RESIZED: case SDL_EVENT_WINDOW_MINIMIZED: case SDL_EVENT_WINDOW_MAXIMIZED: \
    case SDL_EVENT_WINDOW_RESTORED: case SDL_EVENT_WINDOW_MOUSE_ENTER: case SDL_EVENT_WINDOW_MOUSE_LEAVE: \
    case SDL_EVENT_WINDOW_FOCUS_GAINED: case SDL_EVENT_WINDOW_FOCUS_LOST: case SDL_EVENT_WINDOW_CLOSE_REQUESTED: \
    case SDL_EVENT_WINDOW_HIT_TEST: case SDL_EVENT_WINDOW_ICCPROF_CHANGED: case SDL_EVENT_WINDOW_DISPLAY_CHANGED: \
    case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED: case SDL_EVENT_WINDOW_SAFE_AREA_CHANGED: case SDL_EVENT_WINDOW_OCCLUDED: \
    case SDL_EVENT_WINDOW_ENTER_FULLSCREEN: case SDL_EVENT_WINDOW_LEAVE_FULLSCREEN: case SDL_EVENT_WINDOW_DESTROYED: \
    case SDL_EVENT_WINDOW_HDR_STATE_CHANGED
#define SDL_SURFACE_FORMAT(s) SDL_GetPixelFormatDetails((s)->format)
#define SDL_SURFACE_BITSPERPIXEL(s) (SDL_GetPixelFormatDetails((s)->format)->bits_per_pixel)
#define SDL_SURFACE_BYTESPERPIXEL(s) (SDL_GetPixelFormatDetails((s)->format)->bytes_per_pixel)
#define SDL_SURFACE_MAPRGB(s, r, g, b) SDL_MapSurfaceRGB((s), (r), (g), (b))
#else
#define SDL_KEYSYM(k) ((k).keysym)
#define SDL_FAILED(x) ((x) < 0)
#define SDL_WHEEL_Y(e) ((e).wheel.y)
#define SDL_BUTTON_EVENT_STATE(b) ((b).state)
#define SDL_FINGER_ID(f) ((f).fingerId)
#define SDL_TOUCH_ID(f) ((f).touchId)
#define SDL_WINDOW_EVENT_ID(e) ((e).window.event)
#define SDL_IS_WINDOW_EVENT(e) ((e).type == SDL_WINDOWEVENT)
#define SDL_CASE_WINDOWEVENT case SDL_WINDOWEVENT
#define SDL_SURFACE_FORMAT(s) ((s)->format)
#define SDL_SURFACE_BITSPERPIXEL(s) ((s)->format->BitsPerPixel)
#define SDL_SURFACE_BYTESPERPIXEL(s) ((s)->format->BytesPerPixel)
#define SDL_SURFACE_MAPRGB(s, r, g, b) SDL_MapRGB((s)->format, (r), (g), (b))
#endif

#endif
