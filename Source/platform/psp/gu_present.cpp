#include "platform/psp/gu_present.h"

#include <algorithm>

#include <pspdisplay.h>
#include <pspgu.h>
#include <pspkernel.h>
#include <psputils.h>

namespace devilution {
namespace psp_gu {

namespace {

constexpr int ScreenWidth = 480;
constexpr int ScreenHeight = 272;
constexpr int ScreenStride = 512;

// The GU reads vertices and the CLUT directly from memory.
alignas(16) unsigned int DisplayList[4096];
alignas(64) uint16_t Clut[256];

bool Initialized = false;

struct Vertex {
	uint16_t u, v;
	int16_t x, y, z;
};

int NextPow2(int n)
{
	int result = 1;
	while (result < n)
		result <<= 1;
	return result;
}

} // namespace

void Init()
{
	if (Initialized)
		return;
	Initialized = true;

	sceGuInit();
	sceGuStart(GU_DIRECT, DisplayList);
	sceGuDrawBuffer(GU_PSM_5650, nullptr, ScreenStride);
	sceGuDispBuffer(ScreenWidth, ScreenHeight,
	    reinterpret_cast<void *>(ScreenStride * ScreenHeight * 2), ScreenStride);
	sceGuOffset(2048 - ScreenWidth / 2, 2048 - ScreenHeight / 2);
	sceGuViewport(2048, 2048, ScreenWidth, ScreenHeight);
	sceGuScissor(0, 0, ScreenWidth, ScreenHeight);
	sceGuEnable(GU_SCISSOR_TEST);
	sceGuDisable(GU_DEPTH_TEST);
	sceGuDepthMask(GU_TRUE); // Disable depth writes; no depth buffer is set.
	sceGuDisable(GU_BLEND);
	sceGuEnable(GU_TEXTURE_2D);
	sceGuFinish();
	sceGuSync(0, 0);
	sceDisplayWaitVblankStart();
	sceGuDisplay(GU_TRUE);
}

void UpdatePalette(const SDL_Color *colors)
{
	for (int i = 0; i < 256; i++) {
		Clut[i] = static_cast<uint16_t>(
		    (colors[i].r >> 3) | ((colors[i].g >> 2) << 5) | ((colors[i].b >> 3) << 11));
	}
	sceKernelDcacheWritebackRange(Clut, sizeof(Clut));
}

void Present(const uint8_t *pixels, int pitch, int width, int height, bool waitVsync)
{
	if (!Initialized)
		return;

	// The GE fetches texture data straight from RAM.
	sceKernelDcacheWritebackRange(pixels, static_cast<unsigned int>(pitch) * height);

	sceGuStart(GU_DIRECT, DisplayList);
	sceGuClutMode(GU_PSM_5650, 0, 0xff, 0);
	sceGuClutLoad(256 / 8, Clut);
	sceGuTexMode(GU_PSM_T8, 0, 0, GU_FALSE);
	sceGuTexFilter(GU_LINEAR, GU_LINEAR);
	sceGuTexFunc(GU_TFX_REPLACE, GU_TCC_RGB);
	sceGuTexWrap(GU_CLAMP, GU_CLAMP);

	// The GU cannot sample textures wider than 512: draw the frame as
	// consecutive texture columns sharing the same pixel buffer, and each
	// column in narrow strips to stay within the texture cache.
	constexpr int MaxTextureWidth = 512;
	constexpr int StripWidth = 32;
	for (int colBase = 0; colBase < width; colBase += MaxTextureWidth) {
		const int colWidth = std::min(MaxTextureWidth, width - colBase);
		sceGuTexImage(0, NextPow2(colWidth), NextPow2(height), pitch, pixels + colBase);
		for (int x = 0; x < colWidth; x += StripWidth) {
			const int stripWidth = std::min(StripWidth, colWidth - x);
			const int srcX0 = colBase + x;
			const int srcX1 = srcX0 + stripWidth;
			auto *vertices = static_cast<Vertex *>(sceGuGetMemory(2 * sizeof(Vertex)));
			vertices[0] = { static_cast<uint16_t>(x), 0,
				static_cast<int16_t>(srcX0 * ScreenWidth / width), 0, 0 };
			vertices[1] = { static_cast<uint16_t>(x + stripWidth), static_cast<uint16_t>(height),
				static_cast<int16_t>(srcX1 * ScreenWidth / width), ScreenHeight, 0 };
			sceGuDrawArray(GU_SPRITES,
			    GU_TEXTURE_16BIT | GU_VERTEX_16BIT | GU_TRANSFORM_2D, 2, nullptr, vertices);
		}
	}

	sceGuFinish();
	sceGuSync(0, 0);
	if (waitVsync)
		sceDisplayWaitVblankStart();
	sceGuSwapBuffers();
}

} // namespace psp_gu
} // namespace devilution
