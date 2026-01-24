#include "../lib/libft/libft.h"
#include "../lib/mlx/mlx.h"
#include <complex.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NAME "Fractol_Final"
#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 150

#define K_ZERO 48
#define K_ESC 65307
#define K_UP 65362
#define K_DOWN 65364
#define K_LEFT 65361
#define K_RIGHT 65363
#define M_SCROLL_UP 4
#define M_SCROLL_DOWN 5
#define ON_DESTROY 17

#define LOG2_INV 1.44269504089
#define S_CURVE 0.1
#define COLOR_A 127.5

typedef struct s_img {
    void    *img;
    char    *addr;
    int     bpp;
    int     line_len;
    int     endian;
} t_img;

typedef struct s_fractal {
    void    *mlx;
    void    *win;
    t_img   img;
    double  zoom;
    double  shift_x;
    double  shift_y;
    int     mode;
    double  julia_r;
    double  julia_i;
} t_fractal;

static int is_valid_float(char *str)
{
    int i = 0;
    int dot = 0;
    int digit = 0;

    if (!str || !*str) return (0);
    if (str[i] == '-' || str[i] == '+') i++;
    while (str[i])
    {
        if (str[i] >= '0' && str[i] <= '9') digit = 1;
        else if (str[i] == '.')
        {
            if (dot) return (0);
            dot = 1;
        }
        else return (0);
        i++;
    }
    return (digit);
}

double ft_atof(char *str)
{
    double val = 0.0;
    double dec = 0.1;
    double sign = 1.0;

    if (*str == '-' || *str == '+')
        if (*str++ == '-') sign = -1.0;
    while (*str >= '0' && *str <= '9')
        val = val * 10.0 + (*str++ - '0');
    if (*str == '.')
    {
        str++;
        while (*str >= '0' && *str <= '9')
        {
            val += (*str++ - '0') * dec;
            dec /= 10.0;
        }
    }
    return (val * sign);
}

static int get_smooth_color(int i, double zr, double zi)
{
    double  smooth_i;
    double  z_mag_sq;

    if (i == MAX_ITER) return (0x000000);
    z_mag_sq = zr * zr + zi * zi;
    smooth_i = i - log(log(z_mag_sq) * 12) * LOG2_INV;
    return (((int)(sin(S_CURVE * smooth_i + 0) * COLOR_A + COLOR_A) << 16) |
            ((int)(sin(S_CURVE * smooth_i + 2) * COLOR_A + COLOR_A) << 8) |
            ((int)(sin(S_CURVE * smooth_i + 64) * COLOR_A + COLOR_A)));
}

int calculate_fractal(t_fractal *f, double nx, double ny)
{
    double zr, zi, cr, ci, zr2, zi2;
    int i = 0;

    if (f->mode == 0) {
        zr = 0; zi = 0; cr = nx; ci = ny;
    } else {
        zr = nx; zi = ny; cr = f->julia_r; ci = f->julia_i;
    }
    zr2 = zr * zr; zi2 = zi * zi;
    while (zr2 + zi2 <= 4.0 && i < MAX_ITER) {
        zi = 2 * zr * zi + ci;
        zr = zr2 - zi2 + cr;
        zr2 = zr * zr; zi2 = zi * zi;
        i++;
    }
    return (get_smooth_color(i, zr, zi));
}

void render(t_fractal *f)
{
    int x, y;
    double nx, ny;
    char *dst;
    int step = f->img.bpp >> 3;

    y = -1;
    while (++y < HEIGHT) {
        ny = (y - HEIGHT / 2.0) / (0.5 * f->zoom * HEIGHT) + f->shift_y;
        dst = f->img.addr + (y * f->img.line_len);
        x = -1;
        while (++x < WIDTH) {
            nx = (x - WIDTH / 2.0) / (0.5 * f->zoom * WIDTH) + f->shift_x;
            *(unsigned int*)dst = calculate_fractal(f, nx, ny);
            dst += step;
        }
    }
    mlx_put_image_to_window(f->mlx, f->win, f->img.img, 0, 0);
    printf("\rPos: [%.10f, %.10f] | Zoom: x%.2f          ", f->shift_x, f->shift_y, f->zoom);
    fflush(stdout);
}

