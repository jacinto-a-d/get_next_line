/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jabad-di <jabad-di@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 17:25:55 by jabad-di          #+#    #+#             */
/*   Updated: 2026/01/09 13:43:55 by jabad-di         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <unistd.h>
# include <stdlib.h>

char	*get_next_line(int fd);
char	*ft_extract_line(char *stash);
char	*ft_stash_clean(char *stash);
char	*ft_strchr(const char *str, int c);
char	*ft_strcat(char *dest, const char *src);
char	*ft_read_and_strchr(int fd, char *stash);
char	*ft_str_malloc_concat(char *s1, char *s2);
char	*ft_init_stash(char *stash);
char	*ft_clean_exit(char *stash, char *tmp);

size_t	ft_strlcat(char *dest, const char *src, size_t destsize);
size_t	ft_strlen(const char *str);

#endif