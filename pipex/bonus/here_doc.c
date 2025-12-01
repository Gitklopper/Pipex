/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 06:45:15 by ombilica          #+#    #+#             */
/*   Updated: 2025/11/09 23:11:37 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Mandatory/pipex.h"

int tmpfile_open(int mode, char *tmpfile)
{
    int fd;

    fd = -1;
    ft_strlcpy(tmpfile, "tmpfile.txt", 11);
    if (mode == 0)
    {
        fd = open(tmpfile, O_CREAT | O_WRONLY | O_TRUNC, 0644);
        if (fd < 0)
        {
            perror("error creating tmpfile");
            exit_handler(3);
        }
    }
    else if (mode == 1)
    {
        fd = open(tmpfile, O_RDONLY);
        if (fd < 0)
        {
            perror("error opening tmpfile in read");
            return (-1);
        }
    }
    return (fd);
}

int    prepare_midnight_formula(d_pipex data)
{
    char    *line;
    char    tmpfile[12];

    data.fd[0] = tmpfile_open(0, tmpfile);
    while (1)
    {
        line = get_next_line(0);
        if (ft_strncmp(data.av[2], line, ft_strlen(data.av[2])) == 0)
        {
            free (line);
            break;
        }
        if (write(data.fd[0], line, ft_strlen(line)) < 0)
        {
            free(line);
            close(data.fd[0]);
            return (-1);
        }
        free(line);
    }
    close(data.fd[0]);
    data.fd[1] = tmpfile_open(1, tmpfile);
    unlink(tmpfile);
    return (data.fd[1]);
}

int	here_doc(d_pipex data)
{
    data.fd[0] = prepare_midnight_formula(data);
    if (data.fd[0] < 0)
        return (-1);
    return(data.fd[0]);
}
