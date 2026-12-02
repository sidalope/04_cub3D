/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 14:22:28 by abisiani          #+#    #+#             */
/*   Updated: 2026/12/02 14:37:40 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	clean_init(t_game *game)
{
	ft_bzero(game, sizeof(t_game));
	game->config.floor_colour  = -1;
	game->config.ceil_colour  = -1;
}

void	init(t_game *game, char *cub_file)
{
	clean_init(game);
	if (!cub_file)
		exit_error(game, NULL, ERR_USEAGE);
	game->cub_fd = open(cub_file, O_RDONLY);
	if (game->cub_fd == -1)
		exit_syserror(game, cub_file, ERR_FILEOP);
	parse_cub_file(game);
	init_mlx(game);
	load_textures(game);
	init_player(game);
	init_screen(game);
}