int close_handler(t_fractal *f)
{
    if (f->img.img)
        mlx_destroy_image(f->mlx, f->img.img);

    if (f->win)
        mlx_destroy_window(f->mlx, f->win);

    mlx_destroy_display(f->mlx);
    free(f->mlx);
    printf("\nExiting Fract-ol... Clean exit.\n");
    exit(0);
    return (0);
}

int handle_keypress(int keysym, t_fractal *f)
{
    double move = 0.1 / f->zoom;
    if (keysym == K_ESC) close_handler(f);
    else if (keysym == K_UP) f->shift_y -= move;
    else if (keysym == K_DOWN) f->shift_y += move;
    else if (keysym == K_LEFT) f->shift_x -= move;
    else if (keysym == K_RIGHT) f->shift_x += move;
    else if (keysym == K_ZERO) {
        f->zoom = (f->mode == 0) ? 1.0 : 0.4;
        f->shift_x = (f->mode == 0) ? -0.5 : 0;
        f->shift_y = 0;
    } else return (0);
    render(f);
    return (0);
}

int mouse_handler(int button, int x, int y, t_fractal *f)
{
    double m_re = (x - WIDTH / 2.0) / (0.5 * f->zoom * WIDTH) + f->shift_x;
    double m_im = (y - HEIGHT / 2.0) / (0.5 * f->zoom * HEIGHT) + f->shift_y;
    if (button == M_SCROLL_UP) f->zoom *= 1.1;
    else if (button == M_SCROLL_DOWN) f->zoom *= 0.9;
    else return (0);
    f->shift_x = m_re - (x - WIDTH / 2.0) / (0.5 * f->zoom * WIDTH);
    f->shift_y = m_im - (y - HEIGHT / 2.0) / (0.5 * f->zoom * HEIGHT);
    render(f);
    return (0);
}

int print_help(void)
{
    write(1, "Usage: ./fractol mandelbrot\n", 28);
    write(1, "Usage: ./fractol julia <r> <i>\n\n", 32);
    write(1, "Valid Julia Options:\n", 21);
    write(1, " Rabbit:    -0.123  0.745\n", 27);
    write(1, " Seahorse:  -0.75   0.11\n", 26);
    write(1, " Dendrite:   0.0    1.0\n", 25);
    write(1, " Sparkle:   -0.4    0.6\n", 25);
    write(1, " Golden:    -0.618  0.5\n", 25);
    exit(1);
}

int main(int argc, char **argv)
{
    t_fractal f;

    if (argc == 2 && !ft_strncmp(argv[1], "mandelbrot", 11))
        f.mode = 0;
    else if (argc == 4 && !ft_strncmp(argv[1], "julia", 6))
    {
        if (!is_valid_float(argv[2]) || !is_valid_float(argv[3]))
            return (write(2, "Invalid parameters\n", 19), 1);
        f.mode = 1;
        f.julia_r = ft_atof(argv[2]);
        f.julia_i = ft_atof(argv[3]);
    }
    else
        return (print_help());
    f.mlx = mlx_init();
    f.win = mlx_new_window(f.mlx, WIDTH, HEIGHT, NAME);
    f.img.img = mlx_new_image(f.mlx, WIDTH, HEIGHT);
    f.img.addr = mlx_get_data_addr(f.img.img, &f.img.bpp, &f.img.line_len, &f.img.endian);
    f.zoom = (f.mode == 0) ? 1.0 : 0.4;
    f.shift_x = (f.mode == 0) ? -0.5 : 0;
    f.shift_y = 0;
    render(&f);
    mlx_hook(f.win, 2, 1L << 0, handle_keypress, &f);
    mlx_hook(f.win, 4, 1L << 2, mouse_handler, &f);
    mlx_hook(f.win, ON_DESTROY, 0, close_handler, &f);
    mlx_loop(f.mlx);
    return (0);
}
