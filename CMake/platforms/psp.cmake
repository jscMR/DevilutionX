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

# Memory-constrained settings (see rg99.cmake for the 32 MiB baseline;
# PSP has more RAM so these are relaxed).
set(STREAM_ALL_AUDIO_MIN_FILE_SIZE 65536)
set(DEFAULT_AUDIO_BUFFER_SIZE 1024)
set(DEFAULT_AUDIO_RESAMPLING_QUALITY 2)
