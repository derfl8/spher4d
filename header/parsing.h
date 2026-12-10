/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 19:40:00 by abegou           #+#    #+#             */
/*   Updated: 2026/11/26 19:40:00 by abegou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "spher4d.h"
# include <fcntl.h>

// parsing/read_file.c
int		check_filename(int ac, char **av);
int		count_lines(char *path);
void	fill_lines(t_data *data, char *path, int n);
void	read_file(t_data *data, char *path);
void    parsing(t_data *data, int ac, char **av);


// parsing/parse_file.c
int		check_texture_format(char *path);
void	parse_texture(t_data *data, char **dst, char *str);
void	parse_color(t_data *data, mlx_color *dst, char *str);
void	parse_line(t_data *data, char *line);
int     parse_data(t_data *data);

// parsing/map.c
int     line_map_start(t_data *data, int i);
void    map_height(t_data *data, int i);
void    map_width(t_data *data);
void    copy_paste_map(t_data *data);


#endif
