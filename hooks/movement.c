/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
<<<<<<< HEAD
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 20:46:26 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/12 20:57:52 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/hooks.h"

static t_intmap	check_side_dir(t_data *data, t_direction direction, t_vec *dir)
{
	t_intmap	new_pos;

	if (direction == DIR_LEFT)
	{
		new_pos.x = (int)(data->player.coords->x - dir->x * (MOV_SPEED + 0.2));
		new_pos.y = (int)(data->player.coords->y - dir->y * (MOV_SPEED + 0.2));
	}
	else
	{
		new_pos.x = (int)(data->player.coords->x + dir->x * (MOV_SPEED + 0.2));
		new_pos.y = (int)(data->player.coords->y + dir->y * (MOV_SPEED + 0.2));
	}
	return (new_pos);
}

static t_intmap	pick_direction(t_data *data, t_direction direction, t_vec *dir)
{
	t_intmap	new_pos;

	if (direction == DIR_FORWARD)
	{
		new_pos.x = (int)(data->player.coords->x + dir->x * (MOV_SPEED + 0.3));
		new_pos.y = (int)(data->player.coords->y + dir->y * (MOV_SPEED + 0.3));
	}
	else if (direction == DIR_BACKWARD)
	{
		new_pos.x = (int)(data->player.coords->x - dir->x * (MOV_SPEED + 0.3));
		new_pos.y = (int)(data->player.coords->y - dir->y * (MOV_SPEED + 0.3));
	}
	else
		new_pos = pick_side_dir(data, direction, data->player.plane);
	return (new_pos);
}

static void	move_side_dir(t_data *data, t_direction direction, t_intmap *new)
{
	if (direction == DIR_LEFT)
	{
		if (data->map.map[new->x][new->y] != '1')
			data->player.coords->x -= data->player.plane->x * MOV_SPEED;
		if (data->map.map[new->x][new->y] != '1')
			data->player.coords->y -= data->player.plane->y * MOV_SPEED;
	}
	else if (direction == DIR_RIGHT)
	{
		if (data->map.map[new->x][new->y] != '1')
			data->player.coords->x += data->player.plane->x * MOV_SPEED;
		if (data->map.map[new->x][new->y] != '1')
			data->player.coords->y += data->player.plane->y * MOV_SPEED;
	}
}

void	move_player(t_data *data, t_direction direction)
{
	t_intmap	new;
	t_intmap	current;

	new = pick_direction(data, direction, data->player.dir);
	current.x = (int) data->player.coords->x;
	current.y = (int) data->player.coords->y;
	if (direction == DIR_FORWARD)
	{
		if (data->map.map[new.x][new.y] != '1')
			data->player.coords->x += data->player.dir->x * MOV_SPEED;
		if (data->map.map[new.x][new.y] != '1')
			data->player.coords->y += data->player.dir->y * MOV_SPEED;
	}
	else if (direction == DIR_BACKWARD)
	{
		if (data->map.map[new.x][new.y] != '1')
			data->player.coords->x -= data->player.dir->x * MOV_SPEED;
		if (data->map.map[new.x][new.y] != '1')
			data->player.coords->y -= data->player.dir->y * MOV_SPEED;
	}
	else
		move_side_dir(data, direction, &new);
}
