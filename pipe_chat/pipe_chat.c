#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

int main() {
    int pipe_p2c[2]; // 부모 -> 자식 파이프
    int pipe_c2p[2]; // 자식 -> 부모 파이프
    pid_t pid;
    char buffer[BUFFER_SIZE];
    
    // 1. 두 개의 파이프 생성
    if (pipe(pipe_p2c) == -1 || pipe(pipe_c2p) == -1) {
        perror("파이프 생성 실패");
        exit(1);
    }

    // 2. 프로세스 분기
    pid = fork();

    if (pid < 0) {
        perror("fork 실패");
        exit(1);
    } else if (pid > 0) {
        // --- 부모 프로세스 ---
        // 사용하지 않는 파이프 끝 닫기
        close(pipe_p2c[0]); // 부모는 p2c의 읽기 끝을 닫음
        close(pipe_c2p[1]); // 부모는 c2p의 쓰기 끝을 닫음

        printf("=== 채팅 시작 (부모 프로세스) ===\n");
        printf("'exit'를 입력하면 종료합니다.\n\n");

        while (1) {
            // 1. 메시지 보내기
            printf("[부모] 입력: ");
            fgets(buffer, BUFFER_SIZE, stdin);
            buffer[strcspn(buffer, "\n")] = '\0'; // 개행 문자 제거

            // 파이프에 쓰기
            write(pipe_p2c[1], buffer, strlen(buffer) + 1);

            if (strcmp(buffer, "exit") == 0) break;

            // 2. 메시지 받기 (자식이 보낼 때까지 대기)
            printf("...자식의 응답을 기다리는 중...\n");
            int nread = read(pipe_c2p[0], buffer, BUFFER_SIZE);
            if (nread <= 0) break;

            printf("[자식] 수신: %s\n", buffer);
            if (strcmp(buffer, "exit") == 0) break;
        }

        // 종료 처리
        close(pipe_p2c[1]);
        close(pipe_c2p[0]);
        wait(NULL);
        printf("부모 프로세스 종료\n");

    } else {
        // --- 자식 프로세스 ---
        // 사용하지 않는 파이프 끝 닫기
        close(pipe_p2c[1]); // 자식은 p2c의 쓰기 끝을 닫음
        close(pipe_c2p[0]); // 자식은 c2p의 읽기 끝을 닫음

        while (1) {
            // 1. 메시지 받기 (부모가 보낼 때까지 대기)
            int nread = read(pipe_p2c[0], buffer, BUFFER_SIZE);
            if (nread <= 0) break;

            if (strcmp(buffer, "exit") == 0) break;
            printf("\n[부모] 수신: %s\n", buffer);

            // 2. 메시지 보내기
            printf("[자식] 입력: ");
            fgets(buffer, BUFFER_SIZE, stdin);
            buffer[strcspn(buffer, "\n")] = '\0';

            write(pipe_c2p[1], buffer, strlen(buffer) + 1);

            if (strcmp(buffer, "exit") == 0) break;
        }

        // 종료 처리
        close(pipe_p2c[0]);
        close(pipe_c2p[1]);
        printf("자식 프로세스 종료\n");
        exit(0);
    }

    return 0;
}
