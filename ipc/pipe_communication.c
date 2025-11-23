#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

int main() {
    int pipe_fd[2]; // 파이프 파일 기술자 (0: 읽기, 1: 쓰기)
    pid_t pid;
    char buffer[BUFFER_SIZE];
    char *message = "안녕하세요! 부모 프로세스가 보내는 메시지입니다.";

    // 1. 파이프 생성
    if (pipe(pipe_fd) == -1) {
        perror("파이프 생성 실패");
        exit(1);
    }

    // 2. 프로세스 분기
    pid = fork();

    if (pid < 0) {
        perror("fork 실패");
        exit(1);
    } else if (pid > 0) {
        // --- 부모 프로세스 (쓰기 담당) ---
        printf("[부모] 자식 프로세스에게 메시지를 보냅니다.\n");
        
        close(pipe_fd[0]); // 읽기용 파이프 닫기 (사용 안 함)
        
        // 파이프에 메시지 쓰기
        write(pipe_fd[1], message, strlen(message) + 1);
        
        close(pipe_fd[1]); // 쓰기용 파이프 닫기 (완료)
        
        wait(NULL); // 자식 종료 대기
    } else {
        // --- 자식 프로세스 (읽기 담당) ---
        close(pipe_fd[1]); // 쓰기용 파이프 닫기 (사용 안 함)
        
        // 파이프에서 메시지 읽기
        read(pipe_fd[0], buffer, BUFFER_SIZE);
        
        printf("[자식] 받은 메시지: %s\n", buffer);
        
        close(pipe_fd[0]); // 읽기용 파이프 닫기 (완료)
    }

    return 0;
}
