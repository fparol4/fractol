#include "fractol.h"

static inline void ft_putpixel(t_img *img, int x, int y, int color)
{
    char *dst = img->addr + (y * img->line_len + x * (img->bpp / 8));
    *(unsigned int*)dst = color;
}

static inline int get_color(int iter, int offset, int set)
{
    double t;
    if (iter == MAX_ITER) return (0x000000);
    t = (double)(iter + offset) / MAX_ITER;

    if (set == 0) // Classic
        return ((int)(9*(1-t)*t*t*t*255) << 16 | (int)(15*(1-t)*(1-t)*t*t*255) << 8 | (int)(8.5*(1-t)*(1-t)*(1-t)*t*255));
    if (set == 1) // Fire
        return ((int)(15*(1-t)*t*255) << 16 | (int)(9*(1-t)*(1-t)*t*t*255) << 8 | (int)(2*(1-t)*255));
    return ((int)(2*(1-t)*255) << 16 | (int)(9*(1-t)*t*255) << 8 | (int)(15*(1-t)*t*t*t*255)); // Electric
}

static inline int julia_iter(double zr, double zi, t_fractal *f)
{
    double zr2 = zr * zr, zi2 = zi * zi;
    int i = 0;
    while (zr2 + zi2 <= 4.0 && i < MAX_ITER)
    {
        zi = 2.0 * zr * zi + f->julia_y;
        zr = zr2 - zi2 + f->julia_x;
        zr2 = zr * zr;
        zi2 = zi * zi;
        i++;
    }
    return (i);
}

void *render_thread(void *arg)
{
    t_thread *d = (t_thread *)arg;
    double x_step = (4.0 / WIDTH) * d->f->zoom;
    double y_step = (4.0 / HEIGHT) * d->f->zoom;
    int y = (HEIGHT / THREAD_COUNT) * d->id;
    int y_end = (HEIGHT / THREAD_COUNT) * (d->id + 1);

    while (y < y_end)
    {
        double zi = (y - HEIGHT / 2.0) * y_step + d->f->shift_y;
        int x = -1;
        while (++x < WIDTH)
        {
            double zr = (x - WIDTH / 2.0) * x_step + d->f->shift_x;
            ft_putpixel(&d->f->img, x, y, get_color(julia_iter(zr, zi, d->f), d->f->color_offset, d->f->color_set));
        }
        y++;
    }
    return (NULL);
}

void render(t_fractal *f)
{
    pthread_t threads[THREAD_COUNT];
    t_thread data[THREAD_COUNT];
    int i = -1;
    while (++i < THREAD_COUNT)
    {
        data[i] = (t_thread){i, f};
        pthread_create(&threads[i], NULL, render_thread, &data[i]);
    }
    while (--i >= 0) pthread_join(threads[i], NULL);
    mlx_put_image_to_window(f->mlx, f->win, f->img.img, 0, 0);
}

int mouse_hook(int button, int x, int y, t_fractal *f)
{
    double m_zr = (x - WIDTH / 2.0) * (4.0 / WIDTH) * f->zoom + f->shift_x;
    double m_zi = (y - HEIGHT / 2.0) * (4.0 / HEIGHT) * f->zoom + f->shift_y;
    if (button == 4) f->zoom *= 0.9;
    else if (button == 5) f->zoom *= 1.1;
    f->shift_x = m_zr - (x - WIDTH / 2.0) * (4.0 / WIDTH) * f->zoom;
    f->shift_y = m_zi - (y - HEIGHT / 2.0) * (4.0 / HEIGHT) * f->zoom;
    render(f);
    return (0);
}

int key_hook(int key, t_fractal *f)
{
    if (key == K_ESC) exit(0);
    if (key == K_UP) f->shift_y -= 0.1 * f->zoom;
    if (key == K_DOWN) f->shift_y += 0.1 * f->zoom;
    if (key == K_LEFT) f->shift_x -= 0.1 * f->zoom;
    if (key == K_RIGHT) f->shift_x += 0.1 * f->zoom;
    if (key == K_A) f->color_offset -= 5;
    if (key == K_D) f->color_offset += 5;
    if (key == K_Z) f->color_set = (f->color_set + 1) % 3;
    render(f);
    return (0);
}

int main(void)
{
    t_fractal f = {0};
    f.mlx = mlx_init();
    f.win = mlx_new_window(f.mlx, WIDTH, HEIGHT, "Julia Set Threaded");
    f.img.img = mlx_new_image(f.mlx, WIDTH, HEIGHT);
    f.img.addr = mlx_get_data_addr(f.img.img, &f.img.bpp, &f.img.line_len, &f.img.endian);
    f.zoom = 1.0; f.julia_x = -0.7; f.julia_y = 0.27015;
    render(&f);
    mlx_mouse_hook(f.win, mouse_hook, &f);
    mlx_key_hook(f.win, key_hook, &f);
    mlx_loop(f.mlx);
}
