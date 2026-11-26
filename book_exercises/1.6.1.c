#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main(void) {
    struct timespec start, end;

    clock_gettime(CLOCK_MONOTONIC, &start);
    int p1[2];
    int p2[2];
    // char *argv[2];

    // argv[0] = "wc";
    // argv[1] = 0;

    if (pipe(p1) == -1 || pipe(p2) == -1) {
        perror("pipe");
        return 1;
    }

    char b = 'b';

    ssize_t  n;

    pid_t pid = fork();
    double exchanges = 100000;

    if (pid == -1) {
        perror("fork");
        return 1;
    }

    if ((pid) == 0) {
        char a;
        close(p2[0]);
        close(p1[1]);
        for (int i = 0; i < exchanges; i++) {
            n = read(p1[0], &a, 1);
            if (n == -1) { perror("read"); break; } else if (n == 0) { break; }
            //printf("I am the child! My actual PID is %d. The byte is %c\n", getpid(), a);
            n = write(p2[1], &a, 1);
            if (n != 1) {
                perror("read/write");
                break;
            }
        }
        close(p1[0]);
        close(p2[1]);
        _exit(0);
        
    } else {
        close(p1[0]);
        close(p2[1]);
        
        char a;
        for (int i = 0; i < exchanges; i++) {
            
            
            if (i == 0) {
                n = write(p1[1], &b, 1);
            }
            else {
                n = write(p1[1], &a, 1);
            }
            if (n != 1) {
                perror("read/write");
                break;
            }
            n = read(p2[0], &a, 1);
            if (n == -1) { perror("read"); break; } else if (n == 0) { break; }
            //printf("I am the parent! My PID is %d. The byte is %c\n", getpid(), a);
        }
        close(p2[0]);
        close(p1[1]);

        wait(NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    double elapsed = (end.tv_sec - start.tv_sec) + 
                     (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("We've completed in %.6f exchanges per second! My PID is %d\n", exchanges*2/elapsed, getpid());

    return 0;
}