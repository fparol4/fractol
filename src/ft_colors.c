/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_colors.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fcardozo <fcardozo@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 04:26:13 by fcardozo          #+#    #+#             */
/*   Updated: 2026/01/24 04:26:13 by fcardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractol.h"

int	ft_color(int i, double zr, double zi)
{
	double	i_smooth;
	double	z_mag_sq;
	t_color	color;

	if (i == P_MAX_ITER)
		return (C_BLACK);
	z_mag_sq = zr * zr + zi * zi;
	i_smooth = i - log(log(z_mag_sq) * 2.0) * LOG2_INV;
	color.r = (unsigned char)(sin(C_CURVE * i_smooth + 0.0) * C_BASE + C_BASE);
	color.g = (unsigned char)(sin(C_CURVE * i_smooth + 2.0) * C_BASE + C_BASE);
	color.b = (unsigned char)(sin(C_CURVE * i_smooth + 64.0) * C_BASE + C_BASE);
	return (color.r << 16 | color.g << 8 | color.b);
}
