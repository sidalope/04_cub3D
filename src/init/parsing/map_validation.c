/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 15:30:10 by abisiani          #+#    #+#             */
/*   Updated: 2026/11/30 13:22:30 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
val chars used
val number of players
val wall integrity
*/

/*
	make sure the map is at least three lines high and three columns wide
	for every map line
		look at every character
			if it's in the first or last line
				it must be either ' ' or 1
			if it's 0 it must not touch a ' '
	
*/
static void	validate_map_walls(t_game *game, char** map)
{
	size_t	i;
	size_t	ii;

	ii = 0;
	i = 0;
	while (map[i])
	{
		while (map[i][ii])
		{
			if (i == 0 || ii == 0 || !map[i + 1] || !map[i][ii + 1])
			{
				if (map[i][ii] != ' ' && map[i][ii] != '1')
					exit_error(game, map[i], ERR_INVALID_CUB);
			}
			else if (map[i][ii] == '0')
			{	
				if (map[i][ii + 1] == ' ' || map[i][ii - 1] == ' '
					|| map[i + 1][ii] == ' ' || map[i - 1][ii] == ' ')
					exit_error(game, "Unenclosed map area: ", ERR_INVALID_CUB);
			}
			ii++;
		}
		ii = 0;
		i++;
	}
}

static int	validate_chars(char *str, int *n_players)
{
	while (*str)
	{
		if (*str != ' ' && *str != '1' && *str != '0' && *str != 'N' 
			&& *str != 'E' && *str != 'S' && *str != 'W')
			return (0);
		if (*str == 'N' || *str == 'E' || *str == 'S' || *str == 'W')
			*n_players += 1;
		str++;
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
		if (!validate_chars(game->config.map[i], &n_players))
			exit_error(game, game->config.map[i], ERR_INVALID_CUB);
		i++;
	}
	if (!n_players || n_players > 1)
		exit_error(game, "Map must contain exactly one player", ERR_INVALID_CUB);
}

void	validate_map(t_game *game)
{
	validate_map_content(game);
	validate_map_walls(game, game->config.map);
}
