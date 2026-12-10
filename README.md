# obamify.h
![Demo](/images/demo.png)

[Spu7Nix's obamify](https://github.com/Spu7Nix/obamify/) but as a single-header
C99 library. This does not support the Hungarian algorithm version of the 
original program, as that uses WAY too much space (a 320x320 image will use 39 
GiB of RAM) and is super slow.

## Features
- Iterative heuristic pixel-swap algorithm
- Support for any 32-bit RGB framebuffer (if using SDL, that is
`SDL_PIXELFORMAT_XRGB8888` or `SDL_PIXELFORMAT_ARGB8888`; obamify.h does not 
consider the alpha component if present).

## Demo
To run the demo, install the `SDL3` and `SDL3_image` development packages. 
Then, clone this repository, `cd` into the directory, and compile `demo.c` with
`-lSDL3 -lSDL3_image`:

```bash
git clone https://github.com/tomatofoo/obamify.h
cd obamify.h
cc -lSDL3 -lSDL3_image demo.c
```

The output file should be in `a.out` or whatever you specified with `-o`.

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
 *
 * src: source buffer, cannot be NULL
 * dst: destination buffer, can be same as source buffer, cannot be NULL
 * w, h: dimensions
 *
 * returns the new data object or NULL on error
 */
obm_data *obm_new(uint32_t *src, uint32_t *dst, int w, int h);

/* destroy an obm_data object
 * - frees pos buffer
 * - frees pointer itself
 *
 * data: data object, can be NULL
 */
void *obm_destroy(obm_data *data);

/* run one iteration
 * - writes to data object to update state
 * - writes to data object's destination buffer
 * - iterates n times to check for the best swap
 *
 * cfg: config
 * data: data object, cannot be NULL
 * tgt: target buffer, cannot be NULL
 * n: number of swaps to check
 * swap: pointer to swap struct, can be NULL
 *
 * returns true on success or false on error
 */
bool obm_next(
    obm_config cfg,
    obm_data *data,
    const uint32_t *tgt,
    size_t n,
    obm_swap *swap
);

/* run one iteration ad-hoc
 * - doesn't keep track of state using a data object (hence "adhoc")
 * - writes to swap struct
 *
 * cfg: config
 * src: source buffer, cannot be NULL
 * tgt: target buffer, cannot be NULL
 * w, h: dimensions
 * n: number of swaps to check
 * swap: ponter to swap struct, cannot be NuLL
 *
 * returns true on success or false on error
 */
bool obm_adhoc(
    obm_config cfg,
    const uint32_t *src,
    const uint32_t *tgt,
    int w, int h,
    size_t n,
    obm_swap *swap
);

```

