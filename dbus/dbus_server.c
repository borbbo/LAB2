#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <systemd/sd-bus.h>

// 클라이언트가 호출할 "Hello" 메서드 구현
static int method_hello(sd_bus_message *m, void *userdata, sd_bus_error *ret_error) {
    const char *name;
    char response[256];
    int r;

    // 클라이언트가 보낸 문자열 인자("s") 읽기
    r = sd_bus_message_read(m, "s", &name);
    if (r < 0) {
        fprintf(stderr, "Failed to parse parameters: %s\n", strerror(-r));
        return r;
    }

    printf("Server: Received call from '%s'\n", name);

    // 응답 메시지 생성
    snprintf(response, sizeof(response), "Hello, %s! 이건 서버에서 보내는 알림이야!!", name);

    // 클라이언트에게 응답 보내기 (반환값 타입 "s")
    return sd_bus_reply_method_return(m, "s", response);
}

// vtable: 인터페이스 정의 (메서드, 속성, 시그널 등)
static const sd_bus_vtable my_vtable[] = {
    SD_BUS_VTABLE_START(0),
    // 메서드 정의: 이름, 입력타입, 출력타입, 핸들러함수, 플래그
    SD_BUS_METHOD("Hello", "s", "s", method_hello, SD_BUS_VTABLE_UNPRIVILEGED),
    SD_BUS_VTABLE_END
};

int main(int argc, char *argv[]) {
    sd_bus_slot *slot = NULL;
    sd_bus *bus = NULL;
    int r;

    // 1. 사용자 세션 버스(Session Bus)에 연결
    r = sd_bus_default_user(&bus);
    if (r < 0) {
        fprintf(stderr, "Failed to connect to user bus: %s\n", strerror(-r));
        goto finish;
    }

    // 2. 객체(Object) 등록: 경로, 인터페이스, vtable 연결
    r = sd_bus_add_object_vtable(bus,
                                 &slot,
                                 "/org/example/MyService",  // 객체 경로 (Object Path)
                                 "org.example.MyService",   // 인터페이스 이름
                                 my_vtable,
                                 NULL);
    if (r < 0) {
        fprintf(stderr, "Failed to issue method call: %s\n", strerror(-r));
        goto finish;
    }

    // 3. 서비스 이름(Bus Name) 요청 (이 이름을 통해 클라이언트가 찾음)
    r = sd_bus_request_name(bus, "org.example.MyService", 0);
    if (r < 0) {
        fprintf(stderr, "Failed to acquire service name: %s\n", strerror(-r));
        goto finish;
    }

    printf("Server: 'org.example.MyService' is running...\n");

    // 4. 이벤트 루프 실행 (요청 대기)
    for (;;) {
        // 버스 이벤트 처리
        r = sd_bus_process(bus, NULL);
        if (r < 0) {
            fprintf(stderr, "Failed to process bus: %s\n", strerror(-r));
            goto finish;
        }
        
        // 처리할 작업이 없으면 대기
        if (r > 0) continue;

        r = sd_bus_wait(bus, (uint64_t) -1);
        if (r < 0) {
            fprintf(stderr, "Failed to wait on bus: %s\n", strerror(-r));
            goto finish;
        }
    }

finish:
    sd_bus_slot_unref(slot);
    sd_bus_unref(bus);
    return r < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
