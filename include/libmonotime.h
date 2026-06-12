/*
    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at https://mozilla.org/MPL/2.0/.
*/

#ifndef LIBMONOTIME_H
#define LIBMONOTIME_H

#ifdef __cplusplus
    extern "C"
    {
#endif

#if defined(_WIN32) || defined(WIN32) || defined(_WIN64)
    #define LIBMONOTIME_OS_WINDOWS
#endif

#ifdef LIBMONOTIME_OS_WINDOWS
    #ifdef LIBMONOTIME_STATIC
        #ifdef _MSC_VER
            #define LIBMONOTIME_API
        #else
            #define LIBMONOTIME_API __attribute__((visibility("default")))
        #endif
    #else
        #ifdef _MSC_VER
            #ifdef LIBMONOTIME_EXPORT
                #define LIBMONOTIME_API __declspec(dllexport)
            #else
                #define LIBMONOTIME_API __declspec(dllimport)
            #endif
        #else
            #define LIBMONOTIME_API __attribute__((visibility("default")))
        #endif
    #endif
#else
    #define LIBMONOTIME_API __attribute__((visibility("default")))
#endif

#define LIBMONOTIME_ABI

#ifdef __cplusplus
    }
#endif

#endif