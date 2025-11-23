#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int fd_in, fd_out;
    ssize_t n_read;
    char buffer[BUF_SIZE];

    // 인자 개수 확인
    if (argc != 3) {
        fprintf(stderr, "사용법: %s <원본 파일> <대상 파일>\n", argv[0]);
        exit(1);
    }

    // 원본 파일 열기 (읽기 전용)
    fd_in = open(argv[1], O_RDONLY);
    if (fd_in == -1) {
        perror("원본 파일 열기 실패");
        exit(1);
    }

    // 대상 파일 열기 (쓰기 전용, 없으면 생성, 있으면 내용 지움, 권한 0644)
    fd_out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_out == -1) {
        perror("대상 파일 열기 실패");
        close(fd_in);
        exit(1);
    }

    // 데이터 읽어서 쓰기 (반복)
    while ((n_read = read(fd_in, buffer, BUF_SIZE)) > 0) {
        if (write(fd_out, buffer, n_read) != n_read) {
            perror("쓰기 오류");
            close(fd_in);
            close(fd_out);
            exit(1);
        }
    }

    if (n_read == -1) {
        perror("읽기 오류");
    }

    // 파일 닫기
    close(fd_in);
    close(fd_out);

    printf("파일 복사가 완료되었습니다.\n");
    return 0;
}
