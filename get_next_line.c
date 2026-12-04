/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahoumdi <ahoumdi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:03:32 by ahoumdi           #+#    #+#             */
/*   Updated: 2026/12/04 16:27:05 by ahoumdi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*rest;
	char		*buffer;
	static char		*head;
	char		*line;
	char		*tmp;
	ssize_t		r;

	if (!head)
		head = rest;
	if (fd < 0)
		return (NULL);
	buffer = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
	{
		free (buffer);
		return (NULL);
	}
	line = get_line(&rest);
	if (line != NULL)
	{
		free(buffer);
		return (line);
	}
	while ((r = read(fd, buffer, BUFFER_SIZE)) > 0)
	{
		buffer[r] = '\0';
		tmp = add_rest(rest, buffer);
		free (head);
		head = tmp;
		rest = tmp;
		line = get_line(&rest);
		if (line != NULL)
		{
			free(buffer);
			return (line);
		}
	}
	free (buffer);
	if (r == 0)
	{
		if (rest && *rest)
		{
			line = ft_strjoin("",rest);
			if (!line)
				return (NULL);
		}
		else 
			line = NULL;
		free(head);
		head = NULL;
		rest = NULL;
	}
	return (line);
}
