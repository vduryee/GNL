/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vduryee <vduryee@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 10:24:52 by vduryee           #+#    #+#             */
/*   Updated: 2026/12/14 13:56:25 by vduryee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*free_all(char *buffer, char **stash)
{
	free(buffer);
	if (stash && *stash)
	{
		free(*stash);
		*stash = NULL;
	}
	return (NULL);
}

static char	*free_buffer(char **line_buffer)
{
	if (line_buffer && *line_buffer)
	{
		free(*line_buffer);
		*line_buffer = NULL;
	}
	return (NULL);
}

static char	*read_line(int	fd, char *stash, char *buffer)
{
	ssize_t		bytes_read;
	char		*joined;

	buffer[0] = '\0';
	while (!ft_strchr(buffer, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == 0)
			break ;
		if (bytes_read < 0)
			return (free_buffer(&stash));
		buffer[bytes_read] = '\0';
		if (!stash)
			stash = ft_strdup("");
		if (!stash)
			return (NULL);
		joined = ft_strjoin(stash, buffer);
		if (!joined)
			return (free_buffer(&stash));
		free(stash);
		stash = joined;
	}
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*buffer;
	char		*new_line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (stash && ft_strchr(stash, '\n'))
		return (save_line(&stash));
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	stash = read_line(fd, stash, buffer);
	free(buffer);
	if (!stash)
		return (NULL);
	new_line = save_line(&stash);
	return (new_line);
}

char	*save_line(char **line_buffer)
{
	char		*ptr;
	char		*new_line;
	char		*rest;
	size_t		len;

	if (!line_buffer || !*line_buffer)
		return (NULL);
	ptr = ft_strchr(*line_buffer, '\n');
	len = ft_strlen(*line_buffer);
	if (ptr)
		len = (size_t)(ptr - *line_buffer) + 1;
	new_line = ft_substr(*line_buffer, 0, len);
	if (!new_line)
		return (free_buffer(line_buffer));
	rest = ft_strdup(*line_buffer + len);
	if (!rest)
		return (free_all(new_line, line_buffer));
	free(*line_buffer);
	*line_buffer = rest;
	if ((*line_buffer)[0] == '\0')
	{
		free(*line_buffer);
		*line_buffer = NULL;
	}
	return (new_line);
}

// int main ()
// {
// 	int 	fd;
// 	char	*line;
// 	int		i;
// 	fd = open("gospel.txt", O_RDONLY);
// 	while (1)
// 	{
// 		line = get_next_line(fd);
// 		if (line == NULL)
// 		{
// 			free(line);
// 			break ;
// 		}
// 		i = 0;
// 		while (line[i])
// 		{
// 			write(1, &line[i], 1);
// 			i++;
// 		}
// 		free(line);
// 	}
// 	close(fd);
// 	return (0);
// }
