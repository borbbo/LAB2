#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <signal.h>

#define MSG_KEY 12345  // 메시지 큐 고유 키 (임의 지정)
#define MAX_TEXT 512

// 메시지 구조체 정의 (필수: long mtype이 제일 앞에 있어야 함)
struct msg_buffer {
    long mtype;
    char mtext[MAX_TEXT];
};

int qid; // 메시지 큐 ID (전역 변수, 종료 시 삭제용)

// 종료 시 메시지 큐 삭제 
void cleanup(int signo) {
    printf("\n채팅을 종료합니다.\n");
    // 프로세스만 종료. 큐 삭제는 msgctl(qid, IPC_RMID, NULL) 사용
    exit(0);
}

int main(int argc, char *argv[]) {
    struct msg_buffer msg;
    pid_t pid;
    int my_type, target_type;

    if (argc != 2) {
        fprintf(stderr, "사용법: %s <사용자 타입 (1 또는 2)>\n", argv[0]);
        exit(1);
    }

    // 사용자 타입 설정 (1번 사용자와 2번 사용자)
    if (atoi(argv[1]) == 1) {
        my_type = 1;     // 나는 1번 타입으로 보냄
        target_type = 2; // 나는 2번 타입 메시지를 받음
        printf(">>> 사용자 1로 시작합니다. (상대방: 사용자 2)\n");
    } else {
        my_type = 2;     // 나는 2번 타입으로 보냄
        target_type = 1; // 나는 1번 타입 메시지를 받음
        printf(">>> 사용자 2로 시작합니다. (상대방: 사용자 1)\n");
    }

    // 1. 메시지 큐 생성 또는 연결
    // 0666: 읽기/쓰기 권한
    if ((qid = msgget(MSG_KEY, IPC_CREAT | 0666)) == -1) {
        perror("msgget 실패");
        exit(1);
    }

    // 시그널 핸들러 등록 (Ctrl+C로 종료 시 처리)
    signal(SIGINT, cleanup);

    // 2. 송신/수신을 위한 프로세스 분기
    pid = fork();

    if (pid < 0) {
        perror("fork 실패");
        exit(1);
    } else if (pid == 0) {
        // --- 자식 프로세스: 메시지 수신 담당 ---
        while (1) {
            // msgrcv(큐ID, 버퍼주소, 크기, 받을타입, 플래그)
            // target_type(상대방이 보낸 타입)만 골라서 수신
            if (msgrcv(qid, &msg, sizeof(msg.mtext), target_type, 0) == -1) {
                perror("msgrcv 실패");
                exit(1);
            }
            
            // "exit" 메시지를 받으면 종료
            if (strcmp(msg.mtext, "exit") == 0) {
                printf("\n[상대방이 나갔습니다.]\n");
                kill(getppid(), SIGINT); // 부모 프로세스(송신)도 종료시킴
                exit(0);
            }

            printf("\n[상대방]: %s\n입력> ", msg.mtext);
            fflush(stdout); // 버퍼 비우기 (입력 프롬프트 유지)
        }
    } else {
        // --- 부모 프로세스: 메시지 송신 담당 ---
        while (1) {
            printf("입력> ");
            if (fgets(msg.mtext, MAX_TEXT, stdin) == NULL) break;

            // 개행 문자 제거
            msg.mtext[strcspn(msg.mtext, "\n")] = '\0';

            if (strlen(msg.mtext) == 0) continue; // 빈 줄 무시

            msg.mtype = my_type; // 내 타입으로 설정해서 보냄

            // msgsnd(큐ID, 버퍼주소, 크기, 플래그)
            if (msgsnd(qid, &msg, strlen(msg.mtext) + 1, 0) == -1) {
                perror("msgsnd 실패");
                exit(1);
            }

            if (strcmp(msg.mtext, "exit") == 0) {
                kill(pid, SIGINT); // 자식 프로세스(수신) 종료
                break;
            }
        }
        // 메시지 큐 삭제는 하지 않음 (다른 사용자가 쓰고 있을 수 있으므로)
        // 필요하다면 별도의 관리 프로그램이나 ipcrm 명령어로 삭제
    }

    return 0;
}
