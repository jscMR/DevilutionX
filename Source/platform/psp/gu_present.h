#pragma once

#include <cstdint>

#include <SDL.h>

namespace devilution {
namespace psp_gu {

/** @brief Sets up the GU: double-buffered 480x272 RGB565 in VRAM. Idempotent. */
void Init();

/** @brief Rebuilds the 8-bit CLUT from 256 SDL colors. */
void UpdatePalette(const SDL_Color *colors);

/**
 * @brief Draws an 8-bit paletted frame as a T8+CLUT texture scaled to the
 * screen and swaps buffers. `width` may exceed the 512 GU texture limit;
 * the frame is drawn as multiple texture columns.
 */
void Present(const uint8_t *pixels, int pitch, int width, int height, bool waitVsync);

} // namespace psp_gu
} // namespace devilution
