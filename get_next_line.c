/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahoumdi <ahoumdi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:03:32 by ahoumdi           #+#    #+#             */
/*   Updated: 2026/12/05 15:06:46 by ahoumdi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static t_rest rest;
	char		*buffer;
	char		*line;
	ssize_t		r;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!(rest.head))
		rest.head = rest.offset;
	buffer = malloc(((size_t)BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (clean(&buffer, &line));
	line = get_line(&(rest.offset));
	if (line != NULL)
		return (clean(&buffer, &line));
	r = read_and_update(&buffer, &(rest.head), &(rest.offset), fd);
	while (r > 0)
	{
		line = get_line(&(rest.offset));
		if (line != NULL)
			return (clean (&buffer, &line));
		r = read_and_update(&buffer, &(rest.head), &(rest.offset), fd);
	}
	if (r == 0)
		handle_eof(&(rest.head), &line, &(rest.offset));
	return (clean(&buffer, &line));
}

int	read_and_update(char **buffer, char **head, char **rest, int fd)
{
	int		r;
	char	*tmp;

	r = read(fd, *buffer, BUFFER_SIZE);
	if (r <= 0)
		return (r);
	(*buffer)[r] = '\0';
	tmp = add_rest(*rest, *buffer);
	free (*head);
	*head = tmp;
	*rest = tmp;
	return (r);
}

void	handle_eof(char **head, char **line, char **rest)
{
	if (*rest && **rest)
	{
		*line = ft_strjoin("",*rest);
		if (!*line)
			*line = NULL;
	}
	else
	{
		*line = NULL;
		free(*head);
		*head = NULL;
		*rest = NULL;
	}
}

char	*clean(char **to_free, char **to_return)
{
	free (*to_free);
	return (*to_return);
}
