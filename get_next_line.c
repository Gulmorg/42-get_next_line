/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: udoganay <udoganay@student.42kocaeli.com.tr+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 00:58:29 by udoganay          #+#    #+#             */
/*   Updated: 2026/12/02 01:42:23 by udoganay         ###   ########.fr       */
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

	s1len = ft_strlen_term(s1, 0);
	s2len = ft_strlen_term(s2, 0);
	output = ft_calloc(s1len + s2len + 1, sizeof(char));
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
	size_t	len;
	size_t	i;
	char	*output;
	char	*tmp;

	len = ft_strlen_term(*str, '\n');
	output = ft_calloc(len + 1, sizeof(char));
	if (output == NULL)
		return (NULL);
	i = 0;
	while ((*str)[i] && (*str)[i] != '\n')
	{
		output[i] = (*str)[i];
		i++;
	}
	output[i] = '\n';
	len = ft_strlen_term(*str, 0);
	tmp = ft_calloc(len - i + 1, sizeof(char));
	ft_strlcpy(tmp, *str, len - i + 1);
	free(*str);
	*str = tmp;
	return (output);
}

char	*get_next_line(int fd)
{
	static char	*line_buffer;
	char		buffer[BUFFER_SIZE];
	char		*line;

	line_buffer = ft_calloc(1, 1);
	while (!contains_nl(line_buffer))
	{
		read(fd, buffer, BUFFER_SIZE);
		line_buffer = ft_strjoin(line_buffer, buffer);
	}
	line = extract_line(&line_buffer);
	return (line);
}
