
#include "fractol.h"
#define MAX_ITER 200

void ft_putpixel_img(t_img *img, int x, int y, int color)
{
    char *pixel_addr;

    if ((x >= 0 && x < WIDTH) && (y >= 0 && y < HEIGHT))
    {
        pixel_addr = img->addr + (y * img->line_len + x * (img->bpp / 8));
        *(unsigned int*)pixel_addr = color;
    }
}

int ft_pixel_iter(double cr, double ci, int max_i)
{
    int i = 0;
    double zr = 0, zrs = 0;
    double zi = 0, zis = 0;

    while (zrs + zis <= 4.0 && (i < max_i))
    {
        zi = (2.0 * zr * zi) + ci;
        zr = zrs - zis + cr;
        zrs = zr * zr;
        zis = zi * zi;
        ++i;
    }
    return (i);
}

int ft_get_trigonometric_color(int i, int max_i)
{
   if (i == max_i)
       return (C_BLACK);

   double t = (double) i / 10;
   int r = (int)(127.5 * (1.0 + sin(t)));
   int g = (int)(127.5 * (1.0 + sin(t + 1)));
   int b = (int)(127.5 * (1.0 + sin(t + 1)));
   return  (r << 16 | g << 8 | b);
}

int ft_get_bitwise_color(int i, int max_i)
{
   if (i == max_i)
       return (C_BLACK);

   return  (i << 21) ^  (i << 10)  ^ (i * 255);
}

int get_color(int iter) {
    if (iter == MAX_ITER) return 0x000000;
    double t = (double)iter / MAX_ITER;
    int r = (int)(9 * (1 - t) * t * t * t * 255);
    int g = (int)(15 * (1 - t) * (1 - t) * t * t * 255);
    int b = (int)(8.5 * (1 - t) * (1 - t) * (1 - t) * t * 255);
    return (r << 16 | g << 8 | b);
}

void render(t_img *img, int max_i)
{
    int x = 0, y = 0, px_iter = 0;
    double cr = 0, ci = 0;

    while (y < HEIGHT)
    {
        ci = (y - HEIGHT / 2.0) * (4.0 / HEIGHT);
        x = 0;
        while (x < WIDTH)
        {
            cr = (x - WIDTH / 1.5) * (4.0 / WIDTH);
            px_iter = ft_pixel_iter(cr, ci, max_i);
            px_iter = ft_get_bitwise_color(px_iter, max_i);
            ft_putpixel_img(img, x, y, get_color(px_iter));
            ++x;
        }
        ++y;
    }
}
