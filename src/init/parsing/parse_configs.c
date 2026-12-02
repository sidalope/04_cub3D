/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_configs.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 19:32:10 by abisiani          #+#    #+#             */
/*   Updated: 2026/12/02 23:05:11 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_line_end(char *str)
{
	int		i;

	i = 0;
	str = skip_wspace(str);
	while (str[i] && !is_whitespace(str[i]))
		i++;
	if (i == 0 || *skip_wspace(str + i))
		return (0);
	str[i] = 0;
	return (1);
}

static t_config_line	get_line_type(char *str)
{
	int		line;

	line = INVALID_LINE;
	if (str[0] == '\0' || str[0] == '\n')
		line = EMPTY_LINE;
	else if (str[0] == 'F' && is_whitespace(str[1]))
		line = F_LINE;
	else if (str[0] == 'C' && is_whitespace(str[1]))
		line = C_LINE;
	else if (!ft_strncmp(str, "NO", 2) && is_whitespace(str[2]))
		line = NO_LINE;
	else if (!ft_strncmp(str, "SO", 2) && is_whitespace(str[2]))
		line = SO_LINE;
	else if (!ft_strncmp(str, "WE", 2) && is_whitespace(str[2]))
		line = WE_LINE;
	else if (!ft_strncmp(str, "EA", 2) && is_whitespace(str[2]))
		line = EA_LINE;
	return (line);
}

static int	parse_config_str(t_game *game, char *line)
{
	t_config_line	type;

	strip_newline(line);
	line = skip_wspace(line);
	type = get_line_type(line);
	if (type == EMPTY_LINE)
		return (2);
	if ((type == F_LINE && game->config.floor_colour != -1)
		|| (type == C_LINE && game->config.ceil_colour != -1))
		exit_error(game, line, ERR_DOUBLE_CONFIG);
	if (type == F_LINE || type == C_LINE)
		return (parse_colour(game, line, type), 1);
	if (type == NO_LINE || type == SO_LINE
        || type == WE_LINE || type == EA_LINE)
	{
		if (game->config.tex[type] != 0)
			exit_error(game, line, ERR_DOUBLE_CONFIG);
		if (!check_line_end(line + 2))
			exit_error(game, line, ERR_CONFIG_UNKNOWN);
		game->config.tex[type] = ft_strdup(skip_wspace(line + 2));
		if (!game->config.tex[type])
			exit_syserror(game, NULL, ERR_MALLOC);
		return (1);
	}
	exit_error(game, line, ERR_CONFIG_UNKNOWN);
	return (0);
}

static void	parse_line(t_game *game, char *next_line, int *n_params_left)
{
	int		parseable;

	parseable = -1;
	if (*n_params_left && next_line)
	{
		parseable = parse_config_str(game, next_line);
		if (parseable == 1)
			(*n_params_left)--;
	}
}

void	parse_configs(t_game *game, int fd)
{
	int		gnl_error;
	int		n_params;

	gnl_error = 0;
	n_params = 6;
	game->config.config_buf = get_next_line(fd, &gnl_error);
	while (game->config.config_buf && !gnl_error)
	{
		parse_line(game, game->config.config_buf, &n_params);
		free(game->config.config_buf);
		game->config.config_buf = NULL;
		if (!n_params)
			break ;
		game->config.config_buf = get_next_line(fd, &gnl_error);
	}
	if (gnl_error)
		exit_syserror(game, NULL, ERR_READ);
	if (n_params)
		exit_error(game, NULL, ERR_CONFIG_MISSING);
}
