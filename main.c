/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akreise <akreise@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/24 19:19:54 by akreise           #+#    #+#             */
/*   Updated: 2024/12/02 16:07:30 by akreise          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	makef(t_f *f)
{
	f_init(f);
	f_render(f);
	mlx_loop(f->mlx_con);
}

static void	try(int ac, char **av)
{
	if (ac == 1)
		write(1, "Try - julia or mandelbrot\n", 26);
	else if (ac != 2 && !ft_strcmp(av[1], "mandelbrot"))
		write(1, "Try - mandelbrot with no arguments\n", 35);
	else if (ac != 4 && !ft_strcmp(av[1], "julia"))
		write(1, "Try - julia and 2 valid numbers\n", 32);
}

static void	check(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
		{
			if (str[i] == '.' || str[i] == ',')
				i++;
			else
				error();
		}
		i++;
	}
}

int	main(int ac, char **av)
{
	t_f	f;

	if (ac == 2 && !ft_strcmp(av[1], "mandelbrot"))
	{
		f.name = av[1];
		makef(&f);
	}
	else if (ac == 4 && !ft_strcmp(av[1], "julia"))
	{
		check(av[2]);
		check(av[3]);
		f.name = av[1];
		f.julia_x = atoif(av[2]);
		f.julia_y = atoif(av[3]);
		if (f.julia_x > DBL_MAX || f.julia_x < -DBL_MAX)
			error();
		if (f.julia_y > DBL_MAX || f.julia_y < -DBL_MAX)
			error();
		makef(&f);
	}
	else
	{
		try(ac, av);
		error();
	}
}
