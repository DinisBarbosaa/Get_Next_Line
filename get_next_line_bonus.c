/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinis <dinis@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:27:27 by dinis             #+#    #+#             */
/*   Updated: 2026/12/15 16:18:58 by dinis            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	static char	*stash[MAX_FD];
	char		*next_line;

	if (fd < 0 || fd >= MAX_FD || BUFFER_SIZE <= 0)
		return (NULL);
	stash[fd] = ft_read_to_stash(fd, stash[fd]);
	if (!stash[fd] || !stash[fd][0])
		return (free(stash[fd]), stash[fd] = NULL, NULL);
	next_line = ft_extract_line(stash[fd]);
	if (!next_line)
		return (free(stash[fd]), stash[fd] = NULL, NULL);
	stash[fd] = ft_trim_stash(stash[fd]);
	return (next_line);
}

char	*ft_extract_line(const char *stash)
{
	char		*line;
	size_t		i;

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

static char	*ft_init_stash(char *stash)
{
	if (!stash)
		stash = ft_strdup("");
	return (stash);
}

char	*ft_read_to_stash(int fd, char *stash)
{
	char	*buffer;
	char	*temp;
	ssize_t	scanner;

	stash = ft_init_stash(stash);
	if (!stash)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(stash), NULL);
	scanner = 1;
	while (!ft_strchr(stash, '\n') && scanner != 0)
	{
		scanner = read(fd, buffer, BUFFER_SIZE);
		if (scanner == -1)
			return (free(buffer), free(stash), NULL);
		buffer[scanner] = '\0';
		temp = ft_strjoin(stash, buffer);
		if (!temp)
			return (free(buffer), free(stash), NULL);
		free(stash);
		stash = temp;
	}
	free(buffer);
	return (stash);
}

char	*ft_trim_stash(char *stash)
{
	char	*buffer;
	size_t	i;
	size_t	j;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i])
	{
		free(stash);
		return (NULL);
	}
	j = 0;
	buffer = malloc(sizeof(char) * (ft_strlen(stash) - i + 1));
	if (!buffer)
		return (free(stash), NULL);
	while (stash[i + 1 + j])
	{
		buffer[j] = stash[i + 1 + j];
		j++;
	}
	buffer[j] = '\0';
	free(stash);
	return (buffer);
}
