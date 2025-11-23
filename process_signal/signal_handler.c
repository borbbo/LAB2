#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// SIGINT (Ctrl+C) 핸들러 함수
void sigint_handler(int signo) {
    printf("\n[SIGINT] Ctrl+C 감지. 바로 종료되진 않음.\n");
    printf("프로그램을 종료하려면 5초를 기다리거나 Ctrl+\\ (SIGQUIT)를 누르세요.\n");
}

// SIGALRM (알람) 핸들러 함수
void sigalrm_handler(int signo) {
    printf("\n[SIGALRM] 5초가 지났습니다. 프로그램을 종료합니다.\n");
    exit(0);
}

int main() {
    // 1. 시그널 핸들러 등록
    if (signal(SIGINT, sigint_handler) == SIG_ERR) {
        perror("SIGINT 핸들러 등록 실패");
        exit(1);
    }
    
    if (signal(SIGALRM, sigalrm_handler) == SIG_ERR) {
        perror("SIGALRM 핸들러 등록 실패");
        exit(1);
    }

    printf("프로그램이 실행 중입니다. (PID: %d)\n", getpid());
    printf("5초 후에 알람 시그널이 발생하여 종료됩니다.\n");
    printf("대기 중에 Ctrl+C를 눌러보세요.\n\n");

    // 2. 5초 후 알람 시그널 발생 설정
    alarm(5);

    // 3. 무한 루프 (시그널 대기)
    int i = 0;
    while (1) {
        printf("%d초 경과...\n", i++);
        sleep(1);
    }

    return 0;
}
