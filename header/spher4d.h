/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   spher4d.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 08:56:38 by abegou            #+#    #+#             */
/*   Updated: 2026/12/07 17:09:39 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SPHER4D_H
# define SPHER4D_H

// libs

# include "../libft/libft.h"
# include "../macroLibX/includes/mlx.h"
# include "hooks.h"
# include "rendering.h"
# include "vector.h"
# include <SDL2/SDL_scancode.h>
# include <fcntl.h>
# include <limits.h>                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

// macros

# define SWIDTH 1280
# define SHEIGHT 960

//# define SWIDTH 640
//# define SHEIGHT 480

# define MAPWIDTH 10
# define MAPHEIGHT 10

# define FPS_GOAL 40

# define ROT_SPEED 0.09
# define MOV_SPEED 0.15

# define RED 0xFF0000FF
# define GREEN 0x00FF00FF
# define BLUE 0x0000FFFF
# define BLACK 0x00000000

// structs

typedef struct s_file_texture
{
	int				x;
	int				y;
	mlx_image		img;
	char			*path;
}					t_file_texture;

typedef struct s_texture
{
	mlx_color		sky;
	mlx_color		floor;
	t_file_texture	no;
	t_file_texture	so;
	t_file_texture	we;
	t_file_texture	ea;
}					t_texture;

typedef struct s_map
{
	char			**map;
	int				width;
	int				height;
	int				start;

}					t_map;

typedef struct s_player
{
	char			spawn_dir;
	t_vec			*coords;
	t_vec			*dir;
	t_vec			*plane;
}					t_player;

typedef struct s_data
{
	t_texture		texture;
	t_map			map;
	t_player		player;
	char			**lines;
	mlx_context		mlx;
	mlx_window		win;
	mlx_image		img;
	bool			key_table[SDL_NUM_SCANCODES];
	int				buttons_pressed;
	int				side_hit;
}					t_data;

// main.c
void				init_data(t_data *data);

// utils.c
void				free_tab(char **tab);
void				err_exit(t_data *data, char *err_msg);
int					is_empty_line(char *line);
int					dot_count(char *line, char c);
int					get_number(char *numb);

#endif
