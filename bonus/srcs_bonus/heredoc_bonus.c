/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 15:33:12 by pzinurov          #+#    #+#             */
/*   Updated: 2026/12/24 01:58:39 by donghank         ###   ########.fr       */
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

int	ft_heredoc(t_glob_pipe *doc, int fd, t_env *env)
{
	char	*line;
	char	*expanded_line;

	while (1)
	{
		g_signal_received = 0;
		line = readline("> ");
		if (!line || g_signal_received)
			break ;
		if (!ft_strncmp(doc->name, line, ft_strlen(doc->name) + 1))
			break ;
		expanded_line = heredoc_line(line, doc, env);
		if (!expanded_line)
			return (free(line), rl_event_hook = NULL, rl_done = 0, 0);
		ft_putendl_fd(expanded_line, fd);
		free(line);
		free(expanded_line);
	}
	if (line)
		free(line);
	if (!line && (g_signal_received != SIGINT))
		printf("%s (wanted `%s')\n", HDOC_ERR, doc->name);
	if (g_signal_received == SIGINT)
		return (rl_event_hook = NULL, rl_done = 1, 0);
	return (rl_event_hook = NULL, rl_done = 1, 1);
}

int	setup_heredoc(t_glob_pipe *current, t_glob_pipe *next, int *fd, t_env *env)
{
	int	heredoc_status;

	*fd = open("/tmp/sh-thd-86500896238475834",
			O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (*fd < 0)
		return (print_file_err("/tmp/sh-thd-86500896238475834"));
	signal(SIGINT, heredoc_sigint_handler);
	rl_event_hook = event_hook;
	heredoc_status = ft_heredoc(next, *fd, env);
	smart_close(*fd);
	set_signal();
	if (g_signal_received == SIGINT)
		return (unlink("/tmp/sh-thd-86500896238475834"), 0);
	*fd = open("/tmp/sh-thd-86500896238475834", O_RDONLY);
	if ((*fd) < 0)
		return (unlink("/tmp/sh-thd-86500896238475834"), env->sts = 1,
			print_file_err("/tmp/sh-thd-86500896238475834"));
	current->redir_io[0] = *fd;
	unlink("/tmp/sh-thd-86500896238475834");
	return (1);
}
