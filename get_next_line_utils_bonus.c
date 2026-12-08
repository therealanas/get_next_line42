/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahoumdi <ahoumdi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:03:59 by ahoumdi           #+#    #+#             */
/*   Updated: 2026/12/08 09:19:52 by ahoumdi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	l;

	l = 0;
	while (*s)
	{
		l++;
		s++;
	}
	return (l);
}

char	*get_line(char **buffer)
{
	char	*line;
	size_t	i;
	int		found;
	char	*bm;

	i = 0;
	found = 0;
	if (*buffer == NULL)
		return (NULL);
	found = find_nl(*buffer, &i);
	if (!found)
		return (NULL);
	line = malloc((i + 1) * sizeof(char));
	if (line == NULL)
		return (NULL);
	bm = line;
	while (i-- > 0)
		*(line++) = *((*buffer)++);
	*line = '\0';
	return (bm);
}

int	find_nl(char *buffer, size_t *i)
{
	while (buffer [(*i)])
	{
		if (buffer [(*i)++] == '\n')
			return (1);
	}
	return (0);
}

char	*add_rest(char *rest, char *buffer)
{
	if (rest == NULL)
		return (ft_strjoin("", buffer));
	return (ft_strjoin(rest, buffer));
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*r;
	size_t	l1;
	size_t	l2;
	size_t	i;

	i = 0;
	if (s2 == NULL || s1 == NULL)
		return (NULL);
	l1 = ft_strlen((char *) s1);
	l2 = ft_strlen((char *) s2);
	r = malloc(l1 + l2 + 1);
	if (r == NULL)
		return (NULL);
	while (i < l1)
		*(r++) = s1[i++];
	i = 0;
	while (i < l2)
		*(r++) = s2[i++];
	*r = '\0';
	return (r - (l1 + l2));
}
