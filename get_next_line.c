/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinis <dinis@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 08:31:19 by dinis             #+#    #+#             */
/*   Updated: 2026/11/23 11:47:25 by dinis            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*next_line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = ft_read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	next_line = ft_extract_line(stash);
	if (!next_line)
		return (NULL);
	stash = ft_trim_stash(stash);
	return (next_line);
}

char	*ft_extract_line(const char *stash)
{
	char	*line;
	int		i;
	
	i = 0;
	if (!stash)
		return (NULL);
	while (stash[i] && stash[i] != '\n')
		i++;
	line = malloc((i + 2) * sizeof(char));
	if (!line)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == '\n')
	{
		line[i] = stash[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}
char	*ft_read_to_stash(int fd, char *stash)
{
	char	*buffer;
	ssize_t	scanner;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	scanner = 1;
}
char	*ft_trim_stash(char *stash)
{
	char	*buffer;
	ssize_t 
}
