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
void	parsing(t_data *data, int ac, char **av);

// parsing/parse_file.c
int		parse_data(t_data *data);

// parsing/map.c
int		line_map_start(t_data *data, int i);
void	map_height(t_data *data, int i);
void	map_width(t_data *data);
void	copy_paste_map(t_data *data);

// parsing/map_agregator.c
void	map_char_check(t_data *data);
void	check_closed(t_data *data);

#endif
