/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                   +:+ +:+         +:+      */
/*   By: ahoumdi <ahoumdi@student.1337.ma>         #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/02 14:46:41 by ahoumdi          #+#    #+#              */
/*   Updated: 2026/12/29 13:14:23 by ahoumdi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
# include <fcntl.h>
# include <unistd.h>
# include <stdlib.h>

typedef struct s_rest
{
	char	*offset;
	char	*head;
}	t_rest;

char	*add_rest(char *rest, char *buffer);
char	*get_line(char **buffer);
char	*ft_strjoin(char const *s1, char const *s2);
char	*get_next_line(int fd);
int		find_nl(char *buffer, size_t *i);
char	*clean(char **to_free, char **to_return);
void	handle_eof(char **head, char **line, char **rest);
int		read_and_update(char **buffer, char **head, char **rest, int fd);
#endif
