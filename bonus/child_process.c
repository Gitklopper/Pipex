/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 16:09:50 by ombilica          #+#    #+#             */
/*   Updated: 2025/10/30 20:21:01 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Mandatory/pipex.h"

// ./pipex file1 cmd1 cmd2 cmd3 cmd4 file2

void	multiple_pipes(d_pipex data)
{
	//check if where we are in the multiple pipes
	//first condition from first file to first command
	//second condition from command to command
	//third condition from last command into file

}

int	main(int ac, char *av[], char *envp[])
{
	d_pipex	data;

	data.ac = ac;
	data.av = av;
	data.envp = envp;
	if (ac < 5)
	{
		ft_printf("./pipex file1 cmd1 cmd2 file2");
	}
	if (av[1])
	else
	{
		multiple_pipes(data);
	}

	return (0);
}