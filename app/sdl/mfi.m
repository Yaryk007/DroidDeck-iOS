// SDL's joystick/apple/SDL_mfijoystick.m without the controller that is the Steam Deck's (Controls.m): Steam has that one from DeckPad.m, and not twice.
#include "SDL_internal.h"
#include "joystick/SDL_sysjoystick.h"
#include "joystick/SDL_joystick_c.h"
#import <GameController/GameController.h>

extern bool pad_is_deck(GCController *c) __attribute__((weak_import));
#define SDL_ShouldIgnoreJoystick(vendor, product, version, name) ((pad_is_deck && pad_is_deck(controller)) || SDL_ShouldIgnoreJoystick(vendor, product, version, name))
#include "joystick/apple/SDL_mfijoystick.m"
