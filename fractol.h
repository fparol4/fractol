/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fcardozo <fcardozo@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 04:27:05 by fcardozo          #+#    #+#             */
/*   Updated: 2026/01/24 04:29:39 by fcardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

/* LIBS (C) */
# include <complex.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

/* LIBS (EXT) */
# include "lib/libft/libft.h"
# include "lib/mlx/mlx.h"

/* PROGRAM */
# define P_MAX_ITER 300
# define P_MANDELBROT "mandelbrot"
# define P_JULIA "julia"

/* KEYS */
# define K_ZERO 48
# define K_ESC 65307
# define K_UP 65362
# define K_DOWN 65364
# define K_LEFT 65361
# define K_RIGHT 65363
# define K_SCROLL_UP 4
# define K_SCROLL_DOWN 5

/* WINDOW */
# define W_NAME "Fract'ol"
# define W_WIDTH 860
# define W_HEIGHT 640
# define W_START_ZOOM 1.0
# define W_START_SHIFT_X 0
# define W_START_SHIFT_Y 0
# define W_CENTER 2.0
# define W_SCALE 0.25

/* COLORS */
# define C_CURVE 0.5
# define C_BASE 127.5
# define C_BLACK 0x000000

/* MATH */
# define LOG2_INV 1.4426

/* MLX */
# define MLX_ON_DESTROY 17

/* STRUCTS */
typedef struct s_img
{
	void			*img;
	char			*addr;
	int				bpp;
	int				line_len;
	int				endian;
}					t_img;

typedef struct s_fractal
{
	void			*mlx;
	void			*win;
	t_img			img;
	int				mode;
	double			julia_r;
	double			julia_i;
	double			shift_x;
	double			shift_y;
	double			zoom;
}					t_fractal;

typedef struct s_color
{
	unsigned char	r;
	unsigned char	g;
	unsigned char	b;
}					t_color;

typedef struct s_fractal_complex
{
	double			zr;
	double			zi;
	double			cr;
	double			ci;
	double			zrs;
	double			zis;
}					t_fractal_complex;

typedef struct s_fractal_px
{
	int				x;
	int				y;
	double			zr;
	double			zi;
	char			*addr;
}					t_fractal_px;

/* src/fractol.c */
int					ft_color(int i, double zr, double zi);
int					ft_fractal(t_fractal *f, t_fractal_px px);

/* src/render.c */
void				ft_render(t_fractal *f);
double				ft_ratio(int z, int size, int zoom);

/* src/handler.c */
int					ft_handle_keypress(int key, t_fractal *f);
int					ft_handle_scroll(int key, int x, int y, t_fractal *f);
int					ft_handle_close(t_fractal *f);
void				ft_handle_help(void);

/* src/main.c */
void				ft_handle_args(t_fractal *f, int argc, char **argv);
void				ft_init(t_fractal *f);
#endif
