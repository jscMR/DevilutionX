FROM pspdev-devx

# SDL2-PSP crea todos los hilos internos (incluido el de audio) con una pila
# fija de 32 KiB (0x8000 en src/thread/psp/SDL_systhread.c). El decodificador
# de audio de DevilutionX la desborda y cuelga la consola. Recompilamos SDL2
# con 128 KiB por defecto.
RUN apk add --no-cache git \
 && git clone --depth 1 --branch release-2.32.10 https://github.com/libsdl-org/SDL /tmp/SDL \
 && grep -n '0x8000' /tmp/SDL/src/thread/psp/SDL_systhread.c \
 && sed -i 's/: 0x8000/: 0x20000/' /tmp/SDL/src/thread/psp/SDL_systhread.c \
 && grep -n '0x20000' /tmp/SDL/src/thread/psp/SDL_systhread.c \
 && cd /tmp/SDL \
 && psp-cmake -S. -Bbuild -DCMAKE_BUILD_TYPE=Release -DSDL_SHARED=OFF -DSDL_STATIC=ON -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
 && cmake --build build -j"$(nproc)" \
 && cp build/libSDL2.a /usr/local/pspdev/psp/lib/libSDL2.a \
 && cp build/libSDL2main.a /usr/local/pspdev/psp/lib/libSDL2main.a \
 && rm -rf /tmp/SDL
