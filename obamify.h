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

/* macro settings */
#ifndef OBM_FPT
#define OBM_FPT double
#endif

typedef struct obm_config {
    OBM_FPT c;
    OBM_FPT d;
    uint32_t maxdist;
} obm_config;

typedef struct obm_data {
    int w;
    int h;
    uint32_t *src;
    uint32_t *dst;
    size_t *pos;
    int a;
} obm_data;

typedef struct obm_swap {
    size_t i1;
    size_t i2;
} obm_swap;

/* macro settings */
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
OBM_DEF obm_data *obm_new(uint32_t *src, uint32_t *dst, int w, int h);
OBM_DEF void obm_destroy(obm_data *obm_new);
OBM_DEF uint32_t *obm_hungarian(obm_config, obm_data *data, uint32_t *tgt);
OBM_DEF bool obm_adhoc(
    obm_config config,
    uint32_t *src,
    uint32_t *tgt,
    int w, int h,
    size_t n,
    obm_swap *swap
);
OBM_DEF bool obm_next(
    obm_config config,
    obm_data *data,
    uint32_t *tgt,
    size_t n,
    obm_swap *swap
);

#ifdef OBAMIFY_H_IMPLEMENTATION

/* includes */
#include <stdlib.h>
#include <tgmath.h>
#include <limits.h>

/* utility macros */
#ifndef obm_libc_name /* e.g. SDL_malloc */
#define obm_libc_name(name) name
#endif

/* libc stuff */
#ifndef OBM_INT_MAX
#define OBM_INT_MAX obm_libc_name(INT_MAX)
#endif
#ifndef OBM_UINT32_MAX
#define OBM_UINT32_MAX obm_libc_name(UINT32_MAX)
#endif

#ifndef obm_malloc
#define obm_malloc(size) obm_libc_name(malloc)(size)
#endif
#ifndef obm_free
#define obm_free(p) obm_libc_name(free)(p)
#endif

#ifndef obm_rand
#define obm_rand(...) obm_libc_name(rand)(__VA_ARGS__)
#endif

/* misc. macros */
#define obm_randrange(x, y) (obm_rand() % ((y) - (x) + 1) + (x))
#define obm_x(i, w) ((i) % (w))
#define obm_y(i, w) ((i) / (w))
#define obm_i(x, y, w) ((y) * (w) + (x))
#define obm_r(clr) (((clr) >> 16) & 0xFF)
#define obm_g(clr) (((clr) >> 8) & 0xFF)
#define obm_b(clr) ((clr) & 0xFF)

/* priv. functions */
static int obm__min(int x, int y) { return x < y ? x : y; }
static int obm__max(int x, int y) { return x > y ? x : y; }

static uint32_t obm__clrdist_sq(uint32_t clr1, uint32_t clr2) {
    /* basic rgb eucdist works fine */
    int16_t r = (obm_r(clr1) - obm_r(clr2));
    int16_t g = (obm_g(clr1) - obm_g(clr2));
    int16_t b = (obm_b(clr1) - obm_b(clr2));
    return r * r + g * g + b * b;
}

static uint64_t obm__dist_sq(int x1, int y1, int x2, int y2) {
    int y = y1 - y2;
    int x = x1 - x2;
    return x * x + y * y;
}

