/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_hooks.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:35:07 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/01 17:59:59 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/hooks.h"

void	key_down_hook(int key, void *param)
{
	t_data	*data;

	data = (t_data*)param;
	data->key_table[key] = true;
	data->is_button_pressed = true;
}

void	key_up_hook(int key, void *param)
{
	t_data	*data;

	data = (t_data*)param;
	data->key_table[key] = false;
	data->is_button_pressed = false;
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
