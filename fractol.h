/* LIBS (C) */
#include <complex.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <unistd.h>

/* LIBS (EXT) */
#include "lib/libft/libft.h"
#include "lib/mlx/mlx.h"

/* PROGRAM */
#define P_MAX_ITER 150
#define P_MANDELBROT "mandelbrot"
#define P_JULIA "julia"

/* KEYS */
#define K_ZERO 48
#define K_ESC 65307
#define K_UP 65362
#define K_DOWN 65364
#define K_LEFT 65361
#define K_RIGHT 65363
#define K_SCROLL_UP 4
#define K_SCROLL_DOWN 5

/* WINDOW */
#define W_NAME "Fract'ol"
#define W_WIDTH 650
#define W_HEIGHT 450
#define W_START_ZOOM 1.0
#define W_START_SHIFT_X 0
#define W_START_SHIFT_Y 0
#define W_CENTER 2.0
#define W_SCALE 0.25

/* COLORS */
#define C_CURVE 0.1
#define C_BASE 127.5
#define C_BLACK 0x000000

/* MATH */
#define LOG2_INV 1.4426

/* MLX */
#define MLX_ON_DESTROY 17

/* STRUCTS */
typedef struct s_img {
    void    *img;
    char    *addr;
    int     bpp;
    int     line_len;
    int     endian;
} t_img;

typedef struct {
    void    *mlx;
    void    *win;
    t_img   img;
    int     mode;
    double  julia_r;
    double  julia_i;
    double  shift_x;
    double  shift_y;
    double  zoom;
} t_fractal;

typedef struct
{
    int r;
    int g;
    int b;
} t_color;

typedef struct
{
	double zr;
	double zi;
	double cr;
	double ci;
	double zrs;
	double zis;
} t_fractal_complex;

typedef struct
{
    int x;
    int y;
    double zr;
    double zi;
    char *addr;
} t_fractal_px;


/* src/fractol.c */
int ft_color(int i, double zr, double zi);
int ft_fractal(t_fractal *f, t_fractal_px px);

/* src/render.c */
void    ft_render(t_fractal *f);
double  ft_ratio(t_fractal *f, int z, int size);

/* src/handler.c */
int     ft_handle_keypress(int key, t_fractal *f);
int     ft_handle_scroll(int key, int x, int y, t_fractal *f);
int     ft_handle_close(t_fractal *f);
void    ft_handle_help(void);

/* src/ft_render.c */
void ft_render(t_fractal *f);
double ft_ratio(t_fractal *f, int z, int size);

/* src/main.c */
void ft_handle_args(t_fractal *f, int argc, char **argv);
void ft_init(t_fractal *f);
