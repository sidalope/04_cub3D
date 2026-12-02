/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xpm_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 09:55:41 by abisiani          #+#    #+#             */
/*   Updated: 2026/12/02 10:16:49 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	line_len(char *line)
{
	char	*start;
	char	*end;

	start = ft_strchr(line, '"');
	if (!start)
		return (-1);
	end = ft_strchr(start + 1, '"');
	if (!end)
		return (-1);
	return (end - start - 1);
}

/* "width height ncolors cpp" */
static int	parse_header(char *line, int *head)
{
	int	i;

	i = 0;
	line = ft_strchr(line, '"');
	if (!line)
		return (0);
	line++;
	while (i < 4)
	{
		line = skip_whitespace(line);
		head[i] = 0;
		while (ft_isdigit(*line) && head[i] <= XPM_MAX)
		{
			head[i] = head[i] * 10 + (*line - '0');
			line++;
		}
		if (head[i] <= 0 || head[i] > XPM_MAX)
			return (0);
		i++;
	}
	return (*skip_whitespace(line) == '"');
}

/* height lines: width * cpp */
static void	check_pixel_rows(t_game *game, int fd, int *header, char *xpm_line)
{
	int		i;
	int		gnl_err;

	i = 0;
	gnl_err = 0;
	while (xpm_line && i < header[1])
	{
		if (line_len(xpm_line) != (header[0] * header[3]))
		{
			close(fd);
			free(xpm_line);
			exit_error(game, "Invalid XPM pixel line", ERR_INVALID_CUB);
		}
		free(xpm_line);
		xpm_line = get_next_line(fd, &gnl_err);
		i++;
	}
	free(xpm_line);
	if (gnl_err || i != header[1])
		close(fd);
	if (gnl_err)
		exit_syserror(game, "check_xpm", ERR_MALLOC);
	if (i != header[1])
		exit_error(game, "Pixel rows do not match header", ERR_INVALID_CUB);
}

static void	check_colour_rows(t_game *game, int fd, int *header)
{
	int		i;
	int		gnl_err;
	char	*xpm_line;

	i = 0;
	xpm_line = get_next_line(fd, &gnl_err);
	while (xpm_line && i < header[2])
	{
		if (line_len(xpm_line) < 7 + header[3])
		{
			close(fd);
			free(xpm_line);
			exit_error(game, "Invalid XPM colour line", ERR_INVALID_CUB);
		}
		free(xpm_line);
		xpm_line = get_next_line(fd, &gnl_err);
		i++;
	}
	if (gnl_err || i != header[2])
		close(fd);
	if (gnl_err)
		exit_syserror(game, "check_xpm", ERR_MALLOC);
	if (i != header[2])
		exit_error(game, "Colour rows do not match header", ERR_INVALID_CUB);
	check_pixel_rows(game, fd, header, xpm_line);
}

void	validate_xpm(t_game *game, int fd)
{
	int		gnl_err;
	int		header[4];
	int		header_ok;
	char	*xpm_line;

	gnl_err = 0;
	xpm_line = get_next_line(fd, &gnl_err);
	while (!gnl_err && xpm_line && !ft_strchr(xpm_line, '"'))
	{
		free(xpm_line);
		xpm_line = get_next_line(fd, &gnl_err);
	}
	header_ok = xpm_line && parse_header(xpm_line, header);
	free(xpm_line);
	if (gnl_err)
	{
		close(fd);
		exit_syserror(game, "check_xpm", ERR_MALLOC);
	}
	if (!header_ok)
	{
		close(fd);
		exit_error(game, "Invalid XPM header", ERR_INVALID_CUB);
	}
	check_colour_rows(game, fd, header);
}
