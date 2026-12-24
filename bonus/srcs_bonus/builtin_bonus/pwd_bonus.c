/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/16 11:25:41 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:22:49 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/minishell_bonus.h"

// built-in function pwd --> print the path
void	pwd_check(t_glob_pipe *cmd, int *status)
{
	int		buf;
	char	*cwd;

	(void)cmd;
	buf = 0;
	cwd = getcwd(NULL, buf);
	if (!cwd)
	{
		*status = 1;
		perror("minishell: pwd");
	}
	else
	{
		*status = 0;
		ft_putendl_fd(cwd, STDOUT_FILENO);
	}
	free(cwd);
}
