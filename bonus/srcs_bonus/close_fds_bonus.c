/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_fds_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 13:23:04 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:17:45 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes_bonus/minishell_bonus.h"

/*
	Closes pipe fds from the previous and/or next commands.
*/
int	close_prev_pipes(t_glob_pipe *cmd, int previous_only)
{
	t_glob_pipe	*current;

	current = cmd;
	while (current->previous)
		current = current->previous;
	while (current)
	{
		if (current->op == PIPE)
		{
			if (current != cmd && current != cmd->previous)
			{
				smart_close(current->pipe_fds[0]);
				smart_close(current->pipe_fds[1]);
			}
			else if (previous_only)
				return (1);
		}
		current = current->next;
	}
	return (1);
}

/*
	Closes all file fds from the command given.
	Accepts arguments to call 	close_prev_pipes(glob_pipe, pipes_prev_only)
*/
void	close_fds(t_glob_pipe *glob_pipe, int close_pipes, int pipes_prev_only)
{
	int	i;

	i = 0;
	while (i < glob_pipe->close_count)
	{
		smart_close(glob_pipe->files_to_close[i]);
		i++;
	}
	if (close_pipes)
		close_prev_pipes(glob_pipe, pipes_prev_only);
}
