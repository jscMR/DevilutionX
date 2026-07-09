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

# Native screen resolution. Rendering at 640x480 and downscaling (the
# rg99.cmake approach) is NOT possible here: the PSP GU limits textures
# to 512x512, so the SDL2 renderer cannot create the 640-wide logical
# framebuffer. UI screens assume a 640x480 canvas (UIRectangle in
# Source/utils/display.cpp) and are cropped at this size for now.
set(DEFAULT_WIDTH 480)
set(DEFAULT_HEIGHT 272)

# Memory-constrained settings (see rg99.cmake for the 32 MiB baseline;
# PSP has more RAM so these are relaxed).
set(STREAM_ALL_AUDIO_MIN_FILE_SIZE 65536)
set(DEFAULT_AUDIO_BUFFER_SIZE 1024)
set(DEFAULT_AUDIO_RESAMPLING_QUALITY 2)
