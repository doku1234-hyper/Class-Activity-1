#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

#define BUFFER_SIZE 1024

int main() {
    int source_fd, dest_fd, print_fd;
    ssize_t bytes_read, bytes_written;
    char buffer[BUFFER_SIZE];

    // Open source file
    source_fd = open("result.txt", O_RDONLY);
    if (source_fd < 0) {
        perror("open source file");
        return 1;
    }

    // Open/create destination file
    dest_fd = open("copyresult.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd < 0) {
        perror("open destination file");
        close(source_fd);
        return 1;
    }

    // Copy from result.txt to copyresult.txt
    while ((bytes_read = read(source_fd, buffer, BUFFER_SIZE)) > 0) {
        bytes_written = write(dest_fd, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            perror("write error");
            close(source_fd);
            close(dest_fd);
            return 1;
        }
    }

    if (bytes_read < 0) {
        perror("read error");
    }

    close(source_fd);
    close(dest_fd);

    // Now open copyresult.txt and print it
    print_fd = open("copyresult.txt", O_RDONLY);
    if (print_fd < 0) {
        perror("open copyresult.txt");
        return 1;
    }

    while ((bytes_read = read(print_fd, buffer, BUFFER_SIZE)) > 0) {
        write(1, buffer, bytes_read);  // 1 = stdout
    }

    if (bytes_read < 0) {
        perror("read error");
    }

    close(print_fd);

    return 0;
}

