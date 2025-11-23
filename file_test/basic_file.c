#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define FILENAME "test_data.txt"
#define BUFFER_SIZE 1024

int main() {
    int fd;
    ssize_t bytes_written, bytes_read;
    char write_buf[] = "Hello, Linux System Programming!\nThis is file I/O practice.";
    char read_buf[BUFFER_SIZE];

    // 1. 파일 열기 (없으면 생성, 있으면 내용 비움)
    // O_RDWR: 읽기/쓰기 모드
    // O_CREAT: 파일이 없으면 생성
    // O_TRUNC: 파일이 있으면 내용을 모두 지움
    // 0644: 파일 권한 (소유자:rw-, 그룹:r--, 기타:r--)
    fd = open(FILENAME, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("파일 열기 실패");
        exit(1);
    }
    printf("'%s' 파일이 성공적으로 열렸습니다. (File Descriptor: %d)\n", FILENAME, fd);

    // 2. 파일에 내용 쓰기
    bytes_written = write(fd, write_buf, strlen(write_buf));
    if (bytes_written == -1) {
        perror("쓰기 실패");
        close(fd);
        exit(1);
    }
    printf("%ld 바이트를 파일에 썼습니다.\n", bytes_written);

    // 3. 파일 포인터 이동 (lseek)
    // 쓰기 작업 후 포인터가 파일 끝에 있으므로, 읽기를 위해 맨 앞으로 이동
    if (lseek(fd, 0, SEEK_SET) == -1) {
        perror("lseek 실패");
        close(fd);
        exit(1);
    }

    // 4. 파일 내용 읽기
    memset(read_buf, 0, BUFFER_SIZE); // 버퍼 초기화
    bytes_read = read(fd, read_buf, BUFFER_SIZE);
    if (bytes_read == -1) {
        perror("읽기 실패");
        close(fd);
        exit(1);
    }

    printf("\n--- 파일에서 읽은 내용 ---\n");
    printf("%s\n", read_buf);
    printf("------------------------\n");

    // 5. 파일 닫기
    if (close(fd) == -1) {
        perror("파일 닫기 실패");
        exit(1);
    }
    printf("파일을 닫았습니다.\n");

    return 0;
}
