/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 18:43:03 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/09 21:41:16 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/rendering.h"

t_dda_data	dda_init(t_intmap map, t_vec delta, t_vec ray_dir, t_vec p_coords)
{
	t_dda_data		data;

	if (ray_dir.x < 0)
	{
		data.step.x = -1;
		data.side_dist.x = (p_coords.x - map.x) * delta.x;
	}
	else
	{
		data.step.x = 1;
		data.side_dist.x = (map.x + 1.0 - p_coords.x) * delta.x;
	}
	if (ray_dir.y < 0)
	{
		data.step.y = -1;
		data.side_dist.y = (p_coords.y - map.y) * delta.y;
	}
	else
	{
		data.step.y = 1;
		data.side_dist.y = (map.y + 1.0 - p_coords.y) * delta.y;
	}
	return (data);
}

void	set_side_hit(t_data *data, t_dda_data *dda, bool is_ns)
{
	if (is_ns)
	{
		data->side_hit = SIDE_N;
		if (dda->step.x < 0)
			data->side_hit = SIDE_S;
	}
	else
	{
		data->side_hit = SIDE_E;
		if (dda->step.y < 0)
			data->side_hit = SIDE_W;
	}
}

double	dda_algo(t_dda_data dda, t_vec delta_dist, t_intmap imap, t_data *data)
{
	bool	is_hit;

	is_hit = false;
	while (!is_hit)
	{
		if (dda.side_dist.x < dda.side_dist.y)
		{
			dda.side_dist.x += delta_dist.x;
			imap.x += dda.step.x;
			set_side_hit(data, &dda, true);
		}
		else
		{
			dda.side_dist.y += delta_dist.y;
			imap.y += dda.step.y;
			set_side_hit(data, &dda, false);
		}
		if (data->map.map[imap.x][imap.y] == '1')
			is_hit = true;
	}
	if (data->side_hit == SIDE_N || data->side_hit == SIDE_S)
		return (dda.side_dist.x - delta_dist.x);
	return (dda.side_dist.y - delta_dist.y);
}

//	at delta_dist assignation:
//	simplification from:
//	deltaDist = sqrt(1 + (rayDir * rayDir) / (rayDir * rayDir))
double	dda_start(t_data *data, t_vec ray_dir)
{
	t_intmap	imap;
	t_vec		delta_dist;
	t_dda_data	dda;
	double		wall_dist;

	imap.x = (int)data->player.coords->x;
	imap.y = (int)data->player.coords->y;
	delta_dist.x = 1e30;
	if (ray_dir.x != 0)
		delta_dist.x = fabs(1 / ray_dir.x);
	delta_dist.y = 1e30;
	if (ray_dir.y != 0)
		delta_dist.y = fabs(1 / ray_dir.y);
	dda = dda_init(imap, delta_dist, ray_dir, *data->player.coords);
	wall_dist = dda_algo(dda, delta_dist, imap, data);
	return (wall_dist);
}