static bool obm__next(
    obm_config *config,
    uint32_t *src,
    uint32_t *tgt,
    size_t *pos,
    int w, int h, int a,
    size_t n,
    obm_swap *swap
) {
    /* FIXME: figure out why the same src and tgt images still morph the src */
    size_t i1 = obm_rand() % a;
    size_t i2;
    uint32_t clrdist_sq;
    uint64_t dist_sq;
    uint64_t maxdist_sq = config->maxdist * config->maxdist;
    OBM_FPT cost;
    OBM_FPT mincost = 0;
    size_t best;
    size_t i1pos = pos == NULL ? i1 : pos[i1];
    int x = obm_x(i1pos, w);
    int y = obm_y(i1pos, w);
    for (size_t i = 0; i < n; i++) {
        if (maxdist_sq == 0) { do { i2 = obm_rand() % a; } while (i2 == i1); }
        else {
            do {
                i2 = obm_i(
                    obm_randrange(
                        obm__max(x - config->maxdist, 0),
                        obm__min(x + config->maxdist, w - 1)
                    ),
                    obm_randrange(
                        obm__max(y - config->maxdist, 0),
                        obm__min(y + config->maxdist, h - 1)
                    ),
                    w
                );
            } while (i2 == i1);
        }
        if (pos == NULL) {
            dist_sq = obm__dist_sq(
                obm_x(i1, w), obm_y(i2, w),
                obm_x(i2, w), obm_y(i2, w)
            );
        }
        else {
            dist_sq = (
                obm__dist_sq(x, y, obm_x(i2, w), obm_y(i2, w))
                + obm__dist_sq(
                    obm_x(pos[i2], w), obm_y(pos[i2], w),
                    obm_x(i1, w), obm_y(i2, w)
                )
            ) >> 1;
        }
        if (dist_sq > maxdist_sq && maxdist_sq != 0) { continue; }
        clrdist_sq = (
            obm__clrdist_sq(src[i1], tgt[i2])
            + obm__clrdist_sq(src[i2], tgt[i1])
        );
        if (obm__clrdist_sq(src[i1], tgt[i1])
            + obm__clrdist_sq(src[i2], tgt[i2])
            <= clrdist_sq
        ) { continue; }
        cost = config->c * clrdist_sq + config->d * dist_sq;
        if (cost < mincost || mincost == 0) {
            mincost = cost;
            best = i2;
        }
    }
    if (mincost == 0) { return false; }

    swap->i1 = i1;
    swap->i2 = best;
    return true;
}

/* api implementations */
OBM_DEF obm_data *obm_new(uint32_t *src, uint32_t *dst, int w, int h) {
    if (src == NULL) { return NULL; }
    if (dst == NULL) { return NULL; }
    obm_data *data = obm_malloc(sizeof(obm_data));
    if (data == NULL) { return NULL; }
    if (w > OBM_INT_MAX / h) { return NULL; }
    data->w = w;
    data->h = h;
    data->a = w * h;
    data->src = src;
    data->dst = dst;
    data->pos = NULL;

    return data;
}

OBM_DEF void obm_destroy(obm_data *data) {
    if (data == NULL) { return; }
    obm_free(data->pos);
    obm_free(data);
}

OBM_DEF uint32_t *obm_hungarian(
    obm_config config, obm_data *data, uint32_t *tgt
) {
    if (data == NULL) { return NULL; }
    return NULL;

    return data->dst;
}

OBM_DEF bool obm_adhoc(
    obm_config config,
    uint32_t *src,
    uint32_t *tgt,
    int w, int h,
    size_t n,
    obm_swap *swap
) {
    if (src == NULL) { return false; }
    if (tgt == NULL) { return false; }
    if (swap == NULL) { return false; }
    if (!obm__next(&config, src, tgt, NULL, w, h, w * h, n, swap)) {
        return false;
    }

    return true;
}

OBM_DEF bool obm_next(
    obm_config config,
    obm_data *data,
    uint32_t *tgt,
    size_t n,
    obm_swap *swap
) {
    if (data == NULL) { return false; }
    if (tgt == NULL) { return false; }
    if (data->pos == NULL) { /* on first iteration */
        data->pos = obm_malloc(sizeof(size_t) * data->a);
        if (data->pos == NULL) { return false; }
        for (size_t i = 0; i < data->a; i++) { data->pos[i] = i; }
    }
    
    obm_swap sw;
    if (swap == NULL) { swap = &sw; }
    if (!obm__next(
        &config,
        data->dst,
        tgt,
        data->pos,
        data->w, data->h, data->a,
        n,
        swap
    )) { return false; }

    size_t temp = data->pos[swap->i1];
    data->pos[swap->i1] = data->pos[swap->i2];
    data->pos[swap->i2] = temp;
    temp = data->dst[swap->i1];
    data->dst[swap->i1] = data->dst[swap->i2];
    data->dst[swap->i2] = temp;

    return true;
}


#endif // OBAMIFY_H_IMPLEMENTATION
#endif // INCLUDE_OBAMIFY_H

