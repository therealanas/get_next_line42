*This project has been created as part of the 42 curriculum by ahoumdi.*

# get_next_line

## Description

`get_next_line` is a C function that reads from a file descriptor and returns one line per call. A returned line includes its trailing newline (`\n`) when one is present. If the final line does not end with a newline, it is returned without one.

The project has two versions:

- **Mandatory:** maintains the unread data for one file descriptor.
- **Bonus:** maintains independent unread data for multiple file descriptors, allowing calls to be interleaved without mixing their contents.

The goal is to understand and use low-level file input in C while managing persistent state, dynamic memory, and partial reads.

## Instructions

### Compilation

`BUFFER_SIZE` controls how many bytes are requested by each call to `read`. It is defined at compile time and defaults to `42` if it is not provided.

Compile the mandatory version with your own `main.c`:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    get_next_line.c get_next_line_utils.c main.c -o gnl
```

To compile the bonus version, use the bonus source and header files instead:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl
```

Include the matching header in your program:

```c
#include "get_next_line.h"
```

For the bonus version, include `get_next_line_bonus.h`.

### Usage

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

Each successful call returns a newly allocated string. The caller is responsible for freeing it. The function returns `NULL` at end-of-file, when a read fails, when the file descriptor is negative, or when `BUFFER_SIZE` is zero or less.

## Algorithm and Technical Choices

The implementation uses a persistent buffer to retain bytes that have been read from the file descriptor but do not yet make up the line being returned. This is necessary because a single `read` call can retrieve part of a line, exactly one line, or several lines.

### Persistent state

The state is stored in a static `t_rest` structure:

- `head` points to the allocation containing the buffered text.
- `offset` marks the beginning of the unread portion of that text.

Because the state has static storage duration, it remains available between calls to `get_next_line`. The implementation can therefore return one line and keep any bytes after its newline for the next call.

### Reading and extracting a line

For each call, the function follows this process:

1. Search the unread portion of the stored text for a newline.
2. If a newline is found, allocate and return a string containing the bytes up to and including it. Advance `offset` so the remaining bytes are preserved for the next call.
3. If no newline is found, read up to `BUFFER_SIZE` more bytes.
4. Append the newly read bytes to the stored text, release the previous allocation, and search for a newline again.
5. If `read` reaches end-of-file, return the remaining unread text as the final line, if any, and release the stored allocation.

The helper functions separate the operations: `find_nl` searches for a newline, `get_line` extracts the next line, and `add_rest` updates the stored remainder. `ft_strlen` and `ft_strjoin` support string length and concatenation.

### Why this approach?

Keeping the unread data between calls avoids discarding bytes that were read beyond the current newline. Tracking an offset also means the implementation can move through the existing allocation without creating a new remainder string after every returned line.

The buffer size is configurable, so the caller can choose the size of each read at compilation time. The implementation is straightforward and makes the relationship between `read`, persistent state, line extraction, and memory ownership explicit.

### Complexity and limitations

When a line spans many reads, the current append strategy copies the partial line each time more data is read. Consequently, the total copying cost can grow quadratically with the length of a long line. With `BUFFER_SIZE=42`, the project has been observed to take around ten seconds to process a single 1 MB line.

The implementation treats input as C strings, so it does not support arbitrary binary data: an embedded NUL byte is interpreted as the end of the string.

## Bonus

The bonus version applies the same reading and line-extraction logic while keeping separate state for each file descriptor. It uses one static array of 1,048,576 entries, indexed by file descriptor. This allows calls to alternate between multiple descriptors while preserving each descriptor's unread data independently.

The bonus implementation rejects negative file descriptors. A descriptor greater than or equal to the array size is not supported and would index outside the array.

## Project Files

| File | Purpose |
|---|---|
| `get_next_line.h` | Mandatory header: default `BUFFER_SIZE`, `t_rest`, and function prototypes. |
| `get_next_line.c` | Mandatory `get_next_line` flow, including reading, EOF handling, and cleanup. |
| `get_next_line_utils.c` | Mandatory helper functions: `ft_strlen`, `ft_strjoin`, `find_nl`, `get_line`, and `add_rest`. |
| `get_next_line_bonus.h` | Bonus header and declarations. |
| `get_next_line_bonus.c` | Bonus `get_next_line` implementation with per-file-descriptor state. |
| `get_next_line_utils_bonus.c` | Helper functions used by the bonus implementation. |

## Resources

### Documentation and references

- [`read(2)` — Linux manual page](https://man7.org/linux/man-pages/man2/read.2.html): reading bytes from a file descriptor.
- [`open(2)` — Linux manual page](https://man7.org/linux/man-pages/man2/open.2.html): opening files and obtaining file descriptors.
- [`close(2)` — Linux manual page](https://man7.org/linux/man-pages/man2/close.2.html): closing file descriptors.
- [`malloc(3)` — Linux manual page](https://man7.org/linux/man-pages/man3/malloc.3.html): dynamic memory allocation.
- [GNU C Library documentation](https://www.gnu.org/software/libc/manual/): C library and system-interface reference.

### AI Usage

AI was used to explore concepts related to file descriptors, system calls, static storage, memory management, and file I/O.
It was also used to find relevant documentation and learning resources.
