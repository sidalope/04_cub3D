/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_print_configs.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 13:09:54 by abisiani          #+#    #+#             */
/*   Updated: 2026/11/30 16:47:04 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	print_map(t_game *game)
{
	int		i;

	i = 0;
	printf("\n~ Map ~\n");
	printf("map height: %li\n", game->config.map_h);
	printf("map width: %li\n", game->config.map_w);
	printf("\n");
	while (game->config.map && game->config.map[i])
	{
		printf("|%s|\n", game->config.map[i]);
		i++;
	}
}

void	debug_print_configs(t_game *game)
{
	printf("\n~ Configs ~\n");
	printf("texture file 1: %s\n", game->tex[0].addr);
	printf("texture file 2: %s\n", game->tex[1].addr);
	printf("texture file 3: %s\n", game->tex[2].addr);
	printf("texture file 4: %s\n", game->tex[3].addr);
	printf("ceiling colour: %i\n", game->config.ceil_color);
	printf("floor colour: %i\n", game->config.floor_color);
	print_map(game);
}
