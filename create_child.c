/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_child.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 13:58:12 by alde-alm          #+#    #+#             */
/*   Updated: 2025/03/08 14:00:02 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	**parse_and_get_path(char *cmd, char **envp, char **cmd_path)
{
	char	**cmd_args;

	cmd_args = ft_split(cmd, ' ');
	if (!cmd_args)
		error_exit("Failed to parse command");
	*cmd_path = find_executable(cmd_args[0], envp);
	if (!cmd_path)
		error_exit("Command not found");
	return (cmd_args);
}

static void	execute_child_process(char *cmd, char **envp, int fd_in, int fd_out)
{
	char	*cmd_path;
	char	**cmd_args;

	cmd_args = parse_and_get_path(cmd, envp, &cmd_path);
	if (dup2(fd_in, STDIN_FILENO) == -1 || dup2(fd_out, STDOUT_FILENO) == -1)
		error_exit("Duplication error");
	close(fd_in);
	close(fd_out);
	if (execve(cmd_path, cmd_args, envp) == -1)
	{
		free(cmd_path);
		free_array(cmd_args);
		error_exit("Execve error");
	}
}

void	create_child(char *cmd, char **envp, int fd_in, int fd_out)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
		error_exit("Fork failed");
	if (pid == 0)
		execute_child_process(cmd, envp, fd_in, fd_out);
}
