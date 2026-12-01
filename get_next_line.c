/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: udoganay <udoganay@student.42kocaeli.com.tr+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 00:58:29 by udoganay          #+#    #+#             */
/*   Updated: 2026/12/01 22:28:08 by udoganay         ###   ########.fr       */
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

char	*ft_strjoin(char *s1, char *s2)
{
	long	i;
	long	s1len;
	long	s2len;
	char	*output;

	s1len = 0;
	while (s1 && s1[s1len])
		s1len++;
	s2len = 0;
	while (s2 && s2[s2len])
		s2len++;
	output = malloc(s1len + s2len + 1);
	i = -1;
	while (s1 && s1[++i])
		output[i] = s1[i];
	i = -1;
	while (s2 && s2[++i])
		output[i + s1len] = s2[i];
	output[s1len + s2len] = '\0';
	free(s1);
	return (output);
}

char	*extract_line(char **str)
{
	int	i;
	char	*output;

	i = 0;
	while ((*str)[i] && (*str)[i] != '\n')
		i++;
	output = malloc(i + 1);
	if (output == NULL)
		return (NULL);
	i = 0;
	while ((*str)[i] && (*str)[i] != '\n')
	{
		output[i] = (*str)[i];
		i++;
	}
	output[i] = '\n';
	
	return (output);
}

char	*get_next_line(int fd)
{
	static char		*line_buffer;
	char	buffer[BUFFER_SIZE];
	char	*line;

	line_buffer = malloc(1);
	while (!contains_nl(line_buffer))
	{
		read(fd, buffer, BUFFER_SIZE);
		line_buffer = ft_strjoin(line_buffer, buffer);
	}
	line = extract_line(&line_buffer);
	return (line);
}
