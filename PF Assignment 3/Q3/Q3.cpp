#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int type;
    float x, y;
} Dot;

typedef struct {
    int type;
    float x1, y1, x2, y2;
} Line;

typedef struct {
    int type;
    float x1, y1, x2, y2, x3, y3;
} Triangle;

typedef struct {
    int type;
    float x, y, side;
} Square;

typedef struct {
    int type;
    float x, y, width, height;
} Rectangle;

float point_dist(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

float calculateProperty(void *shapePtr, int propertyType) {
    int kind = *(int *)shapePtr;

    switch (kind) {
        case 0: {
            Dot *p = (Dot *)shapePtr;
            if (propertyType == 1) return 0.0;
            if (propertyType == 2) return 0.0;
            if (propertyType == 3) return point_dist(p->x, p->y, 0.0, 0.0);
            break;
        }
        case 1: {
            Line *ln = (Line *)shapePtr;
            if (propertyType == 1) return 0.0;
            if (propertyType == 2) return point_dist(ln->x1, ln->y1, ln->x2, ln->y2);
            if (propertyType == 3) {
                float d_start = point_dist(ln->x1, ln->y1, 0.0, 0.0);
                float d_end = point_dist(ln->x2, ln->y2, 0.0, 0.0);
                if (d_start < d_end) return d_start;
                else return d_end;
            }
            break;
        }
        case 2: {
            Triangle *tri = (Triangle *)shapePtr;
            if (propertyType == 1) {
                float val = 0.5 * fabs(tri->x1 * (tri->y2 - tri->y3) +
                                       tri->x2 * (tri->y3 - tri->y1) +
                                       tri->x3 * (tri->y1 - tri->y2));
                return val;
            }
            if (propertyType == 2) {
                float e1 = point_dist(tri->x1, tri->y1, tri->x2, tri->y2);
                float e2 = point_dist(tri->x2, tri->y2, tri->x3, tri->y3);
                float e3 = point_dist(tri->x3, tri->y3, tri->x1, tri->y1);
                return e1 + e2 + e3;
            }
            if (propertyType == 3) {
                float mid_x = (tri->x1 + tri->x2 + tri->x3) / 3.0;
                float mid_y = (tri->y1 + tri->y2 + tri->y3) / 3.0;
                return point_dist(mid_x, mid_y, 0.0, 0.0);
            }
            break;
        }
        case 3: {
            Square *sq = (Square *)shapePtr;
            if (propertyType == 1) return sq->side * sq->side;
            if (propertyType == 2) return 4.0 * sq->side;
            if (propertyType == 3) return point_dist(sq->x, sq->y, 0.0, 0.0);
            break;
        }
        case 4: {
            Rectangle *rect = (Rectangle *)shapePtr;
            if (propertyType == 1) return rect->width * rect->height;
            if (propertyType == 2) return 2.0 * (rect->width + rect->height);
            if (propertyType == 3) return point_dist(rect->x, rect->y, 0.0, 0.0);
            break;
        }
    }
    return 0.0;
}

int main() {
    Dot *dot = (Dot *)malloc(sizeof(Dot));
    dot->type = 0;
    dot->x = 3.0;
    dot->y = 4.0;

    Line *line = (Line *)malloc(sizeof(Line));
    line->type = 1;
    line->x1 = 0.0;
    line->y1 = 0.0;
    line->x2 = 6.0;
    line->y2 = 8.0;

    Triangle *tri = (Triangle *)malloc(sizeof(Triangle));
    tri->type = 2;
    tri->x1 = 0.0;
    tri->y1 = 0.0;
    tri->x2 = 4.0;
    tri->y2 = 0.0;
    tri->x3 = 0.0;
    tri->y3 = 3.0;

    Square *sq = (Square *)malloc(sizeof(Square));
    sq->type = 3;
    sq->x = 1.0;
    sq->y = 1.0;
    sq->side = 5.0;

    Rectangle *rect = (Rectangle *)malloc(sizeof(Rectangle));
    rect->type = 4;
    rect->x = 2.0;
    rect->y = 2.0;
    rect->width = 6.0;
    rect->height = 3.0;

    void *shapes[5];
    shapes[0] = dot;
    shapes[1] = line;
    shapes[2] = tri;
    shapes[3] = sq;
    shapes[4] = rect;

    char *names[5] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};
    int i;

    for (i = 0; i < 5; i++) {
        printf("%s -> Area: %.2f | Perimeter: %.2f | Origin Dist: %.2f\n",
               names[i],
               calculateProperty(shapes[i], 1),
               calculateProperty(shapes[i], 2),
               calculateProperty(shapes[i], 3));
    }

    for (i = 0; i < 5; i++) {
        free(shapes[i]);
    }

    return 0;
}
