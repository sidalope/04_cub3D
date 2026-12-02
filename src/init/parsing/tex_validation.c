/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tex_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:10:38 by abisiani          #+#    #+#             */
/*   Updated: 2026/12/02 09:56:51 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	open_and_check_xpm(t_game *game, char *xpm_file)
{
	int		fd;
	int		gnl_err;

	fd = open(xpm_file, O_RDONLY);
	if (fd == -1)
		exit_syserror(game, xpm_file, ERR_FILEOP);
	validate_xpm(game, fd);
	close(fd);
	get_next_line(-1, &gnl_err);
}

/* Check each unique texture file for mlx breaking malformations */
void	validate_textures(t_game *game)
{
	int 	i;
	int		len;
	char	*tex;

	i = 0;
	while (i < 4)
	{
		tex = game->config.tex[i];
		len = ft_strlen(tex);
		if (len < 5)
			exit_error(game, "Invalid texture definition", ERR_INVALID_CUB);
		if (!ft_strnstr(&tex[len - 4], ".xpm", 4))
			exit_error(game, "Invalid texture definition", ERR_INVALID_CUB);
		open_and_check_xpm(game, tex);
		i++;
	}
}
