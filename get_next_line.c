/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vduryee <vduryee@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 10:24:52 by vduryee           #+#    #+#             */
/*   Updated: 2026/12/10 16:44:26 by vduryee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
//remove this before final push
#include <stdio.h>

char *get_next_line(int fd)
{
	char	*buffer;
	size_t	bytes_read;
	// open the file
	// read n bytes (n defined by the BUFFER_SIZE)
	buffer = malloc(BUFFER_SIZE);
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (bytes_read != BUFFER_SIZE)
		return (NULL);
	// put what is read inside a temporary storage
	// continue until end of line
	// when EOL is found, fetch the corresponding substr
	// and allocate memory to put it into a new str
	// call the function until end of file
	return (buffer);
}

// char	*save_line(char *line_buffer)
// {
// 	//read until \n or \0
// 	//line_buffer = '\0';
// 	//some substr shenanigan
// 	//return (substr);	
// }

int main ()
{
	int fd;
	char	*line;
	char	*tmp;
	fd = open("test.txt", O_RDONLY);
	line = get_next_line(fd);
	if (line == NULL)
	{
		free(line);
		return (0);
	}
	tmp = ft_strjoin(line, "\n");
	free(line);
	int i = 0;
	while (tmp[i])
		i++;
	tmp[i] = '\0';
	i = 0;
	while (tmp[i])
	{
		write(1, &tmp[i], 1);
		i++;
	}
	free(tmp);
	return (0);
}