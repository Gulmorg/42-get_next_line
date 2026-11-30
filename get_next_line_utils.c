/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: udoganay <udoganay@student.42kocaeli.com.tr+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 01:01:33 by udoganay          #+#    #+#             */
/*   Updated: 2026/11/30 13:25:36 by udoganay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

static void	strcpy_nn_line(char *dest, const char *src, int isline)
{
	size_t	i;

	i = 0;
	if (src == NULL)
		return ;
	if (isline)
	{
		while (src[i] && src[i] != '\n')
		{
			dest[i] = src[i];
			i++;
		}
		if (src[i] == '\n')
			dest[i] = '\n';
	}
	else
	{
		while (src[i])
		{
			dest[i] = src[i];
			i++;
		}
	}
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	s1len;
	size_t	s2len;
	char	*output;

	s1len = 0;
	while (s1 && s1[s1len])
		s1len++;
	s2len = 0;
	while (s2 && s2[s2len] && s2[s2len] != '\n')
		s2len++;
	output = malloc(s1len + s2len + 1);
	strcpy_nn_line(output, s1, 0);
	strcpy_nn_line(output + s1len, s2, 0);
	output[s1len + s2len] = '\0';
	return (output);
}

char	*ft_strjoin_line(char const *s1, char const *s2)
{
	size_t	s1len;
	size_t	s2len;
	char	*output;

	s1len = 0;
	while (s1 && s1[s1len])
		s1len++;
	s2len = 0;
	while (s2 && s2[s2len] && s2[s2len] != '\n')
		s2len++;
	if (s2 && s2[s2len] == '\n')
		s2len++;
	output = malloc(s1len + s2len + 1);
	strcpy_nn_line(output, s1, 1);
	strcpy_nn_line(output + s1len, s2, 1);
	output[s1len + s2len] = '\0';
	return (output);
}

char	*ft_strchr(char *str, char c)
{
	if (str == NULL)
		return (NULL);
	while (*str)
	{
		if (*str == c)
			return (str);
		str++;
	}
	if (c == '\0')
		return (str);
	return ((void *) 0);
}

void	*ft_calloc(size_t count, size_t size)
{
	char	*ptr;
	size_t	i;

	ptr = malloc(count * size);
	if (ptr == NULL)
		return (NULL);
	i = 0;
	while (i < count * size)
	{
		ptr[i] = 0;
		i++;
	}
	return ((void *) ptr);
}
