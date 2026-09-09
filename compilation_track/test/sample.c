#include <stdio.h>

int main() {
    int a , b;
    a = 10;
    b = 100;
    printf("%d\n", a);
    for (int i = 0; i < 10; i++) {
        a = a + b;
        b += 10;
    }
    printf("%d\n", a);
    printf("%d\n", b);
    return 0;
}

