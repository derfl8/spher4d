/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:16:01 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/09 21:45:32 by aldecour         ###   ########.fr       */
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

t_data	*data_setup(t_data *data)
{
	data->map.width = MAPWIDTH;
	data->map.height = MAPHEIGHT;
	data->map.map = map_setup();
	data->player.coords = vec_init(5.0, 5.0);
	data->player.dir = vec_init(-1, 0);
	data->player.plane = vec_init(0, 0.66);
	if (!data->player.coords || !data->player.dir || !data->player.plane)
		return (NULL);
	data->texture.sky.rgba = BLUE;
	data->texture.floor.rgba = GREEN;
	data->texture.floor.g /= 2;
	data->texture.no.path = "anomalocaris.png";	//test init
	data->texture.so.path = "opabinia.jpg";	//test init
	data->texture.ea.path = "ammonite.jpg";	//test init
	data->texture.we.path = "trilobite.jpg";	//test init
	return (data);
}

void	free_data(t_data *data)
{
	mlx_destroy_window(data->mlx, data->win);
	mlx_destroy_image(data->mlx, data->img);
	mlx_destroy_image(data->mlx, data->texture.no.img);
	mlx_destroy_image(data->mlx, data->texture.so.img);
	mlx_destroy_image(data->mlx, data->texture.ea.img);
	mlx_destroy_image(data->mlx, data->texture.we.img);
	mlx_destroy_context(data->mlx);
	for (int i = 0; i < MAPHEIGHT; i++)
		free(data->map.map[i]);
	free(data->player.coords);
	free(data->player.dir);
	free(data->player.plane);
	free(data->map.map);
	free(data);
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
	data->texture.no.img = mlx_new_image_from_file(data->mlx, data->texture.no.path, &data->texture.no.x, &data->texture.no.y);
	data->texture.so.img = mlx_new_image_from_file(data->mlx, data->texture.so.path, &data->texture.so.x, &data->texture.so.y);
	data->texture.ea.img = mlx_new_image_from_file(data->mlx, data->texture.ea.path, &data->texture.ea.x, &data->texture.ea.y);
	data->texture.we.img = mlx_new_image_from_file(data->mlx, data->texture.we.path, &data->texture.we.x, &data->texture.we.y);
	mlx_set_fps_goal(data->mlx, FPS_GOAL);
}

int 	main(void)
{
	t_data	*data;

	data = ft_calloc(1, sizeof(*data));
	data = data_setup(data);
	if (!data)
		return (1);
	mlx_setup(data);

	mlx_add_loop_hook(data->mlx, raycasting, (void*)data);
	mlx_on_event(data->mlx, data->win, MLX_KEYDOWN, key_down_hook, data);
	mlx_on_event(data->mlx, data->win, MLX_KEYUP, key_up_hook, data);
	mlx_on_event(data->mlx, data->win, MLX_WINDOW_EVENT, window_hook, data);

	mlx_loop(data->mlx);

	free_data(data);
	return (0);
}
