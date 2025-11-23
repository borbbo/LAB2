use std::io;

// 사용자로부터 한 줄을 입력받아 공백으로 분리된 숫자들을 벡터(Vec<i32>)로 반환하는 함수
fn get_input_vec() -> Vec<i32> {
    let mut input = String::new();
    io::stdin().read_line(&mut input).expect("입력 실패");

    input
        .trim()
        .split_whitespace() // 공백 기준으로 문자열 분리
        .map(|x| x.parse().expect("숫자만 입력해야 합니다")) // 각 문자열을 숫자로 변환
        .collect() // 결과를 Vec<i32>로 수집
}

// 지정된 크기(rows x cols)만큼 사용자 입력을 받아 2차원 행렬(Vec<Vec<i32>>)을 만드는 함수
fn create_matrix(rows: usize, cols: usize, name: &str) -> Vec<Vec<i32>> {
    println!("{} 행렬의 원소를 입력하세요 ({}x{}):", name, rows, cols);
    let mut matrix = Vec::with_capacity(rows); // 효율을 위해 행 개수만큼 미리 용량 확보

    for i in 0..rows {
        println!("{}행의 숫자 {}개를 공백으로 구분하여 입력하세요:", i + 1, cols);
        loop {
            let row = get_input_vec();
            if row.len() == cols {
                matrix.push(row); // 입력된 한 행을 행렬에 추가
                break;
            } else {
                println!("경고: 정확히 {}개의 숫자를 입력해야 합니다. 다시 입력하세요.", cols);
            }
        }
    }
    matrix
}

fn main() {
    // 1. 행렬 크기 입력 받기
    println!("만들고자 하는 행렬의 크기를 입력하세요 (행 열): ");
    let size = get_input_vec();
    if size.len() != 2 {
        panic!("오류: 행과 열의 크기, 두 개의 숫자만 입력해야 합니다.");
    }
    let rows = size[0] as usize;
    let cols = size[1] as usize;

    // 2. 두 개의 행렬(A, B) 생성 및 데이터 입력
    let matrix_a = create_matrix(rows, cols, "A");
    let matrix_b = create_matrix(rows, cols, "B");

    // 3. 행렬 덧셈 수행
    // 결과 행렬을 위한 메모리 할당 (초기값 0으로 채움)
    let mut result_matrix = vec![vec![0; cols]; rows];

    for i in 0..rows {
        for j in 0..cols {
            // 같은 위치의 원소끼리 더함
            result_matrix[i][j] = matrix_a[i][j] + matrix_b[i][j];
        }
    }

    // 4. 결과 출력
    println!("\n=== 행렬 덧셈 결과 ===");
    for row in result_matrix {
        for val in row {
            print!("{} ", val);
        }
        println!(); // 한 행 출력이 끝나면 줄바꿈
    }
}
