#include "fractol.h"
#include "mandelbrot.c"

int	handle_keypress(int keysym, void *param)
{
	if (keysym == K_ESC)
		exit(0);
	return (0);
}

int	main(void)
{
	void	*mlx;
	void	*win;
	t_img   img;

	mlx = mlx_init();
	if (!mlx)
		return (1);

	win = mlx_new_window(mlx, WIDTH, HEIGHT, NAME);
	if (!win)
		return (1);

	img.img = mlx_new_image(mlx, WIDTH, HEIGHT);
	img.addr = mlx_get_data_addr(img.img, &img.bpp, &img.line_len, &img.endian);
	render(&img, MAX_ITER);

	mlx_put_image_to_window(mlx, win, img.img, 0, 0);
	mlx_loop(mlx);
	return (0);
}
