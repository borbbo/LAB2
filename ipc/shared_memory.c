#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

#define SHM_SIZE 1024  // 공유 메모리 크기

int main() {
    int shm_id;
    void *shm_addr;
    pid_t pid;

    // 1. 공유 메모리 생성 (IPC_PRIVATE: 부모-자식 간 전용)
    // 0666: 읽기/쓰기 권한
    shm_id = shmget(IPC_PRIVATE, SHM_SIZE, IPC_CREAT | 0666);
    if (shm_id == -1) {
        perror("공유 메모리 생성 실패");
        exit(1);
    }

    // 2. 프로세스 분기
    pid = fork();

    if (pid < 0) {
        perror("fork 실패");
        exit(1);
    } else if (pid > 0) {
        // --- 부모 프로세스 ---
        // 공유 메모리 연결 (Attach)
        shm_addr = shmat(shm_id, NULL, 0);
        if (shm_addr == (void *)-1) {
            perror("shmat 실패 (부모)");
            exit(1);
        }

        printf("[부모] 공유 메모리에 데이터를 씁니다...\n");
        strcpy((char *)shm_addr, "Shared Memory Test Data");
        
        // 연결 해제 (Detach)
        shmdt(shm_addr);
        
        wait(NULL); // 자식 종료 대기

        // 공유 메모리 삭제 (Remove)
        shmctl(shm_id, IPC_RMID, NULL);
        printf("[부모] 공유 메모리를 삭제했습니다.\n");

    } else {
        // --- 자식 프로세스 ---
        sleep(1); // 부모가 쓸 때까지 잠시 대기 (동기화용)

        // 공유 메모리 연결 (Attach)
        shm_addr = shmat(shm_id, NULL, 0);
        if (shm_addr == (void *)-1) {
            perror("shmat 실패 (자식)");
            exit(1);
        }

        printf("[자식] 공유 메모리에서 읽은 데이터: %s\n", (char *)shm_addr);

        // 연결 해제 (Detach)
        shmdt(shm_addr);
    }

    return 0;
}
