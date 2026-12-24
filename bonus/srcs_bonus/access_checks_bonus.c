/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   access_checks_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/29 19:09:29 by pzinurov          #+#    #+#             */
/*   Updated: 2026/12/24 13:17:45 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes_bonus/minishell_bonus.h"

int	can_access(char *path)
{
	return (access(path, X_OK) == 0);
}

int	does_exist(char *path)
{
	struct stat	info;

	return (stat(path, &info) == 0);
}

int	is_directory(char *path)
{
	struct stat	info;

	return (stat(path, &info) == 0 && S_ISDIR(info.st_mode));
}
