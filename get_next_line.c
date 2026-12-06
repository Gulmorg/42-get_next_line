/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: udoganay <udoganay@student.42kocaeli.com.tr+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 00:58:29 by udoganay          #+#    #+#             */
/*   Updated: 2026/12/06 05:48:46 by udoganay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <unistd.h>
#include <stdlib.h>

#include <stdio.h>

static int	contains_nl(char *str)
{
	while (str && *str)
	{
		if (*str == '\n')
			return (1);
		str++;
	}
	return (0);
}

static char	*extract_line(char **line, char *line_buffer)
{
	size_t	len;
	size_t	i;
	char	*tmp;

	len = ft_strlen_term(line_buffer, '\n');
	(*line) = ft_calloc(len + 1, sizeof(char));
	if ((*line) == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		(*line)[i] = line_buffer[i];
		i++;
	}
	(*line)[i] = 0;
	tmp = ft_strdup(line_buffer + i);
	free(line_buffer);
	line_buffer = tmp;
	return (line_buffer);
}

static char	*str_filter(char *output, const char *str, char filter)
{
	long	i;
	long	o;

	i = 0;
	o = 0;
	while (str[i] && i < BUFFER_SIZE)
	{
		if (str[i] != filter)
		{
			output[o] = str[i];
			o++;
		}
		i++;
	}
	output[o] = 0;
	return(output);
}

static void	free_lines(char	*s1, char *s2)
{
	if (s1)
		free(s1);
	if (s2)
		free(s2);
}

char	*get_next_line(int fd)
{
	static char	*line_buffer[1024];
	char		*line;
	char		buffer[BUFFER_SIZE];
	char		filter[BUFFER_SIZE + 1];
	ssize_t		read_result;

	ft_bzero(buffer, BUFFER_SIZE);
	read_result = 1;
	while (!contains_nl(line_buffer[fd]) && read_result)
	{
		read_result = read(fd, buffer, BUFFER_SIZE);
		if (read_result == -1)
		{
			free_lines(line_buffer[fd], NULL);
			return (NULL);
		}
		line_buffer[fd] = ft_strjoin(line_buffer[fd], str_filter(filter, buffer, '\003'));
	}
	line_buffer[fd] = extract_line(&line, line_buffer[fd]);
	if (line[0] == 0)
	{
		free_lines(line_buffer[fd], line);
		return (NULL);
	}
	return (line);
}
