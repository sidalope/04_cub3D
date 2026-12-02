/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 15:30:10 by abisiani          #+#    #+#             */
/*   Updated: 2026/12/02 10:08:32 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
val chars used
val number of players
val wall integrity
*/

/* Check that no player or floor tiles are touching empty space */
static void	validate_map_walls(t_game *game, char** map)
{
	size_t	i;
	size_t	ii;

	ii = 0;
	i = -1;
	while (map[++i])
	{
		while (map[i][ii])
		{
			if (i == 0 || ii == 0 || !map[i + 1] || !map[i][ii + 1])
			{
				if (map[i][ii] != ' ' && map[i][ii] != '1')
					exit_error(game, map[i], ERR_INVALID_CUB);
			}
			else if (map[i][ii] == '0' || map[i][ii] == 'N'
				|| map[i][ii] == 'S' || map[i][ii] == 'E' || map[i][ii] == 'W')
			{	
				if (map[i][ii + 1] == ' ' || map[i][ii - 1] == ' '
					|| map[i + 1][ii] == ' ' || map[i - 1][ii] == ' ')
					exit_error(game, "Unenclosed map area: ", ERR_INVALID_CUB);
			}
			ii++;
		}
		ii = 0;
	}
}

static void	set_player_dir(t_game *game, char dir)
{
	if (dir == 'N')
		game->config.spawn_dir = N;
	else if (dir == 'S')
		game->config.spawn_dir = S;
	else if (dir == 'E')
		game->config.spawn_dir = E;
	else if (dir == 'W')
		game->config.spawn_dir = W;
}

static int	validate_chars(t_game *game, char *str, int row_n, int *n_players)
{
	int		col;

	col = 0;
	while (str[col])
	{
		if (str[col] != ' ' && str[col] != '1' && str[col] != '0'
			&& str[col] != 'N' && str[col] != 'E' && str[col] != 'S'
			&& str[col] != 'W')
			return (0);
		if (str[col] == 'N' || str[col] == 'E' || str[col] == 'S' 
			|| str[col] == 'W')
		{
			*n_players += 1;
			game->config.spawn_x = col;
			game->config.spawn_y = row_n;
			set_player_dir(game, str[col]);
			str[col] = '0';
		}
		col++;
	}
	return (1);
}

static void	validate_map_content(t_game *game)
{
	size_t	i;
	int		n_players;

	i = 0;
	n_players = 0;
	while (game->config.map[i] && n_players < 2)
	{
		if (!validate_chars(game, game->config.map[i], i, &n_players))
			exit_error(game, game->config.map[i], ERR_INVALID_CUB);
		i++;
	}
	if (!n_players || n_players > 1)
		exit_error(game, "Map must contain exactly one player", ERR_INVALID_CUB);
}

void	validate_map(t_game *game)
{
	if (game->config.map_w < 3 || game->config.map_h < 3)
		exit_error(game, "Map must be at least 3x3 tiles", ERR_INVALID_CUB);
	validate_map_content(game);
	validate_map_walls(game, game->config.map);
}
