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
#include <stdio.h>

void	init_data(t_data *data)
{
	ft_bzero(data, sizeof(t_data));
}

int	main(int ac, char **av)
{
	t_data	data;

	printf("%d\n", get_number(av[1]));
	init_data(&data);
	if (check_filename(ac, av))
		err_exit(&data, "Usage: ./cub3D <map.cub>");
	read_file(&data, av[1]);
	free_tab(data.lines);
	return (0);
}
