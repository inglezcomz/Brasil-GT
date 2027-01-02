/* Portable no-op adapters for the Dreamcast APIs used in main.c. They do
   not emulate the console. The test drives the game at a fixed 60 Hz. */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#define KOS_INIT_FLAGS(x)
#define PVR_CMD_VERTEX 0
#define PVR_CMD_VERTEX_EOL 1
#define PVR_CULLING_NONE 0
#define PVR_TXRENV_MODULATE 0
#define PVR_BINSIZE_32 32
#define pvr_mem_malloc malloc
#define pvr_mem_free free
#define pvr_txr_load(a,b,n) memcpy(b,a,n)
#define pvr_poly_cxt_col(c,...) (c)->ptr=NULL
#define pvr_poly_cxt_txr(c,l,f,w,h,p,b) (c)->ptr=p
#define pvr_poly_compile(h,c) *(h)=(c)->ptr
#define pvr_wait_ready()
#define pvr_scene_begin()
#define pvr_scene_finish()
#define pvr_prim(...)
#define pvr_list_begin(...)
#define pvr_list_finish()
#define pvr_init(...) 0
#define snd_init()
#define snd_sfx_load(...) 0
#define snd_sfx_play(...)
#define CONT_DPAD_LEFT 1
#define CONT_DPAD_RIGHT 2
#define CONT_DPAD_UP 4
#define CONT_DPAD_DOWN 8
#define CONT_START 16
#define CONT_X 32
#define CONT_Y 64
#define CONT_A 128
#define CONT_B 256
typedef int sfxhnd_t,maple_device_t;
typedef struct {int buttons,rtrig,ltrig,joyx;} cont_state_t;
typedef uint16_t *pvr_ptr_t,*pvr_poly_hdr_t;
typedef struct {struct {int culling;} gen;struct {int env;} txr;uint16_t *ptr;} pvr_poly_cxt_t;
typedef struct {int flags;float x,y,z,u,v;uint32_t argb;} pvr_vertex_t;
typedef struct {int opb_sizes[5];int vertex_buf_size;} pvr_init_params_t;
#define maple_enum_type(...) NULL
#define maple_dev_status(...) NULL
static uint64_t timer_us_gettime64(void){return 0;}

#define PVR_BINSIZE_16 16
#define snd_sfx_unload(h) ((void)0)
#define snd_sfx_stop_all() ((void)0)
