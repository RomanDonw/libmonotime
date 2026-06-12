/*
    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at https://mozilla.org/MPL/2.0/.
*/

#define _POSIX_C_SOURCE 199309L
#define _GNU_SOURCE

#include "libmonotime.h"

#if defined(LIBMONOTONIC_PLATFORM_WINDOWS)
    #include <windows.h>
#elif defined(LIBMONOTONIC_PLATFORM_APPLE)
    #include <mach/mach_time.h>
#else
    #include <time.h>
#endif

bool monotime_now(monotime_t *time)
{
    #if defined(LIBMONOTONIC_PLATFORM_WINDOWS)
        LARGE_INTEGER ticks, freq;
        if (!QueryPerformanceCounter(&ticks) || !QueryPerformanceFrequency(&freq)) return false;

        if (time) *time = (ticks.QuadPart / freq.QuadPart) * MONOTIME_SECOND + (ticks.QuadPart % freq.QuadPart) * MONOTIME_SECOND / freq.QuadPart;
    #elif defined(LIBMONOTONIC_PLATFORM_APPLE)
        mach_timebase_info_data_t base;
        if (mach_timebase_info(&base) != KERN_SUCCESS) return false;
        
        if (time) *time = mach_absolute_time() * (base.numer / base.denom);
    #else
        struct timespec ts;
        if (clock_gettime(CLOCK_MONOTONIC, &ts)) return false;

        if (time) *time = ts.tv_sec * MONOTIME_SECOND + ts.tv_nsec;
    #endif
    return true;
}