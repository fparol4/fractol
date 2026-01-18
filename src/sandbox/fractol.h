#ifndef FRACTOL_H
# define FRACTOL_H

# include <stdlib.h>
# include <math.h>
# include <pthread.h>
# include "mlx.h"

# define WIDTH        800
# define HEIGHT       800
# define MAX_ITER     100
# define THREAD_COUNT 8

/* Linux / X11 Keycodes */
# define K_ESC   65307
# define K_UP    65362
# define K_DOWN  65364
# define K_LEFT  65361
# define K_RIGHT 65363
# define K_A     97
# define K_D     100
# define K_Z     122

typedef struct s_img {
    void    *img;
    char    *addr;
    int     bpp;
    int     line_len;
    int     endian;
}   t_img;

typedef struct s_fractal {
    void    *mlx;
    void    *win;
    t_img   img;
    double  zoom;
    double  shift_x;
    double  shift_y;
    double  julia_x;
    double  julia_y;
    int     color_offset;
    int     color_set;
}   t_fractal;

typedef struct s_thread {
    int         id;
    t_fractal   *f;
}   t_thread;

void    render(t_fractal *f);
#endif
