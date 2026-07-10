# Sony PSP (pspdev toolchain, SDL2)
# PSP-1000: 32 MiB RAM; PSP-2000/3000: 64 MiB. Screen: 480x272.
set(ASAN OFF)
set(UBSAN OFF)
set(BUILD_TESTING OFF)
set(NONET ON)
set(DEVILUTIONX_SYSTEM_SDL_IMAGE OFF)
set(DEVILUTIONX_SYSTEM_LIBSODIUM OFF)
set(PREFILL_PLAYER_NAME ON)
set(DEVILUTIONX_GAMEPAD_TYPE PlayStation)

# psp-fixup-imports needs the SCE sections that strip would remove.
set(DEVILUTIONX_DISABLE_STRIP ON)
set(DISABLE_LTO ON)

# Render at 640x480 (the minimum the UI screens are designed for) and let
# the GU scale down to the 480x272 screen. The GU limits textures to
# 512x512 and does not report it via SDL_GetRendererInfo, so the present
# path splits the framebuffer into <=512-wide texture columns (see
# ReinitializeTexture in Source/utils/display.cpp).
set(DEFAULT_WIDTH 640)
set(DEFAULT_HEIGHT 480)
set(DEVILUTIONX_MAX_TEXTURE_SIZE 512)

# BGR565 is a native GU format; the default RGB888 is not supported by the
# SDL2 PSP renderer, forcing a full-frame CPU conversion on every present.
set(DEVILUTIONX_DISPLAY_TEXTURE_FORMAT SDL_PIXELFORMAT_BGR565)

# Per-pixel lighting rasterizes a viewport-sized lightmap in software every
# frame and doubles the per-pixel lookups in the world blit; far too slow on
# the 333 MHz CPU (same default as n3ds/dos).
set(DEFAULT_PER_PIXEL_LIGHTING false)

# The stock SDL2 PSP backend creates every internal thread (audio included)
# with a fixed 32 KiB stack (src/thread/psp/SDL_systhread.c) that the audio
# decoder overflows inside the audio callback, hard-crashing the console.
# Build against the SDL2 from Packaging/psp/Dockerfile (128 KiB stacks).
# Music must stay streamed: loading a decompressed full-game track needs a
# 12-24 MiB contiguous block that the fragmented heap cannot provide when
# re-entering a level (out-of-memory power-off on returning to town).
set(DEFAULT_AUDIO_BUFFER_SIZE 1024)
set(DEFAULT_AUDIO_RESAMPLING_QUALITY 2)
