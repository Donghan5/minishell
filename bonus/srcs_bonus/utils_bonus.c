/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 13:20:36 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:22:49 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes_bonus/minishell_bonus.h"

void	smart_print_err(char *msg)
{
	if (errno)
	{
		perror(msg);
		errno = 0;
	}
	else
		ft_putstr_fd(msg, 2);
}

void	free_doub_array(char **arr)
{
	int	i;

	i = 0;
	while (arr && arr[i])
	{
		free (arr[i]);
		i++;
	}
	if (arr)
		free (arr);
}

char	*triple_strjoin(char *s1, char *s2, char *s3)
{
	char	*new_str;
	char	*tmp;

	tmp = ft_strjoin(s1, s2);
	if (!tmp)
		return (NULL);
	new_str = ft_strjoin(tmp, s3);
	free (tmp);
	if (!new_str)
		return (NULL);
	return (new_str);
}

/*
	Returns the next line of fd, longer lines are split at LINE_SIZE.
*/
char	*get_next_line(int fd)
{
	static char	buffer[BUFFER_SIZE];
	static int	buffer_readed;
	static int	buffer_pos;
	char		line[LINE_SIZE];
	int			i;

	i = 0;
	while (i < LINE_SIZE - 1 && (i == 0 || line[i - 1] != '\n'))
	{
		if (buffer_pos >= buffer_readed)
		{
			buffer_readed = read(fd, buffer, BUFFER_SIZE);
			buffer_pos = 0;
			if (buffer_readed <= 0)
				break ;
		}
		line[i++] = buffer[buffer_pos++];
	}
	line[i] = '\0';
	if (i == 0)
		return (NULL);
	return (ft_strdup(line));
}
