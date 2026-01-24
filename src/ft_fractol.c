/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fractol.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fcardozo <fcardozo@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 04:26:21 by fcardozo          #+#    #+#             */
/*   Updated: 2026/01/24 04:26:25 by fcardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractol.h"

static void	ft_mandelbrot(t_fractal_complex *fc, double nx, double ny)
{
	fc->zr = 0;
	fc->zi = 0;
	fc->cr = nx;
	fc->ci = ny;
}

static void	ft_julia(t_fractal *f, t_fractal_complex *fc, double nx, double ny)
{
	fc->zr = nx;
	fc->zi = ny;
	fc->cr = f->julia_r;
	fc->ci = f->julia_i;
}

int	ft_fractal(t_fractal *f, t_fractal_px px)
{
	int					i;
	t_fractal_complex	fc;

	if (f->mode == 0)
		ft_mandelbrot(&fc, px.zr, -px.zi);
	else
		ft_julia(f, &fc, px.zr, -px.zi);
	i = 0;
	fc.zrs = fc.zr * fc.zr;
	fc.zis = fc.zi * fc.zi;
	while (fc.zrs + fc.zis <= 4.0 && i < P_MAX_ITER)
	{
		fc.zi = 2.0 * fc.zr * fc.zi + fc.ci;
		fc.zr = fc.zrs - fc.zis + fc.cr;
		fc.zrs = fc.zr * fc.zr;
		fc.zis = fc.zi * fc.zi;
		i++;
	}
	return (ft_color(i, fc.zr, fc.zi));
}
