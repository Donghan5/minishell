/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_tmp_file_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 15:33:12 by pzinurov          #+#    #+#             */
/*   Updated: 2026/12/24 13:17:45 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes_bonus/minishell_bonus.h"

/*
	Opens a new temporary file twice, for writing (fds[1]) and reading (fds[0]).
	Its name is removed at once, so it never outlives the shell.
*/
int	open_tmp_file(int fds[2])
{
	char	*number;
	char	*path;
	int		i;

	i = 0;
	fds[1] = -1;
	errno = EEXIST;
	while (fds[1] < 0 && errno == EEXIST)
	{
		number = ft_itoa(i++);
		path = ft_strjoin("/tmp/minishell-heredoc-", number);
		free(number);
		if (!path)
			return (0);
		fds[1] = open(path, O_WRONLY | O_CREAT | O_EXCL, 0600);
		if (fds[1] < 0)
			free(path);
	}
	if (fds[1] < 0)
		return (0);
	fds[0] = open(path, O_RDONLY);
	return (unlink(path), free(path), fds[0] >= 0);
}
