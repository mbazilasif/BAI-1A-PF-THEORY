//Author: Bazil Asif

// hollow star-like pattern with a central tip at column 2*(n-1).
// each horizontal arm contains n stars; the full width is 4*(n-1)+1.
// the lower section uses two outer slopes and two inner slopes.
#include <stdio.h>

int main(void) {
    int n;
    printf("enter an odd value of n: ");
    if (scanf("%d", &n) != 1 || n < 3 || n % 2 == 0 || n > 10001) {
        printf("invalid value\n"); return 1;
    }
    int center = 2*(n-1), width = 2*center;
    // print the top tip
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j <= center+i; j++)
            putchar(j == center-i || j == center+i ? '*' : ' ');
        putchar('\n');
    }
    // print both horizontal arms
    for (int j = 0; j <= width; j++)
        putchar(j < n || j > width-n ? '*' : ' ');
    putchar('\n');
    // the sides narrow towards the middle
    for (int i = 1; i < n; i++) {
        for (int j = 0; j <= width-i; j++)
            putchar(j == i || j == width-i ? '*' : ' ');
        putchar('\n');
    }
    // spread the outer sides and inner legs apart again
    for (int i = 1; i < n; i++) {
        int left = n-1-i, right = width-left;
        for (int j = 0; j <= right; j++) {
            int inner = i < n-1 && (j == center-(2*i-1) || j == center+(2*i-1));
            putchar(j == left || j == right || inner ? '*' : ' ');
        }
        putchar('\n');
    }
    return 0;
}
