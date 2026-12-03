/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: udoganay <udoganay@student.42kocaeli.com.tr+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 00:58:29 by udoganay          #+#    #+#             */
/*   Updated: 2026/12/03 22:54:20 by udoganay         ###   ########.fr       */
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

static char	*ft_strjoin(char *s1, char *s2)
{
	long	i;
	long	s1len;
	long	s2len;
	char	*output;

	s1len = ft_strlen_term(s1, 0);
	s2len = ft_strlen_term(s2, 0);
	output = ft_calloc(s1len + s2len + 1, sizeof(char));
	i = -1;
	while (s1 && s1[++i] && s2[i] != '\003')
		output[i] = s1[i];
	i = -1;
	while (s2 && s2[++i] && s2[i] != '\003')
		output[i + s1len] = s2[i];
	output[s1len + s2len] = '\0';
	free(s1);
	return (output);
}

static char	*extract_line(char **line, char *line_buffer)
{
	size_t	len;
	size_t	i;
	char	*tmp;

	len = ft_strlen_term(line_buffer, '\n');
	(*line) = ft_calloc(len + 2, sizeof(char));
	if ((*line) == NULL)
		return (NULL);
	i = 0;
	while (line_buffer[i] && line_buffer[i] != '\n')
	{
		(*line)[i] = line_buffer[i];
		i++;
	}
	(*line)[i] = '\n';
	(*line)[i + 1] = 0;
	len = ft_strlen_term(line_buffer, 0);
	tmp = ft_strdup(line_buffer + i + 1);
	free(line_buffer);
	line_buffer = tmp;
	return (line_buffer);
}

static void	str_filter(char *output, const char *str, char filter)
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
}

char	*get_next_line(int fd)
{
	static char	*line_buffer;
	char		*temp_buffer;
	char		buffer[BUFFER_SIZE];
	char		*line;

	if (!line_buffer)
		line_buffer = ft_calloc(1, 1);
	ft_bzero(buffer, BUFFER_SIZE);
	while (!contains_nl(line_buffer) && read(fd, buffer, BUFFER_SIZE))
	{
		temp_buffer = ft_calloc(BUFFER_SIZE + 1, sizeof(char));
		str_filter(temp_buffer, buffer, '\003');
		line_buffer = ft_strjoin(line_buffer, temp_buffer);
		free(temp_buffer);
	}
	line_buffer = extract_line(&line, line_buffer);
	return (line);
}
