//author: Bazil asif

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct { int type; float x, y; } dot;
typedef struct { int type; float x1, y1, x2, y2; } line;
typedef struct { int type; float x1, y1, x2, y2, x3, y3; } triangle;
typedef struct { int type; float x, y, side; } square;
typedef struct { int type; float x, y, width, height; } rectangle;

float distance(float x, float y, float a, float b) {
    return hypotf(x - a, y - b);
}

// property 0 is area, 1 is perimeter or length, 2 is distance from origin
// distance uses the first point or the anchor of the shape
float calculate_property(void *shape, int property) {
    if (!shape || property < 0 || property > 2) return -1;
    switch (*(int *)shape) {
        case 0: {
            dot *p = shape;
            return property == 2 ? distance(p->x, p->y, 0, 0) : 0;
        }
        case 1: {
            line *p = shape;
            if (property == 0) return 0;
            if (property == 1) return distance(p->x1, p->y1, p->x2, p->y2);
            return distance(p->x1, p->y1, 0, 0);
        }
        case 2: {
            triangle *p = shape;
            if (property == 0)
                return fabsf(p->x1*(p->y2-p->y3)+p->x2*(p->y3-p->y1)+p->x3*(p->y1-p->y2))/2;
            if (property == 1)
                return distance(p->x1,p->y1,p->x2,p->y2) + distance(p->x2,p->y2,p->x3,p->y3) + distance(p->x3,p->y3,p->x1,p->y1);
            return distance(p->x1,p->y1,0,0);
        }
        case 3: {
            square *p = shape;
            if (property == 0) return p->side * p->side;
            if (property == 1) return 4 * p->side;
            return distance(p->x,p->y,0,0);
        }
        case 4: {
            rectangle *p = shape;
            if (property == 0) return p->width * p->height;
            if (property == 1) return 2 * (p->width + p->height);
            return distance(p->x,p->y,0,0);
        }
    }
    return -1;
}

int main(void) {
    dot *a = malloc(sizeof *a);
    line *b = malloc(sizeof *b);
    triangle *c = malloc(sizeof *c);
    square *d = malloc(sizeof *d);
    rectangle *e = malloc(sizeof *e);
    void *shapes[] = {a,b,c,d,e};
    char *names[] = {"dot", "line", "triangle", "square", "rectangle"};
    for (int i = 0; i < 5; i++) {
        if (!shapes[i]) {
            for (int j = 0; j < 5; j++) free(shapes[j]);
            return 1;
        }
    }
    *a = (dot){0,3,4};
    *b = (line){1,0,0,3,4};
    *c = (triangle){2,0,0,4,0,0,3};
    *d = (square){3,1,2,5};
    *e = (rectangle){4,2,3,4,6};
    for (int i = 0; i < 5; i++) {
        printf("%s: area = %.2f, perimeter/length = %.2f, distance = %.2f\n",
            names[i], calculate_property(shapes[i],0), calculate_property(shapes[i],1),
            calculate_property(shapes[i],2));
        free(shapes[i]);
    }
    return 0;
}
