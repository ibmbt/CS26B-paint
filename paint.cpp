    #include "picture.h"
    #include "helper.h"
    #include <iostream>
    #include <cstdlib>
    #include<fstream>
    #include<cmath>//modrn version of math.h



    using namespace std;

    Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
    Picture originalImg;

    int startX, startY, endX, endY;//global veriables for the cordinates 

    // the intailization of the funtionalities 
    
    const int LINE = 0;
    const int BRUSH = 1;
    const int SCALE = 2;
   
    const int RECTANGLE = 3;
    const int CIRCLE = 4;
    const int TRIANGLE = 5;
    const int ARC = 6;
    
    const int TEXT = 7;

    const int CROP = 8;
    const int STRETCH = 9;
    const int FRAME = 10;
    const int BORDER = 11;
    const int MIRROR = 12;

    const int TINT = 13;
    const int GREY = 14;
    const int RED = 15;

    int selectedColor = 0;
    int selectedTool = BRUSH;
    bool lineStarted = false;
    

    const int FILL = 16;
    //*********************
    //FOR CROP FIUUNCTION
    bool cropMode = false;
    bool cropDragging = false;
    bool cropReady = false;

    int cropStartX, cropStartY;
    int cropEndX, cropEndY;
    //**********************

    //************************
    //for text typing 
    

    bool textStarted = false;
    int textX, textY;
    //***************************



    /*******************************/
    bool shapeStarted = false;
    int triangleStep = 0;
    //*****************************/



    //*******************
    //for read(will linked it in the brush size )
    int brushSize = 5;
    char numberText[10] = "";
    int numberCount = 0;
    bool sizeInput = false;
    //********************



    int colors[9][3] = {
        { 0, 0, 0 },       // Black
        { 255, 0, 0 },     // Red
        { 0, 255, 0 },     // Green
        { 0, 0, 255 },     // Blue
        { 255, 255, 0 },   // Yellow
        { 255, 255, 255 }, // White
        { 255, 165, 0 },   // Orange
        { 128, 0, 128 },   // Purple
        { 255, 105, 180 }  // Pink
    };


    void line(Picture& img, int x1, int y1, int x2, int y2,int r, int g, int b)
    {
        int dx = x2 - x1;
        int dy = y2 - y1;

        int steps = abs(dx);

        if (abs(dy) > steps)
            steps = abs(dy);

        int i = 0;

        while (i <= steps)
        {
            int x = x1 + i * dx / (steps + (steps == 0));
            int y = y1 + i * dy / (steps + (steps == 0));

            if (x >= 0 && x < img.W && y >= 0 && y < img.H)
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }

            i++;
        }
    }

    void scale(Picture& img, int newW, int newH)
    {
        if (newW <= 0 || newH <= 0 || newW > 1000 || newH > 1000)
            return;

        static Picture temp;

        int y = 0;

        while (y < newH)
        {
            int x = 0;

            while (x < newW)
            {
                int oldX = x * img.W / newW;
                int oldY = y * img.H / newH;

                temp.pic[y][x][0] = img.pic[oldY][oldX][0];
                temp.pic[y][x][1] = img.pic[oldY][oldX][1];
                temp.pic[y][x][2] = img.pic[oldY][oldX][2];

                x++;
            }

            y++;
        }

        img.W = newW;
        img.H = newH;

        y = 0;

        while (y < newH)
        {
            int x = 0;

            while (x < newW)
            {
                img.pic[y][x][0] = temp.pic[y][x][0];
                img.pic[y][x][1] = temp.pic[y][x][1];
                img.pic[y][x][2] = temp.pic[y][x][2];

                x++;
            }

            y++;
        }
    }

    void crop(Picture& img, int startX, int startY, int newW, int newH)
    {
        if (startX < 0 || startY < 0 || newW <= 0 || newH <= 0 || startX + newW > img.W ||startY + newH > img.H)
        {
            cout << "image deminsion prob";
            return;
        }

        static Picture temp;

        int y = 0;

        while (y < newH)
        {
            int x = 0;

            while (x < newW)
            {
                temp.pic[y][x][0] = img.pic[startY + y][startX + x][0];
                temp.pic[y][x][1] = img.pic[startY + y][startX + x][1];
                temp.pic[y][x][2] = img.pic[startY + y][startX + x][2];

                x++;
            }

            y++;
        }

        img.W = newW;
        img.H = newH;

        y = 0;

        while (y < newH)
        {
            int x = 0;

            while (x < newW)
            {
                img.pic[y][x][0] = temp.pic[y][x][0];
                img.pic[y][x][1] = temp.pic[y][x][1];
                img.pic[y][x][2] = temp.pic[y][x][2];

                x++;
            }

            y++;
        }
    }

    void stretch(Picture& img, int newW, int newH)
    {
        if (newW <= 0 || newH <= 0 ||newW > 1000 || newH > 1000)
        {
            return;
        }

        static Picture temp;

        int y = 0;

        while (y < newH)
        {
            int x = 0;

            while (x < newW)
            {
                int oldX = x * img.W / newW;
                int oldY = y * img.H / newH;

                temp.pic[y][x][0] = img.pic[oldY][oldX][0];
                temp.pic[y][x][1] = img.pic[oldY][oldX][1];
                temp.pic[y][x][2] = img.pic[oldY][oldX][2];

                x++;
            }

            y++;
        }

        img.W = newW;
        img.H = newH;

        y = 0;

        while (y < newH)
        {
            int x = 0;

            while (x < newW)
            {
                img.pic[y][x][0] = temp.pic[y][x][0];
                img.pic[y][x][1] = temp.pic[y][x][1];
                img.pic[y][x][2] = temp.pic[y][x][2];

                x++;
            }

            y++;
        }
    }

    void border(Picture& img, int thickness, int r, int g, int b)
    {
        if (thickness <= 0)
        {
            cout << "ERROR: invalid thickness\n";
            return;
        }

        int y = 0;

        while (y < img.H)
        {
            int x = 0;

            while (x < img.W)
            {
                if (x < thickness || x >= img.W - thickness ||
                    y < thickness || y >= img.H - thickness)
                {
                    img.pic[y][x][0] = r;
                    img.pic[y][x][1] = g;
                    img.pic[y][x][2] = b;
                }

                x++;
            }

            y++;
        }
    }

    void frame(Picture& img, int thickness, int r, int g, int b)
    {
        int newW = img.W + thickness * 2;
        int newH = img.H + thickness * 2;

        if (thickness <= 0 || newW > 1000 || newH > 1000)
        {
            cout << "ERROR: invalid frame dimensions\n";
            return;
        }

        Picture* temp = new Picture;

        int y = 0;

        while (y < newH)
        {
            int x = 0;

            while (x < newW)
            {
                temp->pic[y][x][0] = r;
                temp->pic[y][x][1] = g;
                temp->pic[y][x][2] = b;

                x++;
            }

            y++;
        }

        y = 0;

        while (y < img.H)
        {
            int x = 0;

            while (x < img.W)
            {
                temp->pic[y + thickness][x + thickness][0] = img.pic[y][x][0];
                temp->pic[y + thickness][x + thickness][1] = img.pic[y][x][1];
                temp->pic[y + thickness][x + thickness][2] = img.pic[y][x][2];

                x++;
            }

            y++;
        }

        y = 0;

        while (y < newH)
        {
            int x = 0;

            while (x < newW)
            {
                img.pic[y][x][0] = temp->pic[y][x][0];
                img.pic[y][x][1] = temp->pic[y][x][1];
                img.pic[y][x][2] = temp->pic[y][x][2];

                x++;
            }

            y++;
        }

        img.W = newW;
        img.H = newH;

        delete temp;
    }

    void mirror(Picture& img)
    {
        int y = 0;

        while (y < img.H)
        {
            int x = 0;

            while (x < img.W / 2)
            {
                int oppositeX = img.W - 1 - x;

                int c = 0;

                while (c < 3)
                {
                    int temp = img.pic[y][x][c];

                    img.pic[y][x][c] = img.pic[y][oppositeX][c];

                    img.pic[y][oppositeX][c] = temp;

                    c++;
                }

                x++;
            }

            y++;
        }
    }


    bool loadBMP(Picture& img, char filename[])
    {
        ifstream file(filename, ios::binary);

        if (!file)
            return false;

        char header[54];
        file.read(header, 54);

        if (header[0] != 'B' || header[1] != 'M')
            return false;

        int width = *(int*)&header[18];
        int height = *(int*)&header[22];

        if (width <= 0 || width > 1000 ||
            height == 0 || height > 1000 || height < -1000)
            return false;

        if (*(short*)&header[28] != 24 ||
            *(int*)&header[30] != 0)
            return false;

        int start = *(int*)&header[10];

        int rowSize = (width * 3 + 3) / 4 * 4;

        char row[3000];

        file.seekg(start);

        img.W = width;

        if (height < 0)
            img.H = -height;
        else
            img.H = height;

        int y = 0;

        while (y < img.H)
        {
            file.read(row, rowSize);

            if (!file)
                return false;

            int actualY = y;

            if (height > 0)
                actualY = img.H - 1 - y;

            int x = 0;

            while (x < img.W)
            {
                img.pic[actualY][x][0] = (unsigned char)row[x * 3 + 2];
                img.pic[actualY][x][1] = (unsigned char)row[x * 3 + 1];
                img.pic[actualY][x][2] = (unsigned char)row[x * 3];

                x++;
            }

            y++;
        }

        return true;
    }


    void text(Picture& img, int x, int y, const char message[], int size, int r, int g, int b)
    {
        const char font[26][7][6] =
        {
            { "01110","10001","10001","11111","10001","10001","10001" }, // A
            { "11110","10001","10001","11110","10001","10001","11110" }, // B
            { "01111","10000","10000","10000","10000","10000","01111" }, // C
            { "11110","10001","10001","10001","10001","10001","11110" }, // D
            { "11111","10000","10000","11110","10000","10000","11111" }, // E
            { "11111","10000","10000","11110","10000","10000","10000" }, // F
            { "01111","10000","10000","10111","10001","10001","01111" }, // G
            { "10001","10001","10001","11111","10001","10001","10001" }, // H
            { "11111","00100","00100","00100","00100","00100","11111" }, // I
            { "00111","00010","00010","00010","10010","10010","01100" }, // J
            { "10001","10010","10100","11000","10100","10010","10001" }, // K
            { "10000","10000","10000","10000","10000","10000","11111" }, // L
            { "10001","11011","10101","10101","10001","10001","10001" }, // M
            { "10001","11001","10101","10011","10001","10001","10001" }, // N
            { "01110","10001","10001","10001","10001","10001","01110" }, // O
            { "11110","10001","10001","11110","10000","10000","10000" }, // P
            { "01110","10001","10001","10001","10101","10010","01101" }, // Q
            { "11110","10001","10001","11110","10100","10010","10001" }, // R
            { "01111","10000","10000","01110","00001","00001","11110" }, // S
            { "11111","00100","00100","00100","00100","00100","00100" }, // T
            { "10001","10001","10001","10001","10001","10001","01110" }, // U
            { "10001","10001","10001","10001","10001","01010","00100" }, // V
            { "10001","10001","10001","10101","10101","10101","01010" }, // W
            { "10001","10001","01010","00100","01010","10001","10001" }, // X
            { "10001","10001","01010","00100","00100","00100","00100" }, // Y
            { "11111","00001","00010","00100","01000","10000","11111" }  // Z
        };

        if (size <= 0)
        {
            cout << "ERROR: invalid text size\n";
            return;
        }

        int i = 0;

        while (message[i] != '\0')
        {
            char ch = message[i];

            if (ch >= 'a' && ch <= 'z')
                ch = ch - 32;

            if (ch >= 'A' && ch <= 'Z')
            {
                int letter = ch - 'A';

                int row = 0;

                while (row < 7)
                {
                    int col = 0;

                    while (col < 5)
                    {
                        if (font[letter][row][col] == '1')
                        {
                            int dy = 0;

                            while (dy < size)
                            {
                                int px = x + col * size;
                                int py = y + row * size + dy;

                                line(img, px, py, px + size - 1, py,
                                    r, g, b);

                                dy++;
                            }
                        }

                        col++;
                    }

                    row++;
                }
            }

            x = x + 6 * size;
            i++;
        }
    }


    void putPixel(Picture& img, int x, int y, int r, int g, int b)
    {
        if (x >= 0 && x < img.W && y >= 0 && y < img.H)
        {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
        }
    }

    void rectangle(Picture& img, int x1, int y1, int x2, int y2,int r, int g, int b)
    {
        line(img, x1, y1, x2, y1, r, g, b);
        line(img, x2, y1, x2, y2, r, g, b);
        line(img, x2, y2, x1, y2, r, g, b);
        line(img, x1, y2, x1, y1, r, g, b);
    }

    void circle(Picture& img, int cx, int cy, int radius, int r, int g, int b)
    {
        int x = radius;
        int y = 0;
        int decision = 1 - radius;

        while (x >= y)
        {
            putPixel(img, cx + x, cy + y, r, g, b);
            putPixel(img, cx - x, cy + y, r, g, b);
            putPixel(img, cx + x, cy - y, r, g, b);
            putPixel(img, cx - x, cy - y, r, g, b);

            putPixel(img, cx + y, cy + x, r, g, b);
            putPixel(img, cx - y, cy + x, r, g, b);
            putPixel(img, cx + y, cy - x, r, g, b);
            putPixel(img, cx - y, cy - x, r, g, b);

            y++;

            if (decision <= 0)
                decision += 2 * y + 1;
            else
            {
                x--;
                decision += 2 * (y - x) + 1;
            }
        }
    }

    void triangle(Picture& img, int x1, int y1, int x2, int y2,int x3, int y3, int r, int g, int b)
    {
        line(img, x1, y1, x2, y2, r, g, b);
        line(img, x2, y2, x3, y3, r, g, b);
        line(img, x3, y3, x1, y1, r, g, b);
    }

    void arc(Picture& img, int cx, int cy, int radius, int r, int g, int b)
    {
        int x = -radius;

        while (x <= radius)
        {
            int y = sqrt(radius * radius - x * x);

            line(img, cx + x, cy - y,
                cx + x, cy - y, r, g, b);

            x++;
        }
    }

    int read_number(char numberText[])
    {
        int number = 0;
        int i = 0;

        while (numberText[i] != '\0')
        {
            if (numberText[i] < '0' || numberText[i] > '9')
                return -1;

            number = number * 10 + (numberText[i] - '0');
            i++;
        }

        return number;
    }

    void tint(Picture& p, Picture& original, int r, int g, int b)
    {
        int y = 0;

        while (y < p.H)
        {
            int x = 0;

            while (x < p.W)
            {
                p.pic[y][x][0] = (original.pic[y][x][0] + r) / 2;
                p.pic[y][x][1] = (original.pic[y][x][1] + g) / 2;
                p.pic[y][x][2] = (original.pic[y][x][2] + b) / 2;

                x++;
            }

            y++;
        }
    }

    void red(Picture& p)
    {
        int y = 0;

        while (y < p.H)
        {
            int x = 0;

            while (x < p.W)
            {
                p.pic[y][x][1] = 0;
                p.pic[y][x][2] = 0;

                x++;
            }

            y++;
        }
    }
    
    void grey(Picture& p)
    {
        int y = 0;

        while (y < p.H)
        {
            int x = 0;

            while (x < p.W)
            {
                int average = (p.pic[y][x][0] +
                    p.pic[y][x][1] +
                    p.pic[y][x][2]) / 3;

                p.pic[y][x][0] = average;
                p.pic[y][x][1] = average;
                p.pic[y][x][2] = average;

                x++;
            }

            y++;
        }
    }
    
    void clearCanvas(Picture& p)
    {
        int y = 0;

        while (y < p.H)
        {
            int x = 0;

            while (x < p.W)
            {
                p.pic[y][x][0] = 245;
                p.pic[y][x][1] = 250;
                p.pic[y][x][2] = 250;

                x++;
            }

            y++;
        }
    }

    void fill(Picture& p, int sx, int sy, int r, int g, int b)
    {
        if (sx < 0 || sx >= p.W || sy < 0 || sy >= p.H)
            return;

        unsigned char oldR = p.pic[sy][sx][0];
        unsigned char oldG = p.pic[sy][sx][1];
        unsigned char oldB = p.pic[sy][sx][2];

        if (oldR == r && oldG == g && oldB == b)
            return;

        static int qx[1000000];
        static int qy[1000000];

        int front = 0;
        int rear = 0;

        qx[rear] = sx;
        qy[rear] = sy;
        rear++;

        p.pic[sy][sx][0] = r;
        p.pic[sy][sx][1] = g;
        p.pic[sy][sx][2] = b;

        while (front < rear)
        {
            int x = qx[front];
            int y = qy[front];
            front++;

            int nx[4] = { x - 1, x + 1, x, x };
            int ny[4] = { y, y, y - 1, y + 1 };

            int i = 0;

            while (i < 4)
            {
                int a = nx[i];
                int c = ny[i];

                if (a >= 0 && a < p.W && c >= 0 && c < p.H)
                {
                    if (p.pic[c][a][0] == oldR &&
                        p.pic[c][a][1] == oldG &&
                        p.pic[c][a][2] == oldB)
                    {
                        p.pic[c][a][0] = r;
                        p.pic[c][a][1] = g;
                        p.pic[c][a][2] = b;

                        if (rear < 1000000)
                        {
                            qx[rear] = a;
                            qy[rear] = c;
                            rear++;
                        }
                    }
                }

                i++;
            }
        }
    }

    int main() {

        int choice;

        cout << "===== PAINT APPLICATION =====\n";
        cout << "0. Blank Canvas\n";
        cout << "1. Load BMP Image\n";
        cout << "2. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 2)
        {
            cout << "kudha hafiz";
            return 0;
        }
        else if (choice == 0)
        {
            img.W = 1000;
            img.H = 900;

            int y = 0;

            while (y < img.H)
            {
                int x = 0;

                while (x < img.W)
                {
                    img.pic[y][x][0] = 245;
                    img.pic[y][x][1] = 250;
                    img.pic[y][x][2] = 250;
                    x++;
                }

                y++;
            }
        }
        else if (choice == 1)
        {
            char filename[260];

            cout << "Enter BMP file name: ";
            cin >> filename;

            if (loadBMP(img, filename))
            {
                cout << "Image loaded successfully!\n";
                cout << "Width: " << img.W << endl;
                cout << "Height: " << img.H << endl;
            }
            else
            {
                cout << "Unable to load BMP!\n";
                return 1;
            }
        }
        else
        {
            cout << "Invalid choice!\n";
            return 0;
        }

        cout << "Hold left mouse: paint | Click: print position | Q: quit\n";

        //*****
        cout << "First pixel: "<< (int)img.pic[0][0][0] << " "<< (int)img.pic[0][0][1] << " "  << (int)img.pic[0][0][2] << endl;

        originalImg.W = img.W;
        originalImg.H = img.H;

        int y = 0;

        while (y < img.H)
        {
            int x = 0;

            while (x < img.W)
            {
                int c = 0;

                while (c < 3)
                {
                    originalImg.pic[y][x][c] = img.pic[y][x][c];
                    c++;
                }

                x++;
            }

            y++;
        }



        while (display(img, 60)) {
            

            if (is_key_pressed('Q')) {
                close_display();
            }

            if (selectedTool == BRUSH && !cropMode && is_mouse_left_down()) {
                Position pos = get_mouse_pos();

                int dy = -2;

                while (dy <= 2) {
                    int dx = -2;

                    while (dx <= 2) {
                        int px = pos.x + dx;
                        int py = pos.y + dy;

                        if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                            img.pic[py][px][0] = colors[selectedColor][0];
                            img.pic[py][px][1] = colors[selectedColor][1];
                            img.pic[py][px][2] = colors[selectedColor][2];
                        }

                        dx++;
                    }

                    dy++;
                }
            }

            if ((selectedTool == BRUSH || selectedTool == TEXT || selectedTool == TINT) && is_mouse_left_down() && !cropMode)
            {
                Position pos = get_mouse_pos();

                if (pos.y >= 10 && pos.y <= 40)
                {
                    int i = 0;

                    while (i < 9)
                    {
                        int x = 10 + i * 42;

                        if (pos.x >= x && pos.x <= x + 30)
                        {
                            selectedColor = i;
                        }

                        i++;
                    }
                }
            }

            int i = 0;

            while (i < 9)
            {
                int x = 10 + i * 42;
                int y = 10;

                int dy = 0;

                while (dy < 30)
                {
                    int dx = 0;

                    while (dx < 30)
                    {
                        img.pic[y + dy][x + dx][0] = colors[i][0];
                        img.pic[y + dy][x + dx][1] = colors[i][1];
                        img.pic[y + dy][x + dx][2] = colors[i][2];

                        dx++;
                    }

                    dy++;
                }

                i++;
            }

            if (selectedTool == LINE && is_mouse_left_pressed())
            {
                Position pos = get_mouse_pos();

                if (lineStarted == false)
                {
                    startX = pos.x;
                    startY = pos.y;

                    lineStarted = true;
                }
                else
                {
                    endX = pos.x;
                    endY = pos.y;

                    line(img, startX, startY, endX, endY,
                        colors[selectedColor][0],
                        colors[selectedColor][1],
                        colors[selectedColor][2]);

                    lineStarted = false;
                }
            }
            
            if (selectedTool == TEXT && is_mouse_left_pressed())
            {
                Position pos = get_mouse_pos();

                if (pos.y > 40)
                {
                    textX = pos.x;
                    textY = pos.y;

                    textStarted = true;
                }
            }
            
            if (selectedTool == TEXT && textStarted)
            {
                int ch = get_char_pressed();

                while (ch > 0)
                {
                    char letter[2];

                    letter[0] = (char)ch;
                    letter[1] = '\0';

                    text(img, textX, textY, letter, 5,
                        colors[selectedColor][0],
                        colors[selectedColor][1],
                        colors[selectedColor][2]);

                    textX = textX + 30;

                    ch = get_char_pressed();
                }

                if (is_key_pressed(257))
                {
                    textStarted = false;
                }
            }






            //for raylib buttons 

            if (is_mouse_left_pressed())
            {
                Position screenPos = get_screen_mouse_pos();

                if (screenPos.x >= 0 && screenPos.x <= 155)
                {
                    if (screenPos.y >= 65 && screenPos.y < 113)
                        selectedTool = BRUSH;

                    else if (screenPos.y >= 130 && screenPos.y < 178)
                        selectedTool = LINE;

                    else if (screenPos.y >= 195 && screenPos.y < 243)
                        selectedTool = RECTANGLE;

                    else if (screenPos.y >= 260 && screenPos.y < 308)
                        selectedTool = CIRCLE;

                    else if (screenPos.y >= 325 && screenPos.y < 373)
                        selectedTool = TRIANGLE;

                    else if (screenPos.y >= 390 && screenPos.y < 438)
                        selectedTool = ARC;

                    else if (screenPos.y >= 455 && screenPos.y < 503)
                        selectedTool = TEXT;

                    else if (screenPos.y >= 520 && screenPos.y < 568)
                        selectedTool = FILL;

                    else if (screenPos.y >= 585 && screenPos.y < 633)
                        clearCanvas(img);

                    // Do not treat a panel click as a canvas click.
                    continue;
                }
            }

            // RIGHT PANEL COLOR BUTTONS
            if (is_mouse_left_pressed())
            {
                Position screenPos = get_screen_mouse_pos();

                if (screenPos.x >= 1220 && screenPos.x <= 1355 &&
                    screenPos.y >= 75 && screenPos.y <= 210)
                {
                    int i = 0;

                    while (i < 9)
                    {
                        int x = 1220 + (i % 3) * 50;
                        int y = 75 + (i / 3) * 50;

                        if (screenPos.x >= x && screenPos.x <= x + 35 &&
                            screenPos.y >= y && screenPos.y <= y + 35)
                        {
                            selectedColor = i;
                            break;
                        }

                        i++;
                    }

                    continue;
                }
            }


            // RIGHT PANEL EFFECT BUTTONS
            if (is_mouse_left_pressed())
            {
                Position screenPos = get_screen_mouse_pos();

                if (screenPos.x >= 1215 && screenPos.x <= 1380)
                {
                    if (screenPos.y >= 305 && screenPos.y < 353)
                    {
                        cropMode = true;
                        cropReady = false;
                        cropDragging = false;
                        selectedTool = CROP;
                    }

                    else if (screenPos.y >= 370 && screenPos.y < 418)
                        selectedTool = SCALE;

                    else if (screenPos.y >= 435 && screenPos.y < 483)
                        selectedTool = STRETCH;

                    else if (screenPos.y >= 500 && screenPos.y < 548)
                        selectedTool = MIRROR;

                    else if (screenPos.y >= 565 && screenPos.y < 613)
                        selectedTool = BORDER;

                    else if (screenPos.y >= 630 && screenPos.y < 678)
                        selectedTool = FRAME;

                    else if (screenPos.y >= 695 && screenPos.y < 743)
                        selectedTool = TINT;

                    else if (screenPos.y >= 760 && screenPos.y < 808)
                        selectedTool = GREY;

                    else if (screenPos.y >= 825 && screenPos.y < 873)
                        selectedTool = RED;

                    
                }
            }

            // EXECUTE EFFECTS WHEN CLICKED

            if (is_mouse_left_pressed())
            {
                // MIRROR
                if (selectedTool == MIRROR)
                {
                    mirror(img);
                    selectedTool = BRUSH;
                }

                // BORDER
                else if (selectedTool == BORDER)
                {
                    border(img, 10, 255, 0, 0);
                    selectedTool = BRUSH;
                }

                // FRAME
                else if (selectedTool == FRAME)
                {
                    frame(img, 20, 150, 75, 0);
                    selectedTool = BRUSH;
                }

                // SCALE
                else if (selectedTool == SCALE)
                {
                    int newW, newH;

                    cout << "Enter new width: ";
                    cin >> newW;

                    cout << "Enter new height: ";
                    cin >> newH;

                    scale(img, newW, newH);
                    selectedTool = BRUSH;
                }

                // STRETCH
                else if (selectedTool == STRETCH)
                {
                    int newW, newH;

                    cout << "Enter new width: ";
                    cin >> newW;

                    cout << "Enter new height: ";
                    cin >> newH;

                    stretch(img, newW, newH);
                    selectedTool = BRUSH;
                }
            }


            //for readnumber and brush size 
            
            //if (selectedTool == BRUSH && is_key_pressed('B'))
            //{
            //    cout << "enter the size";
            //    sizeInput = true;
            //    numberCount = 0;
            //    numberText[0] = '\0';
            //}
            //if (sizeInput)
            //{
            //    int key = get_char_pressed();

            //    if (key >= '0' && key <= '9' && numberCount < 9)
            //    {
            //        numberText[numberCount] = key;
            //        numberCount++;
            //        numberText[numberCount] = '\0';
            //    }

            //    if (is_key_pressed(259) && numberCount > 0)
            //    {
            //        numberCount--;
            //        numberText[numberCount] = '\0';
            //    }

            //    if (is_key_pressed(257))
            //    {
            //        int newSize = read_number(numberText);

            //        if (newSize >= 1 && newSize <= 100)
            //        {
            //            brushSize = newSize;
            //        }

            //        sizeInput = false;
            //    }
            //}

           
/***************************************************/
            // Activate brush size input
            if (selectedTool == BRUSH && is_key_pressed('B'))
            {
                sizeInput = true;
                numberCount = 0;
                numberText[0] = '\0';
            }

            // Take input from keyboard
            if (sizeInput)
            {
                int key = get_char_pressed();

                if (key >= '0' && key <= '9' && numberCount < 9)
                {
                    numberText[numberCount] = key;
                    numberCount++;
                    numberText[numberCount] = '\0';
                }

                // Backspace
                if (is_key_pressed(259) && numberCount > 0)
                {
                    numberCount--;
                    numberText[numberCount] = '\0';
                }

                // Enter
                if (is_key_pressed(257))
                {
                    int newSize = read_number(numberText);

                    if (newSize >= 1 && newSize <= 100)
                    {
                        brushSize = newSize;
                    }

                    sizeInput = false;
                }
            }
            
            
            //TINT KA LIA 
            if (selectedTool == TINT && is_mouse_left_pressed())
            {
                tint(img, originalImg,
                    colors[selectedColor][0],
                    colors[selectedColor][1],
                    colors[selectedColor][2]);

                selectedTool = BRUSH;
            }


            // GREY TOOL
            if (selectedTool == GREY && is_mouse_left_pressed())
            {
                cout << "Applying GREY...\n";

                grey(img);

                cout << "GREY applied successfully!\n";

                selectedTool = BRUSH;
            }

            // RED TOOL
            if (selectedTool == RED && is_mouse_left_pressed())
            {
                cout << "Applying RED...\n";

                red(img);

                cout << "RED applied successfully!\n";

                selectedTool = BRUSH;
            }

            //fill function
            if (selectedTool == FILL && is_mouse_left_pressed())
            {
                Position pos = get_mouse_pos();

                fill(img, pos.x, pos.y,
                    colors[selectedColor][0],
                    colors[selectedColor][1],
                    colors[selectedColor][2]);

                selectedTool = BRUSH;
            }






            
            //*******************************
            //*******************************
            
            //line
            if (is_key_pressed('1'))
            {
                selectedTool = LINE;
                lineStarted = false;

                cout << "Line tool activated\n";
            }
        
            //brsh (free roam)
            if (is_key_pressed('2'))
            {
                selectedTool = BRUSH;
                lineStarted = false;

                cout << "Brush tool activated\n";
            }
        
            //scale ka lia 
            if (is_key_pressed('3'))
            {
                int newW, newH;

                cout << "Enter new width: ";
                cin >> newW;

                cout << "Enter new height: ";
                cin >> newH;

                scale(img, newW, newH);

                selectedTool = BRUSH;

                cout << "Image scaled successfully!\n";
            }

            // Activate crop
            if (is_key_pressed('4'))
            {
                cropMode = true;
                cropReady = false;

                cout << "Drag mouse to select area\n";
            }
            // crop ki help ka lia 
            if (cropMode)
            {
                Position mouse = get_mouse_pos();

                if (is_mouse_left_pressed())
                {
                    cropStartX = mouse.x;
                    cropStartY = mouse.y;
                    cropDragging = true;
                }

                if (cropDragging && is_mouse_left_down())
                {
                    cropEndX = mouse.x;
                    cropEndY = mouse.y;
                }

                if (cropDragging && !is_mouse_left_down())
                {
                    cropEndX = mouse.x;
                    cropEndY = mouse.y;

                    cropDragging = false;
                    cropReady = true;

                    cout << "Press ENTER to crop\n";
                }

                if (cropReady && is_key_pressed(257))
                {
                    int left = cropStartX;
                    int top = cropStartY;
                    int right = cropEndX;
                    int bottom = cropEndY;

                    if (left > right)
                    {
                        int temp = left;
                        left = right;
                        right = temp;
                    }

                    if (top > bottom)
                    {
                        int temp = top;
                        top = bottom;
                        bottom = temp;
                    }

                    if (right > left && bottom > top)
                    {
                        crop(img, left, top, right - left + 1, bottom - top + 1);
                        cout << "Crop completed\n";
                    }
                    else
                    {
                        cout << "Invalid selection\n";
                    }

                    cropMode = false;
                    cropReady = false;

                    cout << "Crop completed\n";
                }
            }
        
            //strech
            if (is_key_pressed('5'))
            {
                int newW, newH;
                cout << "strech activated" << endl;
                cout << "Enter new width: ";
                cin >> newW;

                cout << "Enter new height: ";
                cin >> newH;

                if (newW > 0 && newW <= 1000 && newH > 0 && newH <= 1000)
                {
                    stretch(img, newW, newH);
                    cout << "Image stretched successfully\n";
                }
                else
                {
                    cout << "ERROR: invalid dimensions\n";
                }
            }
        
            //border
            if (is_key_pressed('6'))
            {
                border(img, 10, 255, 0, 0);
                cout << "Border added\n";
            }
        
            //frame 
            if (is_key_pressed('7'))
            {
                frame(img, 20, 150, 75, 0);
                cout << "Frame added\n";
            }
        
            //mirror
            if (is_key_pressed('8'))
            {
                cout << "mirror activated"<<endl;
                cout << "ayina dikhane ka waqt agia  :)"<<endl;
                mirror(img);
            }

            
            //if (is_key_pressed('X'))
            //{
            //    cout << "X key detected\n";

            //    // Test line
            //    line(img, 100, 100, 200, 100, 255, 0, 0);

            //    // Test text
            //    text(img, 100, 150, "HELLO", 5, 255, 0, 0);
            //}
        
            //text ka lia 
            if (is_key_pressed('9'))
            {
                selectedTool = TEXT;
                textStarted = false;

                cout << "Text tool activated\n";
            }

//****************************************
            if (is_key_pressed('I'))
            {
                selectedTool = TINT;
            }
           
            if (is_key_pressed('G'))
            {
                cout << "grey tint active";
                selectedTool = GREY;
            }

            if (is_key_pressed('V'))
            {
                cout << "red tint active";
                selectedTool = RED;
            }


            //SHAPES
            //************************

            if (is_key_pressed('R'))
            {
                cout << "rectangle"<<endl;
                selectedTool = RECTANGLE;
            }
            
            if (is_key_pressed('C'))
            {
                cout << "circle"<<endl;
                    selectedTool = CIRCLE;
            }
            
            if (is_key_pressed('T'))
            {
                cout << "triangle"<<endl;
                selectedTool = TRIANGLE;
            }
            
            if (is_key_pressed('A'))
            {
                cout << "arc"<<endl;
                selectedTool = ARC;
            }

            
            
            Position pos = get_mouse_pos();

            // RECTANGLE
            if (selectedTool == RECTANGLE && is_mouse_left_pressed())
            {
                if (!shapeStarted)
                {
                    startX = pos.x;
                    startY = pos.y;
                    shapeStarted = true;
                }
                else
                {
                    endX = pos.x;
                    endY = pos.y;

                    rectangle(img, startX, startY, endX, endY,
                        colors[selectedColor][0],
                        colors[selectedColor][1],
                        colors[selectedColor][2]);

                    shapeStarted = false;
                }
            }

            // CIRCLE
            if (selectedTool == CIRCLE && is_mouse_left_pressed())
            {
                if (!shapeStarted)
                {
                    startX = pos.x;
                    startY = pos.y;
                    shapeStarted = true;
                }
                else
                {
                    endY = pos.y;
                    endX = pos.x;
                    

                    int radius = sqrt((endX - startX) * (endX - startX)
                        + (endY - startY) * (endY - startY));

                    circle(img, startX, startY, radius,
                        colors[selectedColor][0],
                        colors[selectedColor][1],
                        colors[selectedColor][2]);

                    shapeStarted = false;
                }
            }

            // ARC
            if (selectedTool == ARC && is_mouse_left_pressed())
            {
                if (!shapeStarted)
                {
                    startX = pos.x;
                    startY = pos.y;
                    shapeStarted = true;
                }
                else
                {
                    endX = pos.x;
                    endY = pos.y;

                    int radius = sqrt((endX - startX) * (endX - startX)
                        + (endY - startY) * (endY - startY));

                    arc(img, startX, startY, radius,
                        colors[selectedColor][0],
                        colors[selectedColor][1],
                        colors[selectedColor][2]);

                    shapeStarted = false;
                }
            }

            // TRIANGLE
            if (selectedTool == TRIANGLE && is_mouse_left_pressed())
            {
                if (triangleStep == 0)
                {
                    startX = pos.x;
                    startY = pos.y;
                    triangleStep = 1;
                }
                else if (triangleStep == 1)
                {
                    endX = pos.x;
                    endY = pos.y;
                    triangleStep = 2;
                }
                else
                {
                    triangle(img, startX, startY, endX, endY,
                        pos.x, pos.y,
                        colors[selectedColor][0],
                        colors[selectedColor][1],
                        colors[selectedColor][2]);

                    triangleStep = 0;
                }
            }



            //******************
           //clear screen
            if (is_key_pressed('X'))
            {
                clearCanvas(img);
                selectedTool = BRUSH;
            }

            // FILL TOOL
            if (is_key_pressed('F'))
            {
                selectedTool = FILL;
            }

            



            /************************************************/



        }

        return 0;
    }



    /*
    Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
    g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
    ./paint_app.exe

    Build and run on macOS:
    g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
    ./paint_app

    Build and run on Linux:
    g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
    ./paint_app
    */