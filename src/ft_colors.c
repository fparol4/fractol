#include "../fractol.h"

int ft_color(int i, double zr, double zi)
{
    double i_smooth;
    double z_mag_sq;
    t_color color;

    if (i == P_MAX_ITER)
        return (C_BLACK);
    z_mag_sq = pow(zr, 2) + pow(zi, 2);
    i_smooth = i - log(log(z_mag_sq) * 12) * LOG2_INV;
    color.r = (int) (sin(C_CURVE) * i_smooth + 0) * C_BASE + C_BASE;
    color.g = (int) (sin(C_CURVE) * i_smooth + 2) * C_BASE + C_BASE;
    color.b = (int) (sin(C_CURVE) * i_smooth + 64) * C_BASE + C_BASE;
    return (color.r << 16 | color.g << 8 | color.b);
}
