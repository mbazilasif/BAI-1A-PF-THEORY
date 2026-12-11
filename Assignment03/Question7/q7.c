//author: Bazil asif

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct { int type; double x, y; } dot;
typedef struct { int type; double x1, y1, x2, y2; } line;

// same type-tag dispatch as q3, using the double coordinates required here
float calculate_property(void *shape, int property) {
    if (!shape || property < 0 || property > 2) return -1;
    switch (*(int *)shape) {
        case 0: {
            dot *p = shape;
            return property == 2 ? hypot(p->x,p->y) : 0;
        }
        case 1: {
            line *p = shape;
            if (property == 0) return 0;
            if (property == 1) return hypot(p->x2-p->x1,p->y2-p->y1);
            return hypot(p->x1,p->y1);
        }
    }
    return -1;
}

int compare(const void *a, const void *b) {
    const dot *p = a, *q = b;
    if (p->x != q->x) return p->x < q->x ? -1 : 1;
    if (p->y != q->y) return p->y < q->y ? -1 : 1;
    return 0;
}

double cross(dot a, dot b, dot c) {
    return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
}

line *compute_convex_hull(const dot *points, int n, int *edge_count) {
    *edge_count = 0;
    if (n < 1) return NULL;
    dot *p = malloc((size_t)n*sizeof *p);
    dot *hull = malloc(2*(size_t)n*sizeof *hull);
    if (!p || !hull) { free(p); free(hull); return NULL; }
    for (int i = 0; i < n; i++) p[i] = points[i];
    qsort(p,n,sizeof *p,compare);
    // remove repeated points
    int m = 0;
    for (int i = 0; i < n; i++)
        if (m == 0 || compare(&p[i],&p[m-1]) != 0) p[m++] = p[i];
    if (m == 1) { free(p); free(hull); return calloc(1,sizeof(line)); }
    int k = 0;
    // build the lower boundary, removing right turns and collinear points
    for (int i = 0; i < m; i++) {
        while (k >= 2 && cross(hull[k-2],hull[k-1],p[i]) <= 0) k--;
        hull[k++] = p[i];
    }
    // build the upper boundary in reverse order
    int start = k+1;
    for (int i = m-2; i >= 0; i--) {
        while (k >= start && cross(hull[k-2],hull[k-1],p[i]) <= 0) k--;
        hull[k++] = p[i];
    }
    k--; // the first point was added again at the end
    line *edges = malloc((size_t)k*sizeof *edges);
    if (edges) {
        for (int i = 0; i < k; i++) {
            dot a = hull[i], b = hull[(i+1)%k];
            edges[i] = (line){1,a.x,a.y,b.x,b.y};
        }
        *edge_count = k;
    }
    free(p); free(hull);
    return edges;
}

int main(void) {
    FILE *file = fopen("points.txt","r");
    if (!file) { printf("cannot open points.txt\n"); return 1; }
    int n;
    if (fscanf(file,"%d",&n) != 1 || n < 3) { fclose(file); return 1; }
    dot *points = malloc((size_t)n*sizeof *points);
    if (!points) { fclose(file); return 1; }
    for (int i = 0; i < n; i++) {
        points[i].type = 0;
        if (fscanf(file," %lf , %lf",&points[i].x,&points[i].y) != 2 || !isfinite(points[i].x) || !isfinite(points[i].y)) {
            free(points); fclose(file); return 1;
        }
    }
    fclose(file);
    int count;
    line *edges = compute_convex_hull(points,n,&count);
    if (!edges) { free(points); return 1; }
    double perimeter = 0;
    for (int i = 0; i < count; i++) {
        float length = calculate_property(&edges[i],1);
        printf("edge %d: (%.4f, %.4f) to (%.4f, %.4f), length = %.4f\n",
            i+1,edges[i].x1,edges[i].y1,edges[i].x2,edges[i].y2,length);
        perimeter += length;
    }
    printf("total perimeter: %.4f\n",perimeter);
    free(points); free(edges);
    return 0;
}
