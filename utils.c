/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 10:51:11 by alde-alm          #+#    #+#             */
/*   Updated: 2025/02/25 12:33:58 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	free_array(char **array)
{
	int	i;

	i = 0;
	if (!array)
		return ;
	while (array[i])
		free(array[i++]);
	free(array);
}

static char	*get_path_var(char **envp)
{
	int	i;

	i = 0;
	while (envp[i])
	{
		if (strncmp(envp[i], "PATH=", 5) == 0)
			return (envp[i] + 5);
		i++;
	}
	return (NULL);
}

static char	*build_full_path(char *path, char *cmd)
{
	char	*full_path;

	full_path = malloc(strlen(path) + strlen(cmd) + 2);
	if (!full_path)
		return (NULL);
	ft_strlcpy(full_path, path, strlen(path) + 1);
	ft_strlcat(full_path, "/", strlen(path) + 2);
	ft_strlcat(full_path, cmd, strlen(path) + strlen(cmd) + 2);
	return (full_path);
}

char	*find_executable(char *cmd, char **envp)
{
	char	*path_var;
	char	**paths;
	char	*full_path;
	int		i;

	i = 0;
	path_var = get_path_var(envp);
	if (!path_var)
		return (NULL);
	paths = ft_split(path_var, ':');
	if (!paths)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		full_path = build_full_path(paths[i], cmd);
		if (!full_path)
			return (free_array(paths), (NULL));
		if (access(full_path, X_OK) == 0)
			return (free_array(paths), full_path);
		free(full_path);
		i++;
	}
	free_array(paths);
	return (NULL);
}
