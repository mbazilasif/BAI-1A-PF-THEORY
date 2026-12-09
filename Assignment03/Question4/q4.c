//author: Bazil Asif

// hollow pentagon with n stars on each side including the corners.
// the top is at column 2*(n-1), and the widest row has 4*(n-1)+1 columns.
// the top slopes move two columns per row, and the bottom slopes move one.
#include <stdio.h>

int main(void) {
    int n;
    printf("enter an odd value of n: ");
    if (scanf("%d", &n) != 1 || n < 3 || n % 2 == 0 || n > 10001) {
        printf("invalid value\n"); return 1;
    }
    int center = 2 * (n - 1);
    int width = 2 * center;
    // print the upper two sloping sides
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= center + 2*i; j++) {
            if (j == center-2*i || j == center+2*i) printf("*");
            else printf(" ");
        }
        printf("\n");
    }
    // print lower slopes and the horizontal base
    for (int i = 1; i < n; i++) {
        for (int j = 0; j <= width-i; j++) {
            if (j == i || j == width-i || (i == n-1 && j >= i && (j-i)%2 == 0))
                printf("*");
            else printf(" ");
        }
        printf("\n");
    }
    return 0;
}
