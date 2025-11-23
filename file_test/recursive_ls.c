#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

// 재귀적으로 디렉토리를 탐색하는 함수
void list_directory(const char *base_path) {
    DIR *dir;
    struct dirent *entry;
    char path[1024];
    struct stat statbuf;

    // 디렉토리 열기
    if (!(dir = opendir(base_path))) {
        return; // 열 수 없으면 반환 (권한 문제 등)
    }

    printf("\n%s:\n", base_path); // 현재 탐색 중인 디렉토리 이름 출력

    while ((entry = readdir(dir)) != NULL) {
        // "." (현재)와 ".." (상위) 디렉토리는 무한 루프 방지를 위해 건너뜀
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        // 전체 경로 생성 (부모디렉토리/현재파일)
        snprintf(path, sizeof(path), "%s/%s", base_path, entry->d_name);

        // 파일 정보를 가져옴 (lstat은 심볼릭 링크 자체의 정보를 가져옴)
        if (lstat(path, &statbuf) == -1) {
            continue;
        }

        // 파일 이름 출력
        printf("%s  ", entry->d_name);

        // 만약 디렉토리라면, 재귀 호출을 위해 따로 저장하거나 플래그를 둠
        // 여기서는 리스트를 다 출력하고 나서 재귀를 도는 방식이 ls -R과 비슷하지만,
        // 간단한 구현을 위해 발견 즉시 재귀함수를 호출하는 방식을 사용
        if (S_ISDIR(statbuf.st_mode)) {
            // 디렉토리인 경우 탐색
            // ls -R 스타일: 현재 디렉토리 파일 다 보여주고 -> 서브 디렉토리 내용 보여줌
        }
    }
    printf("\n"); // 줄바꿈

    // 디렉토리 포인터를 다시 처음으로 돌려서 하위 디렉토리 탐색 시작
    // (ls -R 처럼 보이게 하기 위함)
    rewinddir(dir);

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        snprintf(path, sizeof(path), "%s/%s", base_path, entry->d_name);
        if (lstat(path, &statbuf) == -1) continue;

        // 디렉토리이면 재귀 호출
        if (S_ISDIR(statbuf.st_mode)) {
            list_directory(path);
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    const char *start_path;

    if (argc < 2) {
        start_path = "."; // 인자가 없으면 현재 디렉토리부터
    } else {
        start_path = argv[1];
    }

    list_directory(start_path);

    return 0;
}
