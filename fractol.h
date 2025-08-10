/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akreise <akreise@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/24 17:29:53 by akreise           #+#    #+#             */
/*   Updated: 2024/12/02 16:00:16 by akreise          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include "mlx/minilibx-linux/mlx.h"
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <float.h>

# define WIDTH	800
# define HEIGHT	800
# define BLACK	0x000000
# define WHITE	0xFFFFFF
# define COLOR_P	0xFFB6C1
# define COLOR_M	0x98FB98
# define COLOR_B	0xADD8E6
# define COLOR_L	0xE6E6FA
# define COLOR_W 0xF5DEB3
# define COLOR_R 0xDCAE96
# define KEYPRESS	02
# define BUTTONPRESS	04
# define DESTROYNOTIFY	17
# define MOTIONNOTIFY	06
# define XK_ESCAPE	0xff1b
# define XK_LEFT	0xff51
# define XK_RIGHT	0xff53
# define XK_UP	0xff52
# define XK_DOWN	0xff54
# define XK_PLUS	61
# define XK_MINUS	45
# define ZOOMIN	4
# define ZOOMOUT	5

typedef struct s_comp
{
	double	x;
	double	y;
}			t_comp;

typedef struct s_img
{
	void	*img;
	char	*pixel;
	int		bpp;
	int		endian;
	int		line_len;
}			t_img;

typedef struct s_f
{
	char	*name;
	void	*mlx_con;
	void	*mlx_win;
	t_img	img;
	double	esc_value;
	int		itr_def;
	double	shift_x;
	double	shift_y;
	double	zoom;
	double	julia_x;
	double	julia_y;
}			t_f;

int		ft_strcmp(char *s1, char *s2);
double	atoif(char *s);
void	error(void);
void	f_init(t_f *f);
double	map(double unscaled_num, double new_min,
			double new_max, double old_max);
t_comp	sum_comp(t_comp z1, t_comp z2);
t_comp	sq_comp(t_comp z);
void	f_render(t_f *f);
int		key_handler(int keysym, t_f *f);
int		close_handler(t_f *f);
int		mouse_handler(int button, int x, int y, t_f *f);
int		track_julia(int x, int y, t_f *f);

#endif
