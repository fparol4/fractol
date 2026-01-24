/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_handler.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fcardozo <fcardozo@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 04:26:27 by fcardozo          #+#    #+#             */
/*   Updated: 2026/01/24 04:26:30 by fcardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractol.h"

void	ft_handle_help(void)
{
	ft_putstr_fd("Usage: ./fractol mandelbrot\n", 1);
	ft_putstr_fd("Usage: ./fractol julia <r> <i>\n\n", 1);
	ft_putstr_fd("Valid Julia Options:\n", 1);
	ft_putstr_fd(" Rabbit:    -0.123  0.745\n", 1);
	ft_putstr_fd(" Seahorse:  -0.75   0.11\n", 1);
	ft_putstr_fd(" Dendrite:   0.0    1.0\n", 1);
	ft_putstr_fd(" Sparkle:   -0.4    0.6\n", 1);
	ft_putstr_fd(" Golden:    -0.618  0.5\n", 1);
	exit(1);
}

int	ft_handle_close(t_fractal *f)
{
	if (!f)
		exit(0);
	if (f->img.img && f->mlx)
		mlx_destroy_image(f->mlx, f->img.img);
	if (f->win && f->mlx)
		mlx_destroy_window(f->mlx, f->win);
	if (f->mlx)
	{
		mlx_destroy_display(f->mlx);
		free(f->mlx);
	}
	exit(0);
}

int	ft_handle_keypress(int key, t_fractal *f)
{
	double	move;

	move = 0.1 / f->zoom;
	if (key == K_ESC)
		ft_handle_close(f);
	else if (key == K_UP)
		f->shift_y -= move;
	else if (key == K_DOWN)
		f->shift_y += move;
	else if (key == K_LEFT)
		f->shift_x -= move;
	else if (key == K_RIGHT)
		f->shift_x += move;
	else if (key == K_ZERO)
	{
		f->zoom = W_START_ZOOM;
		f->shift_x = W_START_SHIFT_X;
		f->shift_y = W_START_SHIFT_Y;
	}
	else
		return (0);
	ft_render(f);
	return (0);
}

int	ft_handle_scroll(int key, int x, int y, t_fractal *f)
{
	double	m_re;
	double	m_im;

	m_re = ft_ratio(x, W_WIDTH, f->zoom) + f->shift_x;
	m_im = ft_ratio(y, W_HEIGHT, f->zoom) + f->shift_y;
	if (key == K_SCROLL_UP)
		f->zoom *= 1.1;
	else if (key == K_SCROLL_DOWN)
		f->zoom *= 0.9;
	f->shift_x = m_re - ft_ratio(x, W_WIDTH, f->zoom);
	f->shift_y = m_im - ft_ratio(y, W_HEIGHT, f->zoom);
	ft_render(f);
	return (0);
}
