/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: udoganay <udoganay@student.42kocaeli.com.tr+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 01:01:33 by udoganay          #+#    #+#             */
/*   Updated: 2026/12/03 01:17:53 by udoganay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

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
	size_t	i;

	if (nmemb == 0 || size == 0)
		return (malloc(0));
	if (nmemb >= 0x7fffffff || size >= 0x7fffffff)
		return (NULL);
	o = malloc(nmemb * size);
	if (o == NULL)
		return (NULL);
	i = 0;
	while (i < nmemb * size)
		o[i++] = 0;
	return ((void *)o);
}

size_t	ft_strlcpy(char *dest, char *src, size_t size)
{
	size_t	srclen;
	size_t	i;

	srclen = ft_strlen_term(src, 0);
	if (size == 0)
		return (srclen);
	i = 0;
	while (i < size - 1 && src[i])
	{
		dest[i] = src[i];
		i++;
	}
	if (size)
		dest[i] = '\0';
	return (srclen);
}

char	*ft_strdup(char *s)
{
	int		srclen;
	char	*dest;

	if (!s)
		return (NULL);
	srclen = 0;
	while (s[srclen])
		srclen++;
	dest = ft_calloc(srclen + 1, sizeof(char));
	if (dest == NULL)
		return (NULL);
	ft_strlcpy(dest, s, srclen + 1);
	return (dest);
}

void	*ft_memmove(void *d, const void *s, size_t n)
{
	size_t			i;
	unsigned char	*dest;
	unsigned char	*src;

	dest = (unsigned char *) d;
	src = (unsigned char *) s;
	if (d <= s)
	{
		i = 0;
		while (i < n)
		{
			dest[i] = src[i];
			i++;
		}
	}
	else
	{
		i = n;
		while (i > 0)
		{
			dest[i - 1] = src[i - 1];
			i--;
		}
	}
	return (d);
}
