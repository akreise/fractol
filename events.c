/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akreise <akreise@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/25 21:12:32 by akreise           #+#    #+#             */
/*   Updated: 2024/12/01 17:17:59 by akreise          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	close_handler(t_f *f)
{
	mlx_destroy_image(f->mlx_con, f->img.img);
	mlx_destroy_window(f->mlx_con, f->mlx_win);
	mlx_destroy_display(f->mlx_con);
	free(f->mlx_con);
	exit(0);
}

int	key_handler(int keysym, t_f *f)
{
	if (keysym == XK_ESCAPE)
		close_handler(f);
	if (keysym == XK_LEFT)
		f->shift_x -= (0.5 * f->zoom);
	else if (keysym == XK_RIGHT)
		f->shift_x += (0.5 * f->zoom);
	else if (keysym == XK_UP)
		f->shift_y += (0.5 * f->zoom);
	else if (keysym == XK_DOWN)
		f->shift_y -= (0.5 * f->zoom);
	else if (keysym == XK_PLUS)
		f->itr_def += 10;
	else if (keysym == XK_MINUS)
		f->itr_def -= 10;
	f_render(f);
	return (0);
}

int	mouse_handler(int button, int x, int y, t_f *f)
{
	(void)x;
	(void)y;
	if (button == ZOOMIN)
		f->zoom *= 0.95;
	else if (button == ZOOMOUT)
		f->zoom *= 1.05;
	f_render(f);
	return (0);
}
