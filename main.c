/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:16:01 by aldecour          #+#    #+#             */
/*   Updated: 2026/11/30 22:20:26 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/spher4d.h"


char	**map_setup()
{
	char	**map;

	map = ft_calloc(MAPHEIGHT, sizeof(char *));
	for (int i = 0; i < MAPHEIGHT; i++)
	{
		map[i] = ft_calloc(MAPWIDTH, sizeof(char));
		for (int j = 0; j < MAPWIDTH; j++)
		{
			if (j == MAPWIDTH - 1 || j == 0 || (j >= MAPWIDTH - 4 && i == 1))
				map[i][j] = '1';
			else if (i == 0 || i == MAPHEIGHT - 1)
				map[i][j] = '1';
			else
				map[i][j] = '0';
			printf("%c ", map[i][j]);
		}
		printf("\n");
	}
	return (map);
}

void	data_setup(t_data *data)
{
	data->map.width = MAPWIDTH;
	data->map.height = MAPHEIGHT;
	data->map.map = map_setup();
}

void	mlx_setup(t_data *data)
{
	data->mlx = mlx_init();
	mlx_window_create_info	info;
	info = (mlx_window_create_info){
		.title = "spher4d",
		.width = SWIDTH,
		.height = SHEIGHT,
	};
	data->win = mlx_new_window(data->mlx, &info);
	data->img = mlx_new_image(data->mlx, SWIDTH, SHEIGHT);
	mlx_set_fps_goal(data->mlx, FPS_GOAL);
}

int 	main(void)
{
	t_data	*data;

	data = ft_calloc(1, sizeof(*data));
	data_setup(data);
	mlx_setup(data);

	mlx_add_loop_hook(data->mlx, raycasting, (void*)data);
	mlx_on_event(data->mlx, data->win, MLX_KEYDOWN, key_down_hook, data);
	mlx_on_event(data->mlx, data->win, MLX_KEYUP, key_up_hook, data);

	mlx_loop(data->mlx);

	mlx_destroy_window(data->mlx, data->win);
	mlx_destroy_image(data->mlx, data->img);
	mlx_destroy_context(data->mlx);
	for (int i = 0; i < MAPHEIGHT; i++)
		free(data->map.map[i]);
	free(data->map.map);
	free(data);
	return (0);
}
