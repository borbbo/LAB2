#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
    DIR *dir;
    struct dirent *entry;
    const char *path;

    // 인자가 없으면 현재 디렉토리("."), 있으면 해당 디렉토리
    if (argc < 2) {
        path = ".";
    } else {
        path = argv[1];
    }

    // 1. 디렉토리 열기
    dir = opendir(path);
    if (dir == NULL) {
        perror("디렉토리 열기 실패");
        exit(1);
    }
    printf("디렉토리 '%s'의 내용을 출력합니다:\n\n", path);

    // 2. 디렉토리 항목 읽기 (반복)
    while ((entry = readdir(dir)) != NULL) {
        // i-node 번호와 파일 이름 출력
        // d_name은 파일 이름을 담고 있습니다.
        printf("[%lu] %s\n", entry->d_ino, entry->d_name);
    }

    // 3. 디렉토리 닫기
    closedir(dir);
    printf("\n디렉토리 읽기 완료.\n");

    return 0;
}
