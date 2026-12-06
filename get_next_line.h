/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: udoganay <udoganay@student.42kocaeli.com.tr+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 00:57:44 by udoganay          #+#    #+#             */
/*   Updated: 2026/12/06 05:54:45 by udoganay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 5
# endif
# include <stddef.h>

typedef struct s_reader
{
	int		fd;
	char	*buffer;
	size_t	overflow;
}	t_reader;

char	*get_next_line(int fd);
void	ft_bzero(void *s, size_t n);
size_t	ft_strlen_term(char *str, char c);
void	*ft_calloc(size_t nmemb, size_t size);
char	*ft_strdup(const char *s);
char	*ft_strjoin(char *s1, char *s2);

#endif