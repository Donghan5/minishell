/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 13:23:04 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:17:45 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes_bonus/minishell_bonus.h"

static void	exit_with_error(t_glob_pipe *cmds, t_env *env,
	int exit_code, char *msg)
{
	ft_putstr_fd(cmds->name, 2);
	ft_putstr_fd(": ", 2);
	ft_putendl_fd(msg, 2);
	free_glob_pipe(&cmds);
	free_doub_array(env->environ);
	rl_clear_history();
	exit(exit_code);
}

/*
	Returns the first executable called name in dirs. If there is none, returns
	the first file that exists without permission, so it can be reported.
*/
static char	*find_in_path(char **dirs, char *name)
{
	char	*path;
	char	*denied;

	denied = NULL;
	while (dirs && *dirs)
	{
		path = triple_strjoin(*dirs++, "/", name);
		if (!path || !does_exist(path) || is_directory(path))
			free(path);
		else if (can_access(path))
			return (free(denied), path);
		else if (!denied)
			denied = path;
		else
			free(path);
	}
	return (denied);
}

static void	run_file(char *path, t_glob_pipe *cmds, t_env *env)
{
	if (!does_exist(path))
		exit_with_error(cmds, env, 127, "No such file or directory");
	if (is_directory(path))
		exit_with_error(cmds, env, 126, "Is a directory");
	if (!can_access(path))
		exit_with_error(cmds, env, 126, "Permission denied");
	execve(path, cmds->args, env->environ);
	exit_with_error(cmds, env, 126, strerror(errno));
}

/*
	A name with a '/' is a path, any other name is looked up in PATH.
*/
void	search_path_and_run(t_glob_pipe *cmds, t_env *env)
{
	char	**dirs;
	char	*path;

	if (ft_strchr(cmds->name, '/'))
		run_file(cmds->name, cmds, env);
	path = NULL;
	if (*cmds->name)
	{
		dirs = ft_split(getenv_value("PATH", env->environ), ':');
		path = find_in_path(dirs, cmds->name);
		free_doub_array(dirs);
	}
	if (path)
		run_file(path, cmds, env);
	exit_with_error(cmds, env, 127, "command not found");
}
