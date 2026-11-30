/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: udoganay <udoganay@student.42kocaeli.com.tr+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 00:58:29 by udoganay          #+#    #+#             */
/*   Updated: 2026/11/30 13:25:36 by udoganay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include "get_next_line.h"

static char	*read_step(int fd, char *buffer)
{
	size_t		read_count;

	if (buffer == NULL)
		return (NULL);
	read_count = read(fd, buffer, BUFFER_SIZE);
	if (read_count < 1)
	{
		free(buffer);
		return (NULL);
	}
	return (buffer);
}

char	*get_next_line(int fd)
{
	static char	*all_lines;
	char		*buffer;
	char		*line;

	
	buffer = ft_calloc(BUFFER_SIZE + 1, sizeof(char));
	buffer = read_step(fd, buffer);
	all_lines = ft_strjoin(all_lines, buffer);
	while (!ft_strchr(buffer, '\n'))
	{
		buffer = read_step(fd, buffer);
		all_lines = ft_strjoin_line(all_lines, buffer);
	}
	return (all_lines);
}
