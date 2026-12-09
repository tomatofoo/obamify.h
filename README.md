# obamify.h
Spu7nix's obamify but as a single-header C99 library. This does not support the
Hungarian version of the algorithm, as that uses WAY too much space (a 320x320
image will use 39 GiB of RAM) and is super slow.

## Features
- Iterative heuristic pixel-swap algorithm
- Support for any 32-bit framebuffer (if using SDL, that is
`SDL_PIXELFORMAT_ARGB8888`)

## API
This library is in the style of 
[stb single-header libraries](https://github.com/nothings/stb). Define 
`#OBAMIFY_H_IMPLEMENTATION` in the file you want to include the 
implementation in.
### Macros
```C
#ifndef OBM_FPT
#define OBM_FPT double /* floating-point type */
#endif
#ifndef OBM_INT_MAX
#define OBM_INT_MAX INT_MAX
#endif
#ifndef OBM_UINT32_MAX
#define OBM_UINT32_MAX UINT32_MAX
#endif
#ifndef obm_malloc
#define obm_malloc(size) malloc(size)
#endif
#ifndef obm_free
#define obm_free(p) free(p)
#endif
#ifndef obm_rand
#define obm_rand(...) rand(__VA_ARGS__)
#endif

#define obm_randrange(x, y) (obm_rand() % ((y) - (x) + 1) + (x))
#define obm_x(i, w) ((i) % (w)) /* get x from index and width */
#define obm_y(i, w) ((i) / (w)) /* get y from index and width */
#define obm_i(x, y, w) ((y) * (w) + (x)) /* get index from x, y, and width */
#define obm_r(clr) (((clr) >> 16) & 0xFF) /* get red from color */
#define obm_g(clr) (((clr) >> 8) & 0xFF) /* get green from color */
#define obm_b(clr) ((clr) & 0xFF) /* get blue from color */
```

### Structs
```C
typedef struct obm_config {
    OBM_FPT c; /* cost weight for color distance */
    OBM_FPT d; /* cost weight for euclidean distance */
    uint32_t maxdist; /* max distance a pixel can move, or 0 for no limit */
} obm_config;

typedef struct obm_data {
    int w; /* width */
    int h; /* height */
    int a; /* area (w * h) */
    uint32_t *src; /* source buffer; is not touched after initialization */
    uint32_t *dst; /* destination buffer to write to */
    size_t *pos; /* position buffer; stores original position of each pixel */
} obm_data;

typedef struct obm_swap {
    size_t i1; /* index 1 */
    size_t i2; /* index 2 */
} obm_swap;

```

### Functions
```C
/* create a new obm_data object
 * - mallocs a buffer of (w * h) size_t
 * - copies source buffer to destination buffer
 * returns the new data object or NULL on error
 */
obm_data *obm_new(
    uint32_t *src, /* source buffer, cannot be NULL */
    uint32_t *dst, /* destination buffer to write to, cannot be NULL */
    int w, int h /* dimensions */
);

/* destroy an obm_data object
 * - frees pos buffer
 * - frees pointer itself
 */
void *obm_destroy(obm_data *data);

/* run one iteration
 * - writes to data object to update state
 * - writes to data object's destination buffer
 * - iterates n times to check for a swap that gets closer to target buffer
 * returns true on success or false on error
 */
bool obm_next(
    obm_config cfg, /* config */
    obm_data *data, /* data, cannot be NULL */
    const uint32_t *tgt, /* target buffer, cannot be NULL */
    size_t n, /* number of swaps to check */
    obm_swap *swap /* pointer to swap struct to write to, can be NULL */
);

/* run one iteration ad-hoc
 * - doesn't keep track of state using a data object (hence "adhoc")
 * - only writes to swap struct
 * returns true on success or false on error
 */
bool obm_adhoc(
    obm_config cfg, /* config */
    const uint32_t *src, /* source buffer, cannot be NULL */
    const uint32_t *tgt, /* target buffer, cannot be NULL */
    int w, int h, /* dimensions */
    size_t n, /* number of swaps to check */
    obm_swap *swap /* pointer to swap struct to write to, cannot be NULL */
);

```

