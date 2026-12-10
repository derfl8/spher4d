/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:26:38 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/10 20:04:56 by abegou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDERING_H
# define RENDERING_H

# include "spher4d.h"
# include "vector.h"
# include <stdbool.h>

# define SIDE_NS 0
# define SIDE_EW 1

struct s_data;
struct s_map;

typedef struct s_intmap
{
	int			x;
	int			y;
}				t_intmap;

typedef struct s_dda_data
{
	t_intmap	step;
	t_vec		side_dist;
}				t_dda_data;

void			raycasting(void *arg);
//perform dda
double			dda_start(struct s_data *data, t_vec ray_dir);
void			hook_handler(struct s_data *data);

#endif
