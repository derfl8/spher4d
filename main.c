/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 19:40:00 by abegou           #+#    #+#             */
/*   Updated: 2026/11/26 19:40:00 by abegou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/parsing.h"
#include "header/spher4d.h"

void	debug(t_data *data)
{
	printf("NO: [%s]\n", data->texture.no.path);
	printf("SO: [%s]\n", data->texture.so.path);
	printf("WE: [%s]\n", data->texture.we.path);
	printf("EA: [%s]\n", data->texture.ea.path);
	printf("F: %08x\n", data->texture.floor.rgba);
	printf("C: %08x\n", data->texture.sky.rgba);
	printf("map start: %d -> [%s]\n", data->map.start,
		data->lines[data->map.start]);
	printf("map height: %d\n", data->map.height);
}

void	cleanup(t_data *data)
{
	free(data->texture.no.path);
	free(data->texture.so.path);
	free(data->texture.we.path);
	free(data->texture.ea.path);
	free_tab(data->lines);
	free_tab(data->map.map);
}

int	main(int ac, char **av)
{
	t_data	data;

	ft_bzero(&data, sizeof(t_data));
	parsing(&data, ac, av);
	debug(&data);
	cleanup(&data);
	return (0);
}
