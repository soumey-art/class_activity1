#include <unistd.h>   // for read, write, close
#include <fcntl.h>    // for open
#include <stdio.h>    // for perror

#define BUFFER_SIZE 1024

int main() {
    int fd_src, fd_dest;
    ssize_t bytes_read, bytes_written;
    char buffer[BUFFER_SIZE];

    // Open source file (result.txt) in read-only mode
    fd_src = open("result.txt", O_RDONLY);
    if (fd_src < 0) {
        perror("Error opening source file");
        return 1;
    }

    // Open/create destination file (copyresult.txt) with write permission
    fd_dest = open("copyresult.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_dest < 0) {
        perror("Error opening destination file");
        close(fd_src);
        return 1;
    }

    // Read from source and write to destination
    while ((bytes_read = read(fd_src, buffer, BUFFER_SIZE)) > 0) {
        bytes_written = write(fd_dest, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            perror("Error writing to destination file");
            close(fd_src);
            close(fd_dest);
            return 1;
        }
    }

    // Close both files
    close(fd_src);
    close(fd_dest);

    printf("File copied successfully using system calls.\n");
    return 0;
}
