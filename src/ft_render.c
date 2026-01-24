#include "../fractol.h"

/* @TODO: REMOVE */
void ft_printpos(t_fractal *f)
{
    printf("POS: [%.10f, %.10f] | Zoom: x%.2f", f->shift_x, f->shift_y, f->zoom);
    fflush(stdout);
}

double ft_ratio(int z, int size, int zoom)
{
    return ((double)z - (size / W_CENTER)) / (W_SCALE * size * zoom);
}

void ft_render(t_fractal *f)
{
    int step;
    t_fractal_px px;

    px.y = 0;
    step = f->img.bpp >> 3;
    while (px.y < W_HEIGHT)
    {
        px.zi = ft_ratio(px.y, W_HEIGHT, f->zoom) + f->shift_y;
        px.addr = f->img.addr + (px.y * f->img.line_len);
        px.x = 0;
        while (px.x < W_WIDTH)
        {
            px.zr = ft_ratio(px.x, W_WIDTH, f->zoom) + f->shift_x;
            *(unsigned int*)px.addr = ft_fractal(f, px);
            px.addr += step;
            px.x++;
        }
        px.y++;
    }
    // ft_printpos(f);
    mlx_put_image_to_window(f->mlx, f->win, f->img.img, 0, 0);
}
