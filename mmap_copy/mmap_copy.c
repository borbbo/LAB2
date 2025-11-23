#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
    int src_fd, dst_fd;
    char *src_ptr, *dst_ptr;
    struct stat statbuf;

    if (argc != 3) {
        fprintf(stderr, "사용법: %s <원본 파일> <대상 파일>\n", argv[0]);
        exit(1);
    }

    // 1. 원본 파일 열기 (읽기 전용)
    if ((src_fd = open(argv[1], O_RDONLY)) < 0) {
        perror("원본 파일 열기 실패");
        exit(1);
    }

    // 2. 원본 파일 크기 확인 (fstat)
    if (fstat(src_fd, &statbuf) < 0) {
        perror("fstat 실패");
        exit(1);
    }

    // 빈 파일이면 복사할 것이 없으므로 종료
    if (statbuf.st_size == 0) {
        close(src_fd);
        // 대상 파일만 생성하고 종료 (touch 효과)
        dst_fd = open(argv[2], O_RDWR | O_CREAT | O_TRUNC, 0644);
        if (dst_fd >= 0) close(dst_fd);
        exit(0);
    }

    // 3. 대상 파일 열기 (읽기/쓰기 모드, 생성, 초기화)
    // mmap으로 쓰려면 O_RDWR 권한이 필요함
    if ((dst_fd = open(argv[2], O_RDWR | O_CREAT | O_TRUNC, 0644)) < 0) {
        perror("대상 파일 열기 실패");
        exit(1);
    }

    // 4. 대상 파일 크기 설정 (ftruncate)
    // 중요: mmap을 하려면 파일이 실제로 그만큼의 공간을 차지하고 있어야 함
    if (ftruncate(dst_fd, statbuf.st_size) < 0) {
        perror("ftruncate 실패");
        exit(1);
    }

    // 5. 원본 파일 메모리 매핑 (읽기 전용)
    // mmap(시작주소, 길이, 보호모드, 플래그, 파일기술자, 오프셋)
    src_ptr = mmap(NULL, statbuf.st_size, PROT_READ, MAP_SHARED, src_fd, 0);
    if (src_ptr == MAP_FAILED) {
        perror("원본 mmap 실패");
        exit(1);
    }

    // 6. 대상 파일 메모리 매핑 (읽기/쓰기)
    dst_ptr = mmap(NULL, statbuf.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, dst_fd, 0);
    if (dst_ptr == MAP_FAILED) {
        perror("대상 mmap 실패");
        exit(1);
    }

    // 7. 메모리 복사 (실제 파일 복사가 일어나는 부분)
    // 마치 배열 복사하듯이 파일 내용을 복사함
    memcpy(dst_ptr, src_ptr, statbuf.st_size);

    // 8. 정리 작업 (매핑 해제 및 파일 닫기)
    munmap(src_ptr, statbuf.st_size);
    munmap(dst_ptr, statbuf.st_size);

    close(src_fd);
    close(dst_fd);

    printf("파일 복사가 완료되었습니다.\n");

    return 0;
}
