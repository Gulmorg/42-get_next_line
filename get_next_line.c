/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: udoganay <udoganay@student.42kocaeli.com.tr+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 00:58:29 by udoganay          #+#    #+#             */
/*   Updated: 2026/12/08 16:49:43 by udoganay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <unistd.h>
#include <stdlib.h>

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

static char	*str_trun(char *output, const char *str, ssize_t len)
{
	long	i;

	i = 0;
	while (i < len)
	{
		output[i] = str[i];
		i++;
	}
	output[i] = 0;
	return (output);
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
	static char	*ln_buf[1024];
	char		*line;
	char		buffer[BUFFER_SIZE];
	char		filter[BUFFER_SIZE + 1];
	ssize_t		read_len;

	ft_bzero(buffer, BUFFER_SIZE);
	read_len = 1;
	while (!contains_nl(ln_buf[fd]) && read_len)
	{
		read_len = read(fd, buffer, BUFFER_SIZE);
		if (read_len == -1)
		{
			free_lines(ln_buf[fd], NULL);
			return (NULL);
		}
		ln_buf[fd] = ft_strjoin(ln_buf[fd], str_trun(filter, buffer, read_len));
		if (ln_buf[fd] == NULL)
		{
			free_lines(ln_buf[fd], NULL);
			return (NULL);
		}
	}
	ln_buf[fd] = extract_line(&line, ln_buf[fd]);
	if (line[0] == 0 || ln_buf[fd] == NULL)
	{
		free_lines(ln_buf[fd], line);
		return (NULL);
	}
	return (line);
}
