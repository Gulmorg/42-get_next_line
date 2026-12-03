/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: udoganay <udoganay@student.42kocaeli.com.tr+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 01:01:33 by udoganay          #+#    #+#             */
/*   Updated: 2026/12/03 23:15:56 by udoganay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

void	ft_bzero(void *s, size_t n)
{
	char	*tmp;
	size_t	i;

	tmp = (char *) s;
	i = 0;
	while (i < n)
	{
		tmp[i] = 0;
		i++;
	}
}

size_t	ft_strlen_term(char *str, char terminator)
{
	size_t	i;

	if (str == NULL)
		return (0);
	i = 0;
	while (str[i] && str[i] != '\003' && str[i] != terminator)
		i++;
	return (i);
}

void	*ft_calloc(size_t nmemb, size_t size)
{
	char	*o;

	if (nmemb == 0 || size == 0)
		return (malloc(0));
	if (nmemb >= 0x7fffffff || size >= 0x7fffffff)
		return (NULL);
	o = malloc(nmemb * size);
	if (o == NULL)
		return (NULL);
	ft_bzero(o, nmemb * size);
	return ((void *)o);
}

char	*ft_strdup(char *s)
{
	int		srclen;
	char	*dest;
	int		i;

	if (!s)
		return (NULL);
	srclen = 0;
	while (s[srclen])
		srclen++;
	dest = ft_calloc(srclen + 1, sizeof(char));
	if (dest == NULL)
		return (NULL);
	srclen = ft_strlen_term(s, 0);
	i = 0;
	while (i < srclen && s[i])
	{
		dest[i] = s[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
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
	while (s1 && s1[++i] && s2[i] != '\003' && s2[i] != '\004')
		output[i] = s1[i];
	i = -1;
	while (s2 && s2[++i] && s2[i] != '\003' && s2[i] != '\004')
		output[i + s1len] = s2[i];
	output[s1len + s2len] = '\0';
	free(s1);
	return (output);
}
