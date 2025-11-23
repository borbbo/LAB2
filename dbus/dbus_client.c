#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <systemd/sd-bus.h>

int main(int argc, char *argv[]) {
    sd_bus_error error = SD_BUS_ERROR_NULL;
    sd_bus_message *m = NULL;
    sd_bus *bus = NULL;
    const char *response;
    char *name = "Guest"; // 기본값
    int r;

    if (argc > 1) name = argv[1];

    // 1. 사용자 세션 버스 연결
    r = sd_bus_default_user(&bus);
    if (r < 0) {
        fprintf(stderr, "Failed to connect to user bus: %s\n", strerror(-r));
        goto finish;
    }

    // 2. 메서드 호출 (동기 방식)
    // sd_bus_call_method(버스, 서비스이름, 객체경로, 인터페이스, 메서드, 에러, 메시지, 입력타입, 인자...)
    r = sd_bus_call_method(bus,
                           "org.example.MyService",      // 대상 서비스 이름
                           "/org/example/MyService",     // 대상 객체 경로
                           "org.example.MyService",      // 인터페이스 이름
                           "Hello",                      // 메서드 이름
                           &error,                       // 에러 리턴값 저장소
                           &m,                           // 응답 메시지 저장소
                           "s",                          // 입력 인자 타입 (String)
                           name);                        // 실제 인자 값

    if (r < 0) {
        fprintf(stderr, "Failed to issue method call: %s\n", error.message);
        goto finish;
    }

    // 3. 응답 메시지 파싱
    r = sd_bus_message_read(m, "s", &response);
    if (r < 0) {
        fprintf(stderr, "Failed to parse response message: %s\n", strerror(-r));
        goto finish;
    }

    printf("Client: Response from server -> '%s'\n", response);

finish:
    sd_bus_error_free(&error);
    sd_bus_message_unref(m);
    sd_bus_unref(bus);

    return r < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
