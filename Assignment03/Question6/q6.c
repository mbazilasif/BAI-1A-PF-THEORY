//author: Bazil asif

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>
#include <errno.h>

typedef struct {
    unsigned long long sum, a, b;
} pair;

unsigned long long cube(unsigned long long x) { return x*x*x; }

int compare(const void *a, const void *b) {
    const pair *p = a, *q = b;
    if (p->sum != q->sum) return p->sum < q->sum ? -1 : 1;
    if (p->a != q->a) return p->a < q->a ? -1 : 1;
    return 0;
}

int main(int argc, char *argv[]) {
    char *end;
    if (argc != 2 || argv[1][0] == '-') {
        printf("usage: %s n\n",argv[0]); return 1;
    }
    errno = 0;
    unsigned long long n = strtoull(argv[1], &end, 10);
    if (errno || *end || n == 0) { printf("invalid n\n"); return 1; }
    unsigned long long bound = 16, printed = 0, last = 0;
    pair *items = NULL;
    while (printed < n) {
        // make sure both cubes and their sum fit in unsigned long long
        if (bound == ULLONG_MAX || (bound+1) > (ULLONG_MAX/2)/(bound+1)/(bound+1)) {
            printf("number range exceeded\n"); free(items); return 1;
        }
        if (bound > SIZE_MAX/(bound+1)) { free(items); return 1; }
        size_t count = (size_t)(bound*(bound+1)/2);
        if (count > SIZE_MAX/sizeof *items) { free(items); return 1; }
        pair *temp = realloc(items, count*sizeof *items);
        if (!temp) { printf("allocation failed\n"); free(items); return 1; }
        items = temp;
        size_t k = 0;
        for (unsigned long long a = 1; a <= bound; a++)
            for (unsigned long long b = a; b <= bound; b++)
                items[k++] = (pair){cube(a)+cube(b),a,b};
        qsort(items,count,sizeof *items,compare);
        // any pair outside this window has sum at least cube(bound+1)+1
        unsigned long long limit = cube(bound+1)+1;
        for (size_t i = 0; i < count && printed < n;) {
            if (items[i].sum >= limit) break;
            size_t j = i+1;
            while (j < count && items[j].sum == items[i].sum) j++;
            if (j-i >= 2 && items[i].sum > last) {
                printf("%llu. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
                    ++printed,items[i].sum,items[i].a,items[i].b,items[i+1].a,items[i+1].b);
                last = items[i].sum;
            }
            i = j;
        }
        if (printed < n) bound *= 2;
    }
    free(items);
    return 0;
}
