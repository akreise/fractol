/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akreise <akreise@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/24 18:14:03 by akreise           #+#    #+#             */
/*   Updated: 2024/12/02 14:42:01 by akreise          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	data_init(t_f *f)
{
	f->esc_value = 4;
	f->itr_def = 42;
	f->shift_x = 0.0;
	f->shift_y = 0.0;
	f->zoom = 1.0;
}

static void	events_init(t_f *f)
{
	mlx_hook(f->mlx_win, KEYPRESS, (1l << 0), key_handler, f);
	mlx_hook(f->mlx_win, BUTTONPRESS, (1l << 2), mouse_handler, f);
	mlx_hook(f->mlx_win, DESTROYNOTIFY, (1l << 17), close_handler, f);
}

void	f_init(t_f *f)
{
	f->mlx_con = mlx_init();
	if (!f->mlx_con)
		error();
	f->mlx_win = mlx_new_window(f->mlx_con, WIDTH, HEIGHT, f->name);
	if (!f->mlx_win)
	{
		mlx_destroy_display(f->mlx_con);
		free(f->mlx_con);
		error();
	}
	f->img.img = mlx_new_image(f->mlx_con, WIDTH, HEIGHT);
	if (!f->img.img)
	{
		mlx_destroy_window(f->mlx_con, f->mlx_win);
		mlx_destroy_display(f->mlx_con);
		free(f->mlx_con);
		error();
	}
	f->img.pixel = mlx_get_data_addr(f->img.img, &f->img.bpp,
			&f->img.line_len, &f->img.endian);
	events_init(f);
	data_init(f);
}
