/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_aggregator.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:12:57 by abegou            #+#    #+#             */
/*   Updated: 2026/12/10 22:51:20 by abegou           ###   ########.fr       */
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

static int	is_open(t_data *data, int y, int x)
{
	if (y == 0 || y == data->map.height - 1 || x == 0 || x == data->map.width
		- 1)
		return (1);
	if (data->map.map[y - 1][x] == ' ' || data->map.map[y + 1][x] == ' '
		|| data->map.map[y][x - 1] == ' ' || data->map.map[y][x + 1] == ' ')
		return (1);
	return (0);
}

void	check_closed(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (y < data->map.height)
	{
		x = 0;
		while (x < data->map.width)
		{
			if (data->map.map[y][x] == '0' && is_open(data, y, x))
				err_exit(data, "Map open");
			x++;
		}
		y++;
	}
}
