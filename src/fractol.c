#include "fractol.h"

int	handle_keypress(int keysym, void *param)
{
	if (keysym == 53 || keysym == 65307) // 53 = Mac Esc, 65307 = Linux Esc
		exit(0);
	return (0);
}

int	main(void)
{
	void	*mlx;
	void	*win;

	mlx = mlx_init();
	if (!mlx)
		return (1);
	win = mlx_new_window(mlx, 600, 300, "MLX Test");
	if (!win)
		return (1);
	mlx_key_hook(win, handle_keypress, NULL);
	mlx_loop(mlx);
	return (0);
}
