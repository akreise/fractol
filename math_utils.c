/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   math_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akreise <akreise@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/24 19:59:28 by akreise           #+#    #+#             */
/*   Updated: 2024/12/01 16:37:12 by akreise          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

double	map(double unscaled_num, double new_min, double new_max, double old_max)
{
	if (old_max == 0)
		return (new_min);
	return ((new_max - new_min) * (unscaled_num / old_max) + new_min);
}

t_comp	sum_comp(t_comp z1, t_comp z2)
{
	t_comp	res;

	res.x = z1.x + z2.x;
	res.y = z1.y + z2.y;
	return (res);
}

t_comp	sq_comp(t_comp z)
{
	t_comp	res;

	res.x = (z.x * z.x) - (z.y * z.y);
	res.y = 2 * z.x * z.y;
	return (res);
}
