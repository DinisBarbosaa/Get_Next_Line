*This project has been created as part of the 42 curriculum by &lt;dinbarbo&gt;.*

# Description

**get_next_line** is a project from the 42 curriculum. Its goal is to create a function that reads and returns a line from a file descriptor, one line at a time.

The function reads from a file descriptor until it finds a newline character (`\n`) or reaches the end of the file (EOF). It preserves any remaining data so that the next call can continue reading from where the previous call stopped.

The project introduces important concepts such as:
- File descriptors and the `read()` system call.
- Dynamic memory allocation.
- Static variables.
- String manipulation and memory management.

# Instructions

## Compilation

The project consists of the following files:

- `get_next_line.c`
- `get_next_line_utils.c`
- `get_next_line.h`

Compile the project with:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c
```

`BUFFER_SIZE` controls how many bytes are read in each call to `read()`. You can change its value during compilation:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 \
get_next_line.c get_next_line_utils.c
```

The project does not include a `main()` function. To test it, compile it together with your own test program.

## Usage

Include the header in your source file:

```c
#include "get_next_line.h"
```

Call `get_next_line()` repeatedly to read each line:

```c
char *line;

line = get_next_line(fd);
while (line != NULL)
{
    printf("%s", line);
    free(line);
    line = get_next_line(fd);
}
```

The function returns:
- A string containing the next line, including the newline character if one is present.
- The final line even if it does not end with a newline.
- `NULL` when there is nothing left to read or when an error occurs.

# Algorithm

The implementation uses a **static stash** to preserve data between calls.

The algorithm is divided into three main stages:

## 1. Reading and storing data

The `ft_read_to_stash()` function reads data from the file descriptor using `read()` and stores it in a dynamically allocated string called `stash`.

It continues reading while:
- No newline character has been found in the stash.
- The end of the file has not been reached.
- No reading error has occurred.

Each newly read buffer is joined to the existing stash using `ft_strjoin()`.

The stash is preserved between function calls through a static variable inside `get_next_line()`.

## 2. Extracting the line

The `ft_extract_line()` function searches the stash for the first newline character.

It allocates a new string and copies the characters up to and including that newline.

If there is no newline, it copies the remaining characters. This allows the function to return the final line when the file does not end with `\n`.

## 3. Updating the stash

After extracting the line, `ft_trim_stash()` creates a new string containing only the characters that remain after the first newline.

The old stash is freed and replaced with this updated string.

This ensures that the next call to `get_next_line()` continues from the correct position without returning previously read characters again.

## Algorithm justification

This approach was chosen because it allows the function to read files of arbitrary line lengths without requiring a fixed-size line buffer.

Using a static stash makes it possible to preserve unread data between calls, while dynamic memory allocation allows the stash to grow as more data is read.

Separating the implementation into reading, extraction, and trimming functions also makes the code easier to understand, maintain, and debug.

# Resources

The following resources were useful for understanding the concepts involved in this project:

- `read()` — Linux manual page: https://man7.org/linux/man-pages/man2/read.2.html
- `malloc()` — Linux manual page: https://man7.org/linux/man-pages/man3/malloc.3.html
- `free()` — Linux manual page: https://man7.org/linux/man-pages/man3/free.3.html
- C programming documentation: https://en.cppreference.com/w/c

## AI Usage

AI tools were used as a learning and support resource during the development of this project.

They were used to:
-Review code and help with explaining certain concepts
-creation of the README.ms
-Mock evaluations