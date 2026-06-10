#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define ROWS 24
#define COLS 80

typedef enum {CIRCLE, RECTANGLE, LINE, TRIANGLE} ShapeType;

typedef struct {
    int id;
    ShapeType type;
    int x1,y1,x2,y2,x3,y3,r;
} Shape;

char canvas[ROWS][COLS];
Shape shapes[100];
int shapeCount = 0;
int nextId = 1;

// Canvas functions
void initCanvas() {
    for(int i=0;i<ROWS;i++)
        for(int j=0;j<COLS;j++)
            canvas[i][j] = '_';
}

void plotPoint(int x,int y,char ch) {
    if(x>=0 && x<COLS && y>=0 && y<ROWS)
        canvas[y][x] = ch;
}

void displayCanvas() {
    for(int i=0;i<ROWS;i++) {
        for(int j=0;j<COLS;j++) printf("%c",canvas[i][j]);
        printf("\n");
    }
}

// Drawing functions
void drawLine(int x1,int y1,int x2,int y2,char ch) {
    int dx=x2-x1, dy=y2-y1;
    int steps = abs(dx)>abs(dy)?abs(dx):abs(dy);
    float Xinc=dx/(float)steps, Yinc=dy/(float)steps;
    float X=x1, Y=y1;
    for(int i=0;i<=steps;i++) {
        plotPoint((int)round(X),(int)round(Y),ch);
        X+=Xinc; Y+=Yinc;
    }
}

void drawRectangle(int x1,int y1,int x2,int y2,char ch) {
    drawLine(x1,y1,x2,y1,ch);
    drawLine(x1,y2,x2,y2,ch);
    drawLine(x1,y1,x1,y2,ch);
    drawLine(x2,y1,x2,y2,ch);
}

void drawCircle(int cx,int cy,int r,char ch) {
    for(int x=-r;x<=r;x++) {
        int y=(int)round(sqrt(r*r-x*x));
        plotPoint(cx+x,cy+y,ch);
        plotPoint(cx+x,cy-y,ch);
    }
}

void drawTriangle(int x1,int y1,int x2,int y2,int x3,int y3,char ch) {
    drawLine(x1,y1,x2,y2,ch);
    drawLine(x2,y2,x3,y3,ch);
    drawLine(x3,y3,x1,y1,ch);
}

// Render all shapes from list
void renderShapes() {
    initCanvas();
    for(int i=0;i<shapeCount;i++) {
        Shape s = shapes[i];
        switch(s.type) {
            case CIRCLE: drawCircle(s.x1,s.y1,s.r,'*'); break;
            case RECTANGLE: drawRectangle(s.x1,s.y1,s.x2,s.y2,'*'); break;
            case LINE: drawLine(s.x1,s.y1,s.x2,s.y2,'*'); break;
            case TRIANGLE: drawTriangle(s.x1,s.y1,s.x2,s.y2,s.x3,s.y3,'*'); break;
        }
    }
}

// Object management
void addShape(Shape s) {
    s.id = nextId++;
    shapes[shapeCount++] = s;
    renderShapes();
}

void deleteShape(int id) {
    for(int i=0;i<shapeCount;i++) {
        if(shapes[i].id==id) {
            for(int j=i;j<shapeCount-1;j++) shapes[j]=shapes[j+1];
            shapeCount--;
            break;
        }
    }
    renderShapes();
}

void modifyShape(int id, Shape newShape) {
    for(int i=0;i<shapeCount;i++) {
        if(shapes[i].id==id) {
            newShape.id = id;
            shapes[i] = newShape;
            break;
        }
    }
    renderShapes();
}

void listShapes() {
    printf("\nCurrent objects:\n");
    for(int i=0;i<shapeCount;i++) {
        Shape s = shapes[i];
        printf("ID %d: ", s.id);
        switch(s.type) {
            case CIRCLE: printf("Circle at (%d,%d) r=%d\n",s.x1,s.y1,s.r); break;
            case RECTANGLE: printf("Rectangle (%d,%d) to (%d,%d)\n",s.x1,s.y1,s.x2,s.y2); break;
            case LINE: printf("Line (%d,%d) to (%d,%d)\n",s.x1,s.y1,s.x2,s.y2); break;
            case TRIANGLE: printf("Triangle (%d,%d),(%d,%d),(%d,%d)\n",s.x1,s.y1,s.x2,s.y2,s.x3,s.y3); break;
        }
    }
}

int main() {
    int choice;
    initCanvas();
    while(1) {
        printf("\n--- 2D Graphics Editor ---\n");
        printf("Canvas size: %d x %d\n",COLS,ROWS);
        printf("1. Add object\n2. Delete object\n3. Modify object\n4. Display picture\n5. List objects\n0. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);
        if(choice==0) break;
        Shape s; int id;
        switch(choice) {
            case 1: {
                printf("Add object\n");
                printf("Choose type (1=circle, 2=rectangle, 3=line, 4=triangle): ");
                int t; scanf("%d",&t); 
                s.type = t-1;

                if(s.type==CIRCLE) {
                    printf("Enter center (x y) and radius: ");
                    scanf("%d %d %d",&s.x1,&s.y1,&s.r);
                } else if(s.type==RECTANGLE) {
                    printf("Enter top-left (x y) and bottom-right (x y): ");
                    scanf("%d %d %d %d",&s.x1,&s.y1,&s.x2,&s.y2);
                } else if(s.type==LINE) {
                    printf("Enter start (x y) and end (x y): ");
                    scanf("%d %d %d %d",&s.x1,&s.y1,&s.x2,&s.y2);
                } else {
                    printf("Enter three points (x1 y1 x2 y2 x3 y3): ");
                    scanf("%d %d %d %d %d %d",&s.x1,&s.y1,&s.x2,&s.y2,&s.x3,&s.y3);
                }
                addShape(s);
                break;
            }
            case 2: {
                listShapes();
                printf("Enter ID to delete: ");
                scanf("%d",&id);
                deleteShape(id);
                break;
            }
            case 3: {
                listShapes();
                printf("Enter ID to modify: ");
                scanf("%d",&id);
                printf("Enter new type (1=circle, 2=rectangle, 3=line, 4=triangle): ");
                int t; scanf("%d",&t); 
                s.type = t-1;

                if(s.type==CIRCLE) {
                    printf("Enter center (x y) and radius: ");
                    scanf("%d %d %d",&s.x1,&s.y1,&s.r);
                } else if(s.type==RECTANGLE) {
                    printf("Enter top-left (x y) and bottom-right (x y): ");
                    scanf("%d %d %d %d",&s.x1,&s.y1,&s.x2,&s.y2);
                } else if(s.type==LINE) {
                    printf("Enter start (x y) and end (x y): ");
                    scanf("%d %d %d %d",&s.x1,&s.y1,&s.x2,&s.y2);
                } else {
                    printf("Enter three points (x1 y1 x2 y2 x3 y3): ");
                    scanf("%d %d %d %d %d %d",&s.x1,&s.y1,&s.x2,&s.y2,&s.x3,&s.y3);
                }
                modifyShape(id,s);
                break;
            }
            case 4: {
                printf("Displaying canvas...\n");
                displayCanvas();
                break;
            }
            case 5: {
                listShapes();
                break;
            }
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}
