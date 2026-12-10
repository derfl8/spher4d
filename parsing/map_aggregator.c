/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_aggregator.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:12:57 by abegou            #+#    #+#             */
/*   Updated: 2026/12/10 21:08:09 by abegou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/parsing.h"

static void	set_player(t_data *data, int y, int x)
{
	if (data->player.coords)
		err_exit(data, "Multiple players");
	data->player.spawn_dir = data->map.map[y][x];
	data->player.coords = vec_init(y + 0.5, x + 0.5);
	if (!data->player.coords)
		err_exit(data, "Malloc failed");
	data->map.map[y][x] = '0';
}

void	map_char_check(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (y < data->map.height)
	{
		x = 0;
		while (x < data->map.width)
		{
			if (!ft_strchr("01NSEW ", data->map.map[y][x]))
				err_exit(data, "Wrong character in map");
			if (ft_strchr("NSEW", data->map.map[y][x]))
				set_player(data, y, x);
			x++;
		}
		y++;
	}
	if (!data->player.coords)
		err_exit(data, "No player");
}

