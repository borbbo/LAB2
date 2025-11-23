#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <signal.h>
#include <sys/wait.h>

#define MSG_KEY 5678  // 메시지 큐 키 (임의 지정)
#define MAX_TEXT 512

// 메시지 구조체 정의 (반드시 long mtype이 첫 번째 멤버여야 함)
struct msg_buffer {
    long mtype;
    char mtext[MAX_TEXT];
};

int qid; // 메시지 큐 ID

// 종료 시그널 처리 (Ctrl+C)
void cleanup_handler(int signo) {
    printf("\n프로그램을 종료합니다.\n");
    // 실제 큐 삭제는 ipcrm 명령어나 별도 로직으로 수행 권장 (상대방을 위해)
    exit(0);
}

int main(int argc, char *argv[]) {
    struct msg_buffer msg;
    pid_t pid;
    int my_id;
    int send_type, recv_type;

    if (argc != 2) {
        fprintf(stderr, "사용법: %s <사용자 ID (1 또는 2)>\n", argv[0]);
        exit(1);
    }

    my_id = atoi(argv[1]);

    // 사용자 ID에 따른 송수신 타입 설정
    if (my_id == 1) {
        recv_type = 1; // 나는 1번 타입을 받음
        send_type = 2; // 상대방(2번)에게 보냄
        printf(">>> [사용자 1] 로그인. (수신: 타입1, 송신: 타입2)\n");
    } else if (my_id == 2) {
        recv_type = 2; // 나는 2번 타입을 받음
        send_type = 1; // 상대방(1번)에게 보냄
        printf(">>> [사용자 2] 로그인. (수신: 타입2, 송신: 타입1)\n");
    } else {
        fprintf(stderr, "오류: 사용자 ID는 1 또는 2여야 합니다.\n");
        exit(1);
    }

    // 1. 메시지 큐 생성 (없으면 생성, 있으면 연결)
    if ((qid = msgget(MSG_KEY, IPC_CREAT | 0666)) == -1) {
        perror("msgget 실패");
        exit(1);
    }

    signal(SIGINT, cleanup_handler);

    // 2. 프로세스 분기 (수신용 자식, 송신용 부모)
    pid = fork();

    if (pid < 0) {
        perror("fork 실패");
        exit(1);
    } else if (pid == 0) {
        // --- 자식 프로세스: 메시지 수신 (Receive) ---
        while (1) {
            // msgrcv(큐ID, 버퍼, 크기, 받을타입, 플래그)
            // recv_type에 해당하는 메시지만 기다림
            if (msgrcv(qid, &msg, sizeof(msg.mtext), recv_type, 0) == -1) {
                perror("msgrcv 실패");
                exit(1);
            }

            // 종료 메시지 처리
            if (strcmp(msg.mtext, "exit") == 0) {
                printf("\n[상대방이 채팅을 종료했습니다.]\n");
                kill(getppid(), SIGINT); // 부모(송신) 프로세스도 종료
                exit(0);
            }

            printf("\n[상대방]: %s\n입력> ", msg.mtext);
            fflush(stdout); // 입력 프롬프트 유지
        }
    } else {
        // --- 부모 프로세스: 메시지 송신 (Send) ---
        printf("입력> ");
        fflush(stdout);
        
        while (1) {
            if (fgets(msg.mtext, MAX_TEXT, stdin) == NULL) break;

            // 개행 문자 제거
            msg.mtext[strcspn(msg.mtext, "\n")] = '\0';

            if (strlen(msg.mtext) == 0) { // 빈 줄이면 다시 입력
                printf("입력> ");
                fflush(stdout);
                continue;
            }

            msg.mtype = send_type; // 상대방이 받을 타입으로 설정

            // msgsnd(큐ID, 버퍼, 크기, 플래그)
            if (msgsnd(qid, &msg, strlen(msg.mtext) + 1, 0) == -1) {
                perror("msgsnd 실패");
                exit(1);
            }

            if (strcmp(msg.mtext, "exit") == 0) {
                kill(pid, SIGKILL); // 자식(수신) 종료
                wait(NULL);
                break;
            }
            
            printf("입력> ");
            fflush(stdout);
        }
    }

    return 0;
}
