*This project has been created as part of the 42 curriculum by dinis.*

# get_next_line

## Description

`get_next_line` is a C function that reads a file descriptor and returns **one line at a time**, including the trailing `\n` when there is one. Calling it repeatedly in a loop reads the whole file, line by line, until it returns `NULL` (end of file or error).

The goal of the project is to learn about:

- file descriptors and the `read()` system call;
- `static` variables, which keep their value between calls;
- dynamic memory management (`malloc` / `free`) and avoiding leaks;
- working with a configurable buffer size (`BUFFER_SIZE`).

### How it works

`read()` reads a fixed number of bytes (`BUFFER_SIZE`) without knowing where a line ends, so it can read more than one line. The extra bytes cannot be "unread", so they are kept in a `static` variable called the **stash**.

Each call to `get_next_line(fd)` does three steps:

1. **Read** from `fd` into the stash until it contains a `\n` or the end of the file is reached (`ft_read_to_stash`).
2. **Extract** the line from the start of the stash up to and including the `\n` (`ft_extract_line`).
3. **Trim** the stash, keeping only what was not returned, for the next call (`ft_trim_stash`).

### Files

| File | Content |
|---|---|
| `get_next_line.h` | Prototypes and the `BUFFER_SIZE` default |
| `get_next_line.c` | `get_next_line`, `ft_read_to_stash`, `ft_extract_line`, `ft_trim_stash` |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_strjoin` |

## Instructions

### Compilation

The function is compiled with the flags `-Wall -Wextra -Werror` and a `BUFFER_SIZE` defined at compile time:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

If `BUFFER_SIZE` is not given, the header defines a default value of `42`.

A `Makefile` is also provided to build a static library:

```sh
make                      # builds get_next_line.a with BUFFER_SIZE=42
make BUFFER_SIZE=1        # builds with a different buffer size
make clean                # removes object files
make fclean               # removes object files and the library
make re                   # rebuilds everything
```

### Usage

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

Link it with the library:

```sh
cc main.c get_next_line.a -o gnl
```

The returned line is allocated with `malloc`, so the caller must `free` it.

### Testing

The function should work with any `BUFFER_SIZE` (for example `1`, `42`, `9999`, `10000000`), with empty files, files without a final `\n`, and invalid file descriptors. Check for leaks with `valgrind --leak-check=full`.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- [Static variables in C](https://en.wikipedia.org/wiki/Static_variable)
- [Valgrind documentation](https://valgrind.org/docs/manual/manual.html)

