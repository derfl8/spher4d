/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_agregator.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:12:57 by abegou            #+#    #+#             */
/*   Updated: 2026/12/10 19:20:44 by abegou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/parsing.h"

void	map_char_check(t_data *data)
{
	int x;
	int y;

	y = 0;
	while (y < data->map.height)
	{
		x = 0;
		while (x < data->map.width)
		{
			if (!ft_strchr("01NSEW ", data->map.map[y][x]))
				err_exit(data, "Wrong character in map");
			x++;
		}
		y++;
	}
}