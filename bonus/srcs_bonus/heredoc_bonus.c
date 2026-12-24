/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 15:33:12 by pzinurov          #+#    #+#             */
/*   Updated: 2026/12/24 13:23:12 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes_bonus/minishell_bonus.h"

volatile int	g_signal_received;

static void	heredoc_sigint_handler(int signo)
{
	g_signal_received = signo;
	rl_done = 1;
}

static int	event_hook(void)
{
	if (g_signal_received)
	{
		rl_done = 1;
		return (1);
	}
	return (0);
}

static char	*heredoc_line(char *line, t_glob_pipe *doc, t_env *env)
{
	if (doc->is_quoted)
		return (ft_strdup(line));
	return (expander_heredoc(line, env));
}

static void	read_heredoc(t_glob_pipe *doc, int fd, t_env *env)
{
	char	*line;
	char	*expanded_line;

	while (1)
	{
		g_signal_received = 0;
		line = readline("> ");
		if (!line || g_signal_received == SIGINT
			|| !ft_strncmp(doc->name, line, ft_strlen(doc->name) + 1))
			break ;
		expanded_line = heredoc_line(line, doc, env);
		if (expanded_line)
			ft_putendl_fd(expanded_line, fd);
		free(line);
		free(expanded_line);
	}
	if (!line && g_signal_received != SIGINT)
	{
		ft_putstr_fd(HDOC_ERR " (wanted `", 2);
		ft_putstr_fd(doc->name, 2);
		ft_putendl_fd("')", 2);
	}
	free(line);
	rl_event_hook = NULL;
	rl_done = 1;
}

int	setup_heredoc(t_glob_pipe *current, t_glob_pipe *next, int *fd, t_env *env)
{
	int	fds[2];

	if (!open_tmp_file(fds))
		return (smart_close(fds[1]), env->sts = 1, print_file_err("heredoc"));
	signal(SIGINT, heredoc_sigint_handler);
	rl_event_hook = event_hook;
	read_heredoc(next, fds[1], env);
	smart_close(fds[1]);
	set_signal();
	if (g_signal_received == SIGINT)
		return (smart_close(fds[0]), 0);
	*fd = fds[0];
	current->redir_io[0] = *fd;
	return (1);
}
