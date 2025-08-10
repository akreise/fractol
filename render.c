/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akreise <akreise@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/24 19:50:09 by akreise           #+#    #+#             */
/*   Updated: 2024/12/02 14:42:30 by akreise          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	my_pixel_put(int x, int y, t_img *img, int color)
{
	int	offset;

	offset = (y * img->line_len) + (x * (img->bpp / 8));
	*(unsigned int *)(img->pixel + offset) = color;
}

static void	mandel_vs_julia(t_comp *z, t_comp *c, t_f *f)
{
	if (!ft_strcmp(f->name, "julia"))
	{
		c->x = f->julia_x;
		c->y = f->julia_y;
	}
	else
	{
		c->x = z->x;
		c->y = z->y;
	}
}

static void	handle_pixel(int x, int y, t_f *f)
{
	t_comp	z;
	t_comp	c;
	int		i;
	int		color;

	i = 0;
	z.x = (map(x, -2, 2, WIDTH) * f->zoom) + f->shift_x;
	z.y = (map(y, 2, -2, HEIGHT) * f->zoom) + f->shift_y;
	mandel_vs_julia(&z, &c, f);
	while (i < f->itr_def)
	{
		z = sum_comp(sq_comp(z), c);
		if ((z.x * z.x) + (z.y * z.y) > f->esc_value)
		{
			color = map(i, COLOR_B, COLOR_P, f->itr_def);
			my_pixel_put(x, y, &f->img, color);
			return ;
		}
		i++;
	}
	my_pixel_put(x, y, &f->img, BLACK);
}

void	f_render(t_f *f)
{
	int	x;
	int	y;

	y = -1;
	while (++y < HEIGHT)
	{
		x = -1;
		while (++x < WIDTH)
			handle_pixel(x, y, f);
	}
	mlx_put_image_to_window(f->mlx_con, f->mlx_win, f->img.img, 0, 0);
}
