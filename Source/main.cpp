#ifdef USE_SDL3
#include <SDL3/SDL.h>
#else
#include <SDL.h>
#include <SDL_main.h>
#endif

#ifdef __SWITCH__
#include "platform/switch/network.h"
#include "platform/switch/random.hpp"
#include "platform/switch/romfs.hpp"
#endif
#ifdef __3DS__
#include "platform/ctr/system.h"
#endif
#ifdef __vita__
#include "platform/vita/network.h"
#include "platform/vita/random.hpp"
#endif
#ifdef NXDK
#include <nxdk/mount.h>
#endif
#ifdef GPERF_HEAP_MAIN
#include <gperftools/heap-profiler.h>
#endif

#ifdef __PSP__
#include <cstdio>
#include <cstdlib>
#include <malloc.h>
#include <new>
#include <string>
#include <string_view>

#include <psppower.h>
#include <pspsysmem.h>

#include "utils/file_util.h"
#include "utils/paths.h"
#endif

#include "diablo.h"

#if !defined(__APPLE__)
extern "C" const char *__asan_default_options() // NOLINT(bugprone-reserved-identifier, readability-identifier-naming)
{
	return "halt_on_error=0";
}
#endif

extern "C" int main(int argc, char **argv)
{
#ifdef __PSP__
	// Games start at 222 MHz; run the CPU/GPU at their 333/166 MHz maximum.
	scePowerSetClockFrequency(333, 333, 166);
	// SDL_GetPrefPath returns an unwritable umd0:/ path on PSP. Anchor
	// config/saves to the EBOOT's directory instead, falling back to the
	// memory stick when launched from read-only media (umd0:/disc0:).
	std::string pspWriteDir = "ms0:/PSP/GAME/devilutionx/";
	if (argc >= 1 && argv[0] != nullptr) {
		const std::string_view exePath = argv[0];
		const size_t lastSlash = exePath.find_last_of('/');
		if (lastSlash != std::string_view::npos
		    && !exePath.starts_with("umd0:") && !exePath.starts_with("disc0:")) {
			pspWriteDir = std::string(exePath.substr(0, lastSlash + 1));
		}
	}
	devilution::RecursivelyCreateDir(pspWriteDir.c_str());
	devilution::paths::SetPrefPath(pspWriteDir);
	devilution::paths::SetConfigPath(pspWriteDir);
	freopen((pspWriteDir + "psp_log.txt").c_str(), "w", stderr);
	setvbuf(stderr, nullptr, _IONBF, 0);
	SDL_LogSetAllPriority(SDL_LOG_PRIORITY_VERBOSE);
	// An allocation failure otherwise powers the console off without a trace.
	std::set_new_handler([]() {
		const struct mallinfo mi = mallinfo();
		std::fprintf(stderr, "OOM: heap arena=%d used=%d free=%d kernel free=%d largest=%d\n",
		    mi.arena, mi.uordblks, mi.fordblks,
		    sceKernelTotalFreeMemSize(), sceKernelMaxFreeMemSize());
		std::abort();
	});
#endif
#ifdef __SWITCH__
	switch_romfs_init();
	switch_enable_network();
#ifdef PACKET_ENCRYPTION
	randombytes_switchrandom_init();
#endif
#endif
#ifdef __3DS__
	ctr_sys_init();
#endif
#ifdef __vita__
	vita_enable_network();
#ifdef PACKET_ENCRYPTION
	randombytes_vitarandom_init();
#endif
#endif
#ifdef NXDK
	nxMountDrive('E', "\\Device\\Harddisk0\\Partition1\\");
#endif
#ifdef GPERF_HEAP_MAIN
	HeapProfilerStart("main");
#endif
	const int result = devilution::DiabloMain(argc, argv);
#ifdef GPERF_HEAP_MAIN
	HeapProfilerStop();
#endif
	return result;
}
