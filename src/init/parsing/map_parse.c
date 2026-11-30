/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 19:31:53 by abisiani          #+#    #+#             */
/*   Updated: 2026/11/30 17:23:41 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	save_map(t_game *game)
{
	int		i;
	t_list	*tmp;

	i = 0;
	tmp = game->config.map_lines;
	game->config.map = ft_calloc(game->config.map_h + 1, sizeof(char *));
	if (!game->config.map)
		exit_syserror(game, "parse_map: save_map", ERR_MALLOC);
	while (tmp)
	{
		game->config.map[i] = calloc(ft_strlen(tmp->content) + 1, 1);
		if (!game->config.map[i])
			exit_syserror(game, "parse_map: save_map", ERR_MALLOC);
		ft_memset(game->config.map[i], ' ', game->config.map_w);
		ft_memcpy(game->config.map[i], tmp->content, ft_strlen(tmp->content));
		tmp = tmp->next;
		i++;
	}
}

static void	read_map(t_game *game, char *map_line, int fd)
{
	int		gnl_err;
	t_list	*node;

	gnl_err = 0;
	while (map_line)
	{
		strip_newline(map_line);
		if (!*map_line)
			break ;		
		if (ft_strlen(map_line) > game->config.map_w)
			game->config.map_w = ft_strlen(map_line);
		node = ft_lstnew(map_line);
		if (!node)
		{
			free(map_line);
			exit_syserror(game, "read_map: ft_lstnew()", ERR_MALLOC);
		}
		ft_lstadd_back(&game->config.map_lines, node);
		game->config.map_h += 1;
		map_line = get_next_line(fd, &gnl_err);
	}
	if (gnl_err)
		exit_syserror(game, "read_map: get_next_line()", ERR_MALLOC);
}

void	parse_map(t_game *game, int fd)
{
	int		gnl_error;
	char	*map_line;
	
	gnl_error = 0;
	map_line = get_next_line(fd, &gnl_error);
	while (!gnl_error && map_line && *map_line == '\n')
	{
		free(map_line);
		map_line = get_next_line(fd, &gnl_error);
	}
	if (gnl_error)
		exit_syserror(game, "parse_map: get_next_line()", ERR_MALLOC);
	else if (!map_line)
		exit_error(game, "parse_map: No map specified", ERR_INVALID_CUB);

	read_map(game, map_line, fd);
	save_map(game);
	ft_lstclear(&game->config.map_lines, free);
	game->config.map_lines = NULL;

	validate_map(game);
	
	debug_print_configs(game);
}
