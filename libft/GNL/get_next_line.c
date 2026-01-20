/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 16:51:55 by marguima          #+#    #+#             */
/*   Updated: 2025/12/02 00:34:00 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>

char	*ft_init_stash(void)
{
	char	*stash;

	stash = malloc(1);
	if (!stash)
		return (NULL);
	stash[0] = '\0';
	return (stash);
}

char	*read_n_stash(int fd, char *stash)
{
	char	*buf;
	ssize_t	bytes_read;
	char	*tmp;

	if (!stash)
		stash = ft_init_stash();
	if (!stash)
		return (NULL);
	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (ft_free(&stash));
	bytes_read = 1;
	while (bytes_read > 0 && !ft_strchr(stash, '\n'))
	{
		bytes_read = read(fd, buf, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free(buf), ft_free(&stash));
		buf[bytes_read] = '\0';
		tmp = ft_strjoin(stash, buf);
		if (!tmp)
			return (free(buf), ft_free(&stash));
		free(stash);
		stash = tmp;
	}
	return (free(buf), stash);
}

char	*extract_line(char *stash)
{
	char	*tmp;
	char	*ptrn;
	size_t	linelen;

	if (!stash || !*stash)
		return (NULL);
	ptrn = ft_strchr(stash, '\n');
	if (ptrn)
	{
		linelen = ptrn - stash;
		tmp = ft_substr(stash, 0, linelen + 1);
		return (tmp);
	}
	tmp = ft_substr(stash, 0, ft_strlen(stash));
	return (tmp);
}

char	*clean_line(char *stash)
{
	char	*ptrn;
	char	*tmp;
	size_t	afternlen;

	if (!stash)
		return (NULL);
	ptrn = ft_strchr(stash, '\n');
	if (ptrn)
	{
		afternlen = ft_strlen(stash) - (ptrn - stash + 1);
		tmp = ft_substr(stash, (ptrn - stash) + 1, afternlen);
		free (stash);
		return (tmp);
	}
	free (stash);
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		if (stash)
		{
			free(stash);
			stash = NULL;
		}
		return (NULL);
	}
	stash = read_n_stash(fd, stash);
	if (!stash || *stash == '\0')
		return (ft_free(&stash));
	line = extract_line(stash);
	if (!line)
		return (ft_free(&stash));
	stash = clean_line(stash);
	return (line);
}
