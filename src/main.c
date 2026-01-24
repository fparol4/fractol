/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fcardozo <fcardozo@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 04:26:51 by fcardozo          #+#    #+#             */
/*   Updated: 2026/01/24 04:26:56 by fcardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractol.h"

void	ft_handle_args(t_fractal *f, int argc, char **argv)
{
	if (argc == 2 && ft_streq(argv[1], P_MANDELBROT))
		f->mode = 0;
	else if (argc == 4 && ft_streq(argv[1], P_JULIA))
	{
		if (!ft_vatof(argv[2]) || !ft_vatof(argv[3]))
		{
			ft_putstr_fd("Invalid Arguments\n", 1);
			exit(1);
		}
		f->mode = 1;
		f->julia_r = ft_atof(argv[2]);
		f->julia_i = ft_atof(argv[3]);
	}
	else
		return (ft_handle_help());
}

void	ft_handle_mlx(t_fractal *f)
{
	f->mlx = mlx_init();
	if (!f->mlx)
		ft_handle_close(f);
	f->zoom = W_START_ZOOM;
	f->shift_x = W_START_SHIFT_X;
	f->shift_y = W_START_SHIFT_Y;
	f->win = mlx_new_window(f->mlx, W_WIDTH, W_HEIGHT, W_NAME);
	if (!f->win)
		ft_handle_close(f);
	f->img.img = mlx_new_image(f->mlx, W_WIDTH, W_HEIGHT);
	if (!f->img.img)
		ft_handle_close(f);
	f->img.addr = mlx_get_data_addr(f->img.img, &f->img.bpp, &f->img.line_len,
			&f->img.endian);
	mlx_hook(f->win, 2, 1L << 0, ft_handle_keypress, f);
	mlx_hook(f->win, 4, 1L << 2, ft_handle_scroll, f);
	mlx_hook(f->win, MLX_ON_DESTROY, 0, ft_handle_close, f);
}

int	main(int argc, char *argv[])
{
	t_fractal	f;

	ft_memset(&f, 0, sizeof(t_fractal));
	ft_handle_args(&f, argc, argv);
	ft_handle_mlx(&f);
	ft_render(&f);
	mlx_loop(f.mlx);
}
