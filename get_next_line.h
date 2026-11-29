/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: udoganay <udoganay@student.42kocaeli.com.tr+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 00:57:44 by udoganay          #+#    #+#             */
/*   Updated: 2026/11/29 22:21:25 by udoganay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 64
# endif
# include <stddef.h>

typedef struct s_reader
{
	int		fd;
	char	*buffer;
	size_t	overflow;
}	t_reader;

char	*get_next_line(int fd);
char	*str_dup_line(const char *src);
char	*strjoin_line(char const *s1, char const *s2);
char	*ft_strchr(char *str, int c);
void	*ft_calloc(size_t x, size_t y);

#endif