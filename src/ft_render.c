/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_render.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fcardozo <fcardozo@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 04:26:34 by fcardozo          #+#    #+#             */
/*   Updated: 2026/01/24 04:27:54 by fcardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractol.h"

double	ft_ratio(int z, int size, int zoom)
{
	return (((double)z - (size / W_CENTER)) / (W_SCALE * size * zoom));
}

void	ft_render(t_fractal *f)
{
	int				step;
	t_fractal_px	px;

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
			*(unsigned int *)px.addr = ft_fractal(f, px);
			px.addr += step;
			px.x++;
		}
		px.y++;
	}
	mlx_put_image_to_window(f->mlx, f->win, f->img.img, 0, 0);
}
