/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vduryee <vduryee@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 10:24:52 by vduryee           #+#    #+#             */
/*   Updated: 2026/12/11 10:26:34 by vduryee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

//remove this before final push
#include <stdio.h>

char	*get_next_line(int fd)
{
	static char *stash;
	char		*buffer;
	int			bytes_read;
	char		*new_line;
	char		*ptr;
	// open the file
	// read n bytes (n defined by the BUFFER_SIZE)
	buffer = malloc(BUFFER_SIZE + 1);
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (bytes_read <= 0)
	{
		free(buffer);
		return (0);
	}
	buffer[bytes_read] = '\0';
	stash = ft_strdup(buffer);
	ptr = ft_strchr(stash, '\n');
	while (ptr == NULL)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read <= 0)
		{
			free(buffer);
			return (stash);
		}
		buffer[bytes_read] = '\0';
		stash = ft_strjoin(stash, buffer);
		ptr = ft_strchr(stash, '\n');	
	}
	new_line = save_line(stash);
	free(buffer);
	// put what is read inside a temporary storage
	// continue until end of line
	// when EOL is found, fetch the corresponding substr
	// and allocate memory to put it into a new str
	// call the function until end of file
	return (new_line);
}

char	*save_line(char *line_buffer)
{
	//read until \n or \0
	//line_buffer = '\0';
	//some substr shenanigan
	//return (substr);	
	char		*dup;
	char		*ptr;
	char		*new_line;
	
	dup = ft_strdup(line_buffer);
	if (!dup)
	{
		free(line_buffer);
		return (0);
	}
	free(line_buffer);
	ptr = ft_strchr(dup, '\n');
	if (ptr != NULL)
	{
		new_line = ft_substr(dup, 0, (size_t)(ptr - dup + 1));
		free(dup);
		return (new_line);
	}
	free(dup);
	return (NULL);
}

int main ()
{
	int 	fd;
	char	*line;
	char	*line2;
	int		i;
	fd = open("test.txt", O_RDONLY);
	line = get_next_line(fd);
	line2 = get_next_line(fd);
	if (line == NULL)
	{
		free(line);
		return (0);
	}
	i = 0;
	while (line[i])
	{
		write(1, &line[i], 1);
		i++;
	}
	i = 0;
	while (line2[i])
	{
		write(1, &line2[i], 1);
		i++;
	}
	free(line);
	free(line2);
	return (0);
}