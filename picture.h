#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};
void line(Picture& img, int x1, int y1, int x2, int y2, int r, int g, int b);
void scale(Picture& img, int newW, int newH);
void crop(Picture& img, int startX, int startY, int newW, int newH);
void stretch(Picture& img, int newW, int newH);
bool loadBMP(Picture& img, char filename[]);
void stretch(Picture& img, int newW, int newH);
void frame(Picture& img, int thickness, int r, int g, int b);



// Required function names (students choose parameters)
/*

Must implement the following functions. Use your own judgement for deciding arguments and or return type

stretch
scale
crop
border
frame
mirror
text
shape
rectangle
circle
triangle
arc
line
read_number
tint
grey
red

*/
#endif // PICTURE_H