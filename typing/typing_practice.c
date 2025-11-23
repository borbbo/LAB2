#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <sys/time.h>

int main() {
    int fd = 0; // 표준 입력 (stdin)
    struct termios init_attr, new_attr;
    char ch;
    int nread;
    
    // 연습할 문장들
    const char *sentences[] = {
        "Winter is comming!!!",
        "Linux system programming is fun.",
        "컴퓨터소프트웨어공학과 20223094 강보민입니다."
    };
    int num_sentences = sizeof(sentences) / sizeof(sentences[0]);

    // 1. 현재 터미널 속성 저장
    tcgetattr(fd, &init_attr);

    // 2. 비정규 모드 설정
    new_attr = init_attr;
    new_attr.c_lflag &= ~ICANON; // Canonical 모드 끔
    new_attr.c_lflag &= ~ECHO;   // Echo 끔
    new_attr.c_cc[VMIN] = 1;     // 최소 1문자 입력
    new_attr.c_cc[VTIME] = 0;

    // 3. 변경된 속성 적용
    if (tcsetattr(fd, TCSANOW, &new_attr) != 0) {
        fprintf(stderr, "터미널 속성 설정 실패\n");
        exit(1);
    }

    printf("\n=== 타자 연습 프로그램 (개선판) ===\n");
    printf("각 문장을 정확하게 입력하세요.\n"); 
    printf("(틀린 글자는 입력되지 않으며 오타 횟수만 증가합니다.)\n\n");

    int total_errors = 0;
    int total_chars = 0;
    struct timeval start_time, end_time;

    // 시작 시간 측정
    gettimeofday(&start_time, NULL);

    for (int i = 0; i < num_sentences; i++) {
        printf("문장 %d: %s\n", i + 1, sentences[i]);
        printf("입력: ");
        fflush(stdout);

        int len = strlen(sentences[i]);
        int cursor = 0;
        int errors = 0;

        // 문자 하나씩 입력 받기
        while (cursor < len) {
            nread = read(fd, &ch, 1);
            if (nread > 0) {
                // 입력한 문자가 원본과 일치하는지 확인
                if (ch == sentences[i][cursor]) {
                    write(1, &ch, 1); // 맞으면 화면에 출력
                    cursor++;         // 다음 문자로 이동
                } else {
                    // 틀리면 오타 카운트 증가 및 경고음 출력
                    // 커서(cursor)는 증가시키지 않으므로 제자리에 머뭄
                    write(1, "\a", 1); // 벨 소리
                    errors++;
                }
            }
        }
        
        printf("\n"); // 문장 완료 후 줄바꿈
        total_errors += errors;
        total_chars += len;
    }

    // 종료 시간 측정
    gettimeofday(&end_time, NULL);

    // 4. 터미널 속성 원상 복구
    tcsetattr(fd, TCSANOW, &init_attr);

    // 5. 결과 계산 및 출력
    double time_taken = (end_time.tv_sec - start_time.tv_sec) + 
                        (end_time.tv_usec - start_time.tv_usec) / 1000000.0;
    
    double wpm = (total_chars / 5.0) / (time_taken / 60.0);

    printf("\n=== 결과 ===\n");
    printf("총 소요 시간: %.2f 초\n", time_taken);
    printf("총 오타 횟수: %d\n", total_errors);
    printf("평균 분당 타자수(WPM): %.2f\n", wpm);

    return 0;
}
