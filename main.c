#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int checkNumber(int num) {
    int a = num / 100;
    int b = (num / 10) % 10;
    int c = num % 10;

    if (a < 1 || a > 9 || b < 1 || b > 9 || c < 1 || c > 9) {
        return 0;
    }

    if (a == b || b == c || a == c) {
        return 0;
    }

    return 1;
}

int main(void) {
    int answer[3];
    int guess[3];
    int input;
    int strike, ball;
    int attempts = 0;

    srand((unsigned int)time(NULL));

    for (int i = 0; i < 3; i++) {
        answer[i] = rand() % 9 + 1;

        for (int j = 0; j < i; j++) {
            if (answer[i] == answer[j]) {
                i--;
                break;
            }
        }
    }

    printf("================================\n");
    printf("       숫자 야구 게임\n");
    printf("================================\n");
    printf("1~9 사이의 서로 다른 숫자 3개를 맞혀보세요!\n");

    while (1) {
        printf("\n숫자 입력: ");

        if (scanf("%d", &input) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("숫자만 입력해주세요.\n");
            continue;
        }

        if (input < 100 || input > 999 || !checkNumber(input)) {
            printf("중복되지 않는 1~9 숫자 3개를 입력하세요.\n");
            continue;
        }

        guess[0] = input / 100;
        guess[1] = (input / 10) % 10;
        guess[2] = input % 10;

        strike = 0;
        ball = 0;
        attempts++;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (guess[i] == answer[j]) {
                    if (i == j) {
                        strike++;
                    } else {
                        ball++;
                    }
                }
            }
        }

        printf("%d 스트라이크, %d 볼\n", strike, ball);

        if (strike == 3) {
            printf("\n정답입니다!\n");
            printf("총 시도 횟수: %d회\n", attempts);
            break;
        }
    }

    return 0;
}
