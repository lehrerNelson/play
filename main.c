#include <stdio.h>
#include <termios.h>
#include <unistd.h>

int main(void) {
    struct termios atual;
    struct termios original;

    tcgetattr(STDIN_FILENO, &original);
    atual = original;
    atual.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &atual);

    printf("𝐏𝐥𝐚𝐲\n[q] sair\n");
    fflush(stdout);

    while (getchar() != 'q') {
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &original);
    return 0;
}