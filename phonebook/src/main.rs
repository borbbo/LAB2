use std::collections::HashMap;
use std::io;

fn main() {
    // 1. HashMap 생성
    // Key는 이름(String), Value는 전화번호(String)로 저장
    let mut phonebook: HashMap<String, String> = HashMap::new();

    println!("=== 전화번호부 프로그램 ===");

    loop {
        // 메뉴 출력
        println!("\n원하는 기능을 선택하세요:");
        println!("1. 전화번호 추가");
        println!("2. 전화번호 검색");
        println!("3. 종료");
        print!("입력> ");
        
        // 화면 출력을 즉시 반영하기 위해 flush 
        use std::io::Write;
        io::stdout().flush().unwrap();

        let mut choice = String::new();
        io::stdin().read_line(&mut choice).expect("입력 실패");
        
        match choice.trim() {
            "1" => {
                // --- 전화번호 추가 로직 ---
                println!("이름을 입력하세요:");
                let name = read_input();
                
                println!("전화번호를 입력하세요:");
                let number = read_input();

                // HashMap에 데이터 삽입 (insert)
                // String 타입을 소유권과 함께 넘겨줍니다.
                phonebook.insert(name, number);
                println!("저장되었습니다.");
            }
            "2" => {
                // --- 전화번호 검색 로직 ---
                println!("검색할 이름을 입력하세요:");
                let search_name = read_input();

                // HashMap에서 데이터 조회 (get)
                // get 메소드는 키에 해당하는 값이 있으면 Some(&값), 없으면 None을 반환
                match phonebook.get(&search_name) {
                    Some(number) => println!("=> {}의 전화번호: {}", search_name, number),
                    None => println!("=> '{}'님은 전화번호부에 없습니다.", search_name),
                }
            }
            "3" => {
                println!("프로그램을 종료합니다.");
                break;
            }
            _ => {
                println!("잘못된 입력입니다. 1, 2, 3 중에서 선택해주세요.");
            }
        }
    }
}

// 사용자 입력을 편하게 받기 위한 헬퍼 함수
fn read_input() -> String {
    let mut input = String::new();
    io::stdin().read_line(&mut input).expect("입력 읽기 실패");
    input.trim().to_string() // 공백 제거 후 String으로 반환
}

