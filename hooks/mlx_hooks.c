/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_hooks.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:35:07 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/01 20:19:51 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/hooks.h"

void	key_down_hook(int key, void *param)
{
	t_data	*data;

	data = (t_data*)param;
	data->key_table[key] = true;
	data->buttons_pressed++;
}

void	key_up_hook(int key, void *param)
{
	t_data	*data;

	data = (t_data*)param;
	data->key_table[key] = false;
	if (data->buttons_pressed > 0)
		data->buttons_pressed--;
}

void	window_hook(int event, void *param)
{
	t_data	*data;

	data = (t_data*)param;
	if (event == 0)
	{
		printf("bye!\n");		//TODO unpolite that shit
		mlx_loop_end(data->mlx);
	}
}
