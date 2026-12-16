/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:26:38 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/16 19:00:23 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDERING_H
# define RENDERING_H

# include "spher4d.h"
# include "vector.h"
# include <stdbool.h>

//macros
# define SIDE_N 0
# define SIDE_S 1
# define SIDE_E 2
# define SIDE_W 3

struct	s_data;
struct	s_map;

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

typedef struct s_render_data
{
	double		wall_dist;
	t_vec		ray_dir;
	mlx_color	color[SHEIGHT];
	int			line_height;
}				t_render_data;

mlx_color		get_pixel(struct s_data *data, int tex_x, double tex_pos);
void			raycasting(void *arg);
//perform dda
double			dda_start(struct s_data *data, t_vec ray_dir);

void			hook_handler(struct s_data *data);

#endif
