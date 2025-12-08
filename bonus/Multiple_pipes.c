/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Multiple_pipes.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 04:04:46 by ombilica          #+#    #+#             */
/*   Updated: 2025/12/08 18:08:39 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Mandatory/pipex.h"

// ./pipex file1 cmd1 cmd2 cmd3 cmd4 file2

int	summon_child(d_pipex *data, int	index, int *prev_pipe, int *new_pipe)
{
	pid_t	pid;

	if (new_pipe != NULL)
	{

	}
	else
	{

	}
	return (data->status1);
}

int	activate_children(d_pipex *data, int *prev_pipe, int *new_pipe, int index)
{
	while (++index < data->ac - 1)
	{
		if (index < data->ac - 2)
		{
			if (pipe(new_pipe) == -1)
			{
				perror("pipe error");
				exit(0);
			}
			if (index < data->ac - 2)
				data->status1 = summon_child(data, index, prev_pipe, new_pipe);
			else
				data->status1 = summon_child(data, index, prev_pipe, NULL);
			close(prev_pipe[0]);
			if (prev_pipe[1] != -1)
				close(prev_pipe[1]);
			if (index < data->ac - 2)
			{
				close(new_pipe[1]);
				prev_pipe[0] = new_pipe[0];
				prev_pipe[1] = -1;
			}
		}
	}
	return (data->status1);
}

int	multiple_pipes(char **av, int ac, char **envp, int status1)
{
	d_pipex	data;
	int	index;
	int	prev_pipe[2];
	int	new_pipe[2];

	index = 1;
	data.av = av;
	data.ac = ac;
	data.envp = envp;
	data.fd[0] = heredoc_open_file(data.av[1], 1);
	prev_pipe[0] = data.fd[0];
	prev_pipe[1] = -1;
	data.status1 = activate_children(&data, prev_pipe, new_pipe, index);
	return (status1);
}
