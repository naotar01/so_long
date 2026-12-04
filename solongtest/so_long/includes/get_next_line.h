#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 256
# endif

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>

char	*get_next_line(int fd);
char	*ft_next(char *buffer);
char	*ft_line(char *buffer);
char	*read_file(int fd, char *res);
char	*ft_free(char *buffer, char *buf);
int		ft_strlen(const char *s);
char	*ft_strchr(const char *s, int c);
char	*ft_strjoin( char *s1, char *s2);
void	*ft_calloc(unsigned int count, unsigned int size);
char	*ft_strdup(const char *src);
void	ft_bzero(void *s, unsigned int n);

#endif