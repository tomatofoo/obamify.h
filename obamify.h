/*
    MIT License

    Copyright (c) 2026 Tomatofu

    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    in the Software without restriction, including without limitation the rights
    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
    copies of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all
    copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
    SOFTWARE.
*/

#ifndef INCLUDE_OBAMIFY_H
#define INCLUDE_OBAMIFY_H

/* includes */
#include <stdint.h>

#ifndef OBM_DEF
#ifdef OBM_STATIC
#define OBM_DEF static
#elif defined(__cplusplus)
#define OBM_DEF extern "C"
#else
#define OBM_DEF extern
#endif
#endif

/* function prototypes */
uint32_t *obm_hungarian(uint32_t *src, uint32_t *tgt, size_t w, size_t h, uint32_t *dst);

#ifdef OBAMIFY_H_IMPLEMENTATION

#ifndef obm_libc_name /* e.g. SDL_malloc */
#define obm_libc_name(name) name
#endif

/* libc stuff */
#ifndef obm_malloc
#define obm_malloc(size) obm_libc_name(malloc)(size)
#endif
#ifndef obm_free
#define obm_free(mem) obm_libc_name(free)(mem)
#endif

/* misc. macros */
#define obm_r(clr) ((clr >> 16) & 0xFF)
#define obm_g(clr) ((clr >> 8) & 0xFF)
#define obm_b(clr) (clr & 0xFF)

/* priv. functions */
static uint32_t obm__clr_dist_sq(uint32_t clr1, uint32_t clr2) {
    /* imagemagick weights */
    int16_t r = (obm_r(clr1) - obm_r(clr2)) * 77 / 255;
    int16_t g = (obm_g(clr1) - obm_g(clr2)) * 153 / 255;
    int16_t b = (obm_b(clr1) - obm_b(clr2)) * 26 / 255;
    return r * r + g * g + b * b;
}

/* api implementations */
OBM_DEF uint32_t *obm_hungarian(uint32_t *src, uint32_t *tgt, size_t w, size_t h, uint32_t *dst) {
    if (dst == NULL) { dst = obm_malloc(sizeof(uint32_t) * w * h); }

    return dst;
}


#endif // OBAMIFY_H_IMPLEMENTATION
#endif // INCLUDE_OBAMIFY_H

