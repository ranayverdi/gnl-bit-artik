/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zeayverd <zeayverd@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 12:45:46 by zeayverd          #+#    #+#             */
/*   Updated: 2025/09/19 17:41:45 by zeayverd         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_and_save(int fd, char *str)
{
	char	*buffer;
	int		bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes = 1;
	while (!ft_strchr(str, '\n') && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes == -1)
		{
			free(buffer);
			free(str);
			return (NULL);
		}
		buffer[bytes] = '\0';
		str = ft_strjoin(str, buffer);
	}
	free(buffer);
	return (str);
}

static char	*extract_line(char *str)
{
	char	*line;
	size_t	i;
	size_t	j;

	if (!str || !*str)
		return (NULL);
	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	line = (char *)malloc(sizeof(char) * (i + 1));
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = str[j];
		j++;
	}
	line[j] = '\0';
	return (line);
}

static char	*save_remaining(char *str)
{
	char	*remaining;
	size_t	i;
	size_t	j;

	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (!str[i])
	{
		free(str);
		return (NULL);
	}
	remaining = (char *)malloc(sizeof(char) * (ft_strlen(str) - i));
	if (!remaining)
		return (NULL);
	i++;
	j = 0;
	while (str[i])
		remaining[j++] = str[i++];
	remaining[j] = '\0';
	free (str);
	return (remaining);
}

char	*get_next_line(int fd)
{
	static char	*str;
	char		*line;

	if (str == NULL)
	{
		str =  malloc(sizeof(char));
		str[0] = '\0';
	}
	if (!str)
		return (0);
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	str = read_and_save(fd, str);
	if (!str)
		return (NULL);
	line = extract_line(str);
	str = save_remaining(str);
	return (line);
}
