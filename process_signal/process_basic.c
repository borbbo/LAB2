#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int status;

    printf("부모 프로세스 시작 (PID: %d)\n", getpid());

    // 1. 자식 프로세스 생성 (fork)
    pid = fork();

    if (pid < 0) {
        // fork 실패
        perror("fork 실패");
        exit(1);
    } else if (pid == 0) {
        // 2. 자식 프로세스 코드
        printf("자식 프로세스 실행 중 (PID: %d, 부모 PID: %d)\n", getpid(), getppid());
        
        printf("자식: 'ls -l' 명령어를 실행합니다...\n\n");
        
        // execlp 함수를 사용하여 현재 프로세스 이미지를 'ls' 명령어로 교체
        // execlp(파일명, 인자0, 인자1, ..., NULL)
        execlp("ls", "ls", "-l", NULL);
        
        // exec 함수가 성공하면 아래 코드는 실행되지 않음 (이미지가 교체되었으므로)
        perror("execlp 실패"); 
        exit(1);
    } else {
        // 3. 부모 프로세스 코드
        printf("부모: 자식 프로세스(PID: %d)가 종료되기를 기다립니다...\n", pid);
        
        // 자식 프로세스가 종료될 때까지 대기
        wait(&status);
        
        if (WIFEXITED(status)) {
            printf("\n부모: 자식 프로세스가 정상적으로 종료되었습니다. (종료 코드: %d)\n", WEXITSTATUS(status));
        } else {
            printf("\n부모: 자식 프로세스가 비정상적으로 종료되었습니다.\n");
        }
    }

    return 0;
}
