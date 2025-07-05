/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 12:24:20 by alde-alm          #+#    #+#             */
/*   Updated: 2025/03/08 14:02:22 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	error_exit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

static void	handle_fop(int *infile, int *outfile, \
		char *input_file, char *output_file)
{
	*infile = open(input_file, O_RDONLY, 0777);
	if (*infile < 0)
		error_exit("Error opening input file");
	*outfile = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0777);
	if (*outfile < 0)
	{
		close(*infile);
		error_exit("Error opening output file");
	}
}

int	main(int argc, char *argv[], char **envp)
{
	int	infile;
	int	outfile;
	int	pipe_fd[2];

	if (argc != 5)
		error_exit("Arguments error");
	if (pipe(pipe_fd) == -1)
		error_exit("Pipe failed");
	handle_fop(&infile, &outfile, argv[1], argv[4]);
	create_child(argv[2], envp, infile, pipe_fd[1]);
	close(pipe_fd[1]);
	create_child(argv[3], envp, pipe_fd[0], outfile);
	close(pipe_fd[0]);
	close(infile);
	close(outfile);
	wait(NULL);
	wait(NULL);
	return (EXIT_SUCCESS);
}
