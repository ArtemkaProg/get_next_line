#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 8
#endif

typedef struct s_list
{
	char	*str_buf;
	struct s_list	*next;
}		t_list;

t_list	*find_last_node(t_list *list);
int		len_to_newline(t_list *list);
void	copy_str(t_list *list, char *line);
void	dealloc(t_list **list, t_list *clean_node, char *buf);
char	*get_next_line(int fd);
void	append(t_list **list, char *buf);
void	polish_list(t_list **list);
int		found_newline(t_list *list);

#endif
