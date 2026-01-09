/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jabad-di <jabad-di@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 17:25:04 by jabad-di          #+#    #+#             */
/*   Updated: 2026/01/09 13:45:21 by jabad-di         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *str, int c)
{
	char	i_c;

	if (!str)
		return (NULL);
	i_c = (char)c;
	while (*str)
	{
		if (*str == i_c)
			return ((char *)str);
		str++;
	}
	if (i_c == '\0')
		return ((char *)str);
	return (NULL);
}

char	*ft_extract_line(char *stash)
{
	char	*line;
	int		x;

	x = 0;
	if (!stash || stash[0] == '\0')
		return (NULL);
	while (stash[x] && stash[x] != '\n')
		x++;
	line = malloc(sizeof(char) * (x + 2));
	if (!line)
		return (NULL);
	x = 0;
	while (stash[x] && stash[x] != '\n')
	{
		line[x] = stash[x];
		x++;
	}
	if (stash[x] == '\n')
	{
		line[x] = stash[x];
		x++;
	}
	line[x] = '\0';
	return (line);
}

char	*ft_stash_clean(char *stash)
{
	char	*rest;
	int		x;
	int		i;

	x = 0;
	i = 0;
	while (stash && stash[x] && stash[x] != '\n')
		x++;
	if (!stash || !stash[x])
	{
		free (stash);
		return (NULL);
	}
	rest = malloc(sizeof(char) * (ft_strlen(stash) - x + 1));
	if (!rest)
	{
		free (stash);
		return (NULL);
	}
	x++;
	while (stash[x])
		rest[i++] = stash[x++];
	rest[i] = '\0';
	free (stash);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char		*stash[1024];
	char			*line;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
	{
		if (stash[fd])
			free (stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = ft_read_and_strchr(fd, stash[fd]);
	if (!stash[fd])
	{
		stash[fd] = NULL;
		return (NULL);
	}
	line = ft_extract_line(stash[fd]);
	if (!line || line[0] == '\0')
	{
		free (line);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = ft_stash_clean(stash[fd]);
	return (line);
}
