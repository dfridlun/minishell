/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/05 16:47:05 by dfridlun          #+#    #+#             */
/*   Updated: 2025/03/07 18:51:22 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../head/get_next_line_bonus.h"

char	*ft_free(char *buffer, char *buf)
{
	size_t	buffer_len;
	size_t	buf_len;
	char	*new_buffer;

	buffer_len = gnl_strlen(buffer);
	buf_len = gnl_strlen(buf);
	new_buffer = gnl_calloc(buffer_len + buf_len + 1, sizeof(char));
	if (!new_buffer)
	{
		free(buffer);
		return (NULL);
	}
	ft_memcpy(new_buffer, buffer, buffer_len);
	ft_memcpy(new_buffer + buffer_len, buf, buf_len);
	free(buffer);
	return (new_buffer);
}

char	*ft_next(char *buffer)
{
	int		i;
	int		j;
	char	*line;

	i = 0;
	j = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i])
	{
		free(buffer);
		return (NULL);
	}
	line = gnl_calloc((gnl_strlen(buffer) - i + 1), sizeof(char));
	if (!line)
	{
		free(buffer);
		return (NULL);
	}
	while (buffer[i++])
		line[j++] = buffer[i];
	free(buffer);
	return (line);
}

static char	*ft_line(char *buffer)
{
	char	*line;
	int		i;

	i = 0;
	if (!buffer[i] || !buffer[0])
		return (NULL);
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (buffer[i] == '\n')
		i++;
	line = gnl_calloc(i + 1, sizeof(char));
	if (!line)
		return (NULL);
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
	{
		line[i] = buffer[i];
		i++;
	}
	if (buffer[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

static char	*read_file(int fd, char *res)
{
	int		bytes_read;
	char	*temp;

	if (!res)
	{
		res = gnl_calloc(1, 1);
		if (!res)
			return (NULL);
	}
	temp = gnl_calloc(BUFFER_SIZE + 1, sizeof(char));
	if (!temp)
		return (free(res), NULL);
	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = read(fd, temp, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free(temp), free(res), NULL);
		temp[bytes_read] = '\0';
		res = ft_free(res, temp);
		if (ft_strchr(temp, '\n'))
			break ;
	}
	free(temp);
	return (res);
}

char	*get_next_line(int fd)
{
	static char		*buffer[MAX_FD];
	char			*line;

	if ((fd < 0 && fd > MAX_FD) || BUFFER_SIZE <= 0)
	{
		free(buffer[fd]);
		buffer[fd] = NULL;
		return (NULL);
	}
	buffer[fd] = read_file(fd, buffer[fd]);
	if (!buffer[fd])
		return (NULL);
	line = ft_line(buffer[fd]);
	if (!line)
	{
		free(buffer[fd]);
		buffer[fd] = NULL;
		return (NULL);
	}
	buffer[fd] = ft_next(buffer[fd]);
	return (line);
}
