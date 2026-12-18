#include <fstream>
#include <vector>
#include <iostream>
#include <cmath>
#include <random>
#include <unordered_set>

using namespace std;

#define l first
#define r second
#define pii pair<int,int>
#define pdd pair<double,double>

const bool debug = false; // Set to true to enable debug output

struct Line{
    double x1=0, y1=0, x2=1, y2=1;
};

struct Circle{
    double x=0, y=0, rr=1;
};

struct hashFunction 
{ 
  size_t operator()(const pair<int ,  
                    int> &x) const
  { 
    return x.first ^ x.second; 
  } 
}; 


pdd norm(pdd x){
    double a = x.l;
    double b = x.r; 
    if(abs(a)<0.01)a=0;
    if(abs(b)<0.01)b=0;
    return {a,b};
}

int colStep(int col){ //darken the pixel
    return max(min(col*9/10,col-1),0);
}

void pp(int x, int y, std::vector<unsigned char>& pixels, int width, int height, int col){
    if(x>=height || x<0)return;
    if(y>=width || y<0)return;
    col = pixels[(x * width + y) * 3 + 0];
    int newCol = colStep(col);
    pixels[(x * width + y) * 3 + 0] = newCol; // R
    pixels[(x * width + y) * 3 + 1] = newCol; // G
    pixels[(x * width + y) * 3 + 2] = newCol; // B
    // pixels[(x * width + y) * 3 + 0] = (col>>16)%256; // R
    // pixels[(x * width + y) * 3 + 1] = (col>>8)%256; // G
    // pixels[(x * width + y) * 3 + 2] = col%256; // B
}

void ppp(int x, int y, std::vector<unsigned char>& pixels, int width, int height, int col){
    return;


    int rr = 5;
    // pair<int,int> top = {x,y+rr};
    int curx = x;
    int cury = y+rr;

    // pixels[(cury*width+curx)*3+0]=0;
    while(true){ //plot an awful circle
        // cerr << (curx-x)*(curx-x)+(cury-y)*(cury-y) << "\n";
        if((curx-x)*(curx-x)+(cury-y)*(cury-y)>1+rr*rr)cury--;
        if((curx-x)*(curx-x)+(cury-y)*(cury-y)>1+rr*rr)break;
        pp(curx,cury,pixels,width,height,col);
        pp(x+x-curx,cury,pixels,width,height,col);
        pp(curx,y+y-cury,pixels,width,height,col);
        pp(x+x-curx,y+y-cury,pixels,width,height,col);
        pp(y+x-cury,x+y-curx,pixels,width,height,col);
        pp(x-y+cury,x+y-curx,pixels,width,height,col);
        pp(y+x-cury,y-x+curx,pixels,width,height,col);
        pp(x-y+cury,y-x+curx,pixels,width,height,col);
        curx++;
    }
}

int pppp(int x, int y, std::vector<unsigned char>& pixels, int width, int height, std::vector<unsigned char>& image){
    if(x>=height || x<0)return -1;
    if(y>=width || y<0)return -1;
    int col = pixels[(x * width + y) * 3 + 0];
    int newCol = colStep(col);
    // cerr << abs(image[(x * width + y) * 3 + 0] - col) - abs(image[(x * width + y) * 3 + 0] - newCol) << "\n";
    int k = abs(image[(x * width + y) * 3 + 0] - col) - abs(image[(x * width + y) * 3 + 0] - newCol);
    return k;
}

void saveBMP(const std::string& filename, const std::vector<unsigned char>& pixels, int width, int height) {
    std::ofstream file(filename, std::ios::binary);

    // File Header (14 bytes)
    unsigned char fileHeader[14] = {
        'B','M',   // Signature
        0,0,0,0,   // File size (we'll fill this in later)
        0,0,       // Reserved
        0,0,       // Reserved
        54,0,0,0   // Pixel data offset
    };

    // DIB Header (40 bytes - BITMAPINFOHEADER)
    unsigned char infoHeader[40] = {
        40,0,0,0,                      // Header size
        0,0,0,0,                       // Width
        0,0,0,0,                       // Height
        1,0,                           // Planes
        24,0,                          // Bits per pixel (RGB)
        0,0,0,0,                       // Compression (0 = none)
        0,0,0,0,                       // Image size (can be 0)
        0,0,0,0, 0,0,0,0,             // Resolution (X, Y)
        0,0,0,0, 0,0,0,0              // Color table (unused)
    };

    int rowSize = (3 * width + 3) & (~3); // row size (padded to 4 bytes)
    int dataSize = rowSize * height;
    int fileSize = 54 + dataSize;

    // Fill in size and dimensions
    fileHeader[2] = fileSize;
    fileHeader[3] = fileSize >> 8;
    fileHeader[4] = fileSize >> 16;
    fileHeader[5] = fileSize >> 24;

    infoHeader[4] = width;
    infoHeader[5] = width >> 8;
    infoHeader[6] = width >> 16;
    infoHeader[7] = width >> 24;

    infoHeader[8] = height;
    infoHeader[9] = height >> 8;
    infoHeader[10] = height >> 16;
    infoHeader[11] = height >> 24;

    // Write headers
    file.write((char*)fileHeader, 14);
    file.write((char*)infoHeader, 40);

    // Write pixel data (BMP stores bottom-up)
    for (int y = height - 1; y >= 0; y--) {
        for (int x = 0; x < width; x++) {
            unsigned char r = int(pixels[(y * width + x) * 3 + 0]);
            unsigned char g = int(pixels[(y * width + x) * 3 + 1]);
            unsigned char b = int(pixels[(y * width + x) * 3 + 2]);
            file.put(b).put(g).put(r);
        }
        // Padding
        for (int p = 0; p < (rowSize - width * 3); p++) {
            file.put(0);
        }
    }

    file.close();
}

std::vector<unsigned char> loadBMP(const std::string& filename, int& width, int& height) {
    cerr << "hello\n";
    std::ifstream file(filename, std::ios::binary);
    if (!file) throw std::runtime_error("Failed to open BMP file.");

    // Read headers
    unsigned char fileHeader[14];
    unsigned char infoHeader[40];
    file.read((char*)fileHeader, 14);
    file.read((char*)infoHeader, 40);

    // Check BMP signature
    if (fileHeader[0] != 'B' || fileHeader[1] != 'M')
        throw std::runtime_error("Not a BMP file.");

    width = infoHeader[4] | (infoHeader[5] << 8) | (infoHeader[6] << 16) | (infoHeader[7] << 24);
    height = infoHeader[8] | (infoHeader[9] << 8) | (infoHeader[10] << 16) | (infoHeader[11] << 24);
    int bitsPerPixel = infoHeader[14] | (infoHeader[15] << 8);
    int compression = infoHeader[16] | (infoHeader[17] << 8) | (infoHeader[18] << 16) | (infoHeader[19] << 24);
    int pixelOffset = fileHeader[10] | (fileHeader[11] << 8) | (fileHeader[12] << 16) | (fileHeader[13] << 24);

    cerr << width << " " << height << "\n";

    if (bitsPerPixel != 24)
        throw std::runtime_error("Only 24-bit BMP files are supported.");

    if (compression != 0)
        throw std::runtime_error("Compressed BMP files are not supported.");

    // Move to pixel data
    file.seekg(pixelOffset, std::ios::beg);

    // Prepare pixel buffer
    int rowSize = (3 * width + 3) & (~3); // padded to 4-byte boundary
    std::vector<unsigned char> pixels(width * height * 3); // RGB format

    // Read pixel data (BMP is bottom-up)
    for (int y = height - 1; y >= 0; y--) {
        for (int x = 0; x < width; x++) {
            unsigned char b = file.get();
            unsigned char g = file.get();
            unsigned char r = file.get();
            pixels[(y * width + x) * 3 + 0] = r;
            pixels[(y * width + x) * 3 + 1] = g;
            pixels[(y * width + x) * 3 + 2] = b;
        }
        // Skip row padding
        file.ignore(rowSize - width * 3);
    }

    return pixels;
}



int plotLine(const Line& line, std::vector<unsigned char>& pixels, int width, int height, vector<unsigned char>& image, bool check) {
    int X0 = int(line.x1);
    int Y0 = int(line.y1);
    int X1 = int(line.x2);
    int Y1 = int(line.y2);
    int sum = 0;
    // if(abs(X0)>width*5)return;
    // if(abs(X1)>width*5)return;
    // if(abs(Y0)>height*5)return;
    // if(abs(Y1)>height*5)return;

    // calculate dx & dy 
    int dx = X1 - X0; 
    int dy = Y1 - Y0; 
  
    // calculate steps required for generating pixels 
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy); 
  
    // calculate increment in x & y for each steps 
    float Xinc = dx / (float)steps; 
    float Yinc = dy / (float)steps; 
  
    // Put pixel for each step 
    float X = X0; 
    float Y = Y0; 
    for (int i = 0; i <= steps; i++) { 
        // pixels[(int(Y) * width + int(X)) * 3 + 0] = 0; // R
        // pixels[(int(Y) * width + int(X)) * 3 + 1] = 0; // G
        // pixels[(int(Y) * width + int(X)) * 3 + 2] = 0; // B
        if(check)
            sum+=pppp(int(X), int(Y), pixels, width, height, image);
        else
            pp(int(X), int(Y), pixels, width, height, 0);
        
        X += Xinc; // increment in x at each step 
        Y += Yinc; // increment in y at each step 
    } 
    return sum;
}

int plotCircle(const Circle& circle, std::vector<unsigned char>& pixels, int width, int height, vector<unsigned char>& image, bool check) {
    int x = int(circle.x);
    int y = int(circle.y);
    int rr = int(circle.rr);
    // pair<int,int> top = {x,y+rr};
    int curx = x;
    int cury = y+rr;
    int sum = 0;

    // pixels[(cury*width+curx)*3+0]=0;
    while(true){ //plot an awful circle
        // cerr << (curx-x)*(curx-x)+(cury-y)*(cury-y) << "\n";
        if((curx-x)*(curx-x)+(cury-y)*(cury-y)>1+rr*rr)cury--;
        if((curx-x)*(curx-x)+(cury-y)*(cury-y)>1+rr*rr)break;
        if(check){
            sum+=pppp(curx,cury,pixels,width,height,image);
            sum+=pppp(x+x-curx,cury,pixels,width,height,image);
            sum+=pppp(curx,y+y-cury,pixels,width,height,image);
            sum+=pppp(x+x-curx,y+y-cury,pixels,width,height,image);
            sum+=pppp(y+x-cury,x+y-curx,pixels,width,height,image);
            sum+=pppp(x-y+cury,x+y-curx,pixels,width,height,image);
            sum+=pppp(y+x-cury,y-x+curx,pixels,width,height,image);
            sum+=pppp(x-y+cury,y-x+curx,pixels,width,height,image);

        }
        else{
            pp(curx,cury,pixels,width,height,0);
            pp(x+x-curx,cury,pixels,width,height,0);
            pp(curx,y+y-cury,pixels,width,height,0);
            pp(x+x-curx,y+y-cury,pixels,width,height,0);
            pp(y+x-cury,x+y-curx,pixels,width,height,0);
            pp(x-y+cury,x+y-curx,pixels,width,height,0);
            pp(y+x-cury,y-x+curx,pixels,width,height,0);
            pp(x-y+cury,y-x+curx,pixels,width,height,0);
        }
        curx++;
    }
    return sum;
}



pdd intersec(const Line& line1, const Line& line2){
    if(debug)cerr << "isecll\n";
    pdd A = {line1.x1, line1.y1};
    pdd B = {line1.x2, line1.y2};
    pdd C = {line2.x1, line2.y1};
    pdd D = {line2.x2, line2.y2};
    // Line AB represented as a1x + b1y = c1
    double a1 = B.second - A.second;
    double b1 = A.first - B.first;
    double c1 = a1*(A.first) + b1*(A.second);
 
    // Line CD represented as a2x + b2y = c2
    double a2 = D.second - C.second;
    double b2 = C.first - D.first;
    double c2 = a2*(C.first)+ b2*(C.second);
 
    double determinant = a1*b2 - a2*b1;
 
    if (determinant == 0)
    {
        // The lines are parallel. This is simplified
        // by returning a pair of FLT_MAX
        return {-1, -1};
    }
    else
    {
        double x = (b2*c1 - b1*c2)/determinant;
        double y = (a1*c2 - a2*c1)/determinant;
        return {x, y};
    }
}

pair<pdd, pdd> intersec(const Line& line, const Circle& circle){
    if(debug)cerr << "iseccl\n";
    if(debug){
        cerr << (0<line.x2) << "\n";
        // printf("%lld %lld %lld %lld\n", *(long long*)&line.x1, *(long long*)&line.y1, *(long long*)&line.x2, *(long long*)&line.y2);
        // cerr << line.x1 << " " << line.y1 << " ";
        // cerr << line.x2 << " " << line.y2 << "\n";
        cerr << circle.x << " " << circle.y << " " << circle.rr << endl;
    }
    if(debug)cerr << "huuh\n";
    pdd A_ = {line.x1-circle.x, line.y1-circle.y};
    pdd B_ = {line.x2-circle.x, line.y2-circle.y};
    double rr = circle.rr;

    double a = B_.r - A_.r;
    double b = A_.l - B_.l;
    double c = a*(A_.l) + b*(A_.r); //ax+by=c
    if(abs(b)<0.01)b=0.01;
    double A = -a/b;
    double B = c/b;
    // cerr << A << " " << B << "\n";
    //y = -ax/b + c/b
    double delta = 4*A*A*B*B - 4*(1+A*A)*(B*B-rr*rr);
    if(delta<0)return{{-1,-1},{-1,-1}};
    double x1 = (-2*A*B-sqrt(delta))/(2*(A*A+1));
    double x2 = (-2*A*B+sqrt(delta))/(2*(A*A+1));
    double y1 = A*x1+B;
    double y2 = A*x2+B;
    return{{x1+circle.x,y1+circle.y},{x2+circle.x,y2+circle.y}};
}

pair<pdd, pdd> intersec(const Circle& circle, const Line& line){return intersec(line,circle);}

pair<pdd, pdd> intersec(const Circle& circle1, const Circle& circle2){
    if(debug)cerr << "iseccc\n";
    if(debug){
        cerr << circle1.x << " " << circle1.y << " " << circle1.rr << endl;
        cerr << circle2.x << " " << circle2.y << " " << circle2.rr << endl;
    }
    double a = circle1.x-circle2.x;
    double b = circle1.y-circle2.y;
    double rr1 = circle1.rr;
    double rr2 = circle2.rr;

    double c = rr1*rr1 - rr2*rr2 - a*a - b*b;
    if(abs(b)<0.01)b=0.01;
    double A = -a/b;
    double B = -c/(2*b);
    // cerr << "\n cir,cir: " << a << " " << b << " " << c << "\n";
    // cerr << A << " " << B << "\n";
    // plotLine({0+circle2.x,B+circle2.y,width+circle2.x,width*A+B+circle2.y},pixels,width,height);

    //y = -ax/b + c/2b
    double delta = 4*A*A*B*B - 4*(1+A*A)*(B*B-rr2*rr2);
    if(delta<0)return{{-1,-1},{-1,-1}};
    double x1 = (-2*A*B-sqrt(delta))/(2*(A*A+1));
    double x2 = (-2*A*B+sqrt(delta))/(2*(A*A+1));
    double y1 = A*x1+B;
    double y2 = A*x2+B;
    return{{x1+circle2.x,y1+circle2.y},{x2+circle2.x,y2+circle2.y}};

}



int main() {
    // Example usage
    int width = 1000;
    int height = 1000;
    int seed;
    cin >> seed;
    mt19937 rng(seed);
    // std::vector<unsigned char> pixels(width * height * 3, 255); // White image
    string filename = "ja";
    string fin = filename + ".bmp";
    string fout = filename + "Out.bmp";

    vector<unsigned char> image = loadBMP(fin, width, height);
    vector<unsigned char> pixels(width * height * 3, 255);


    // vector<pdd> points = {{height/2,width/2}, {height/2-50, width/2-50}, {height/2+50, width/2+50}};
    // vector<pdd> points = {{200, 600}, {400,600}, {300,300}};
    vector<pdd> points = {};
    for(int i = 0; i < height; i+=1){
        for(int j = 0; j < width; j+=1){
            points.push_back({i,j});
        }
    }

    vector<Circle> circles = {};
    vector<Line> lines = {};

    // vector<int>isecs(width * height * 25, 0);
    unordered_set<pair<int,int>, hashFunction> isecs;

    // int curImgDiff;

    for(int i = 0; i < 10000; i++){

        int pb = -99999999;
        Circle candC;
        Line candL;
        bool CC = 0;
        for(int j = 0; j < 1000; j++){
            bool k = rng()%2;
            // bool k = 1; //just circles
            if(k){ //draw random circles and lines
                pdd p1 = points[rng()%points.size()];
                pdd p2 = points[rng()%points.size()];
                pdd p3 = points[rng()%points.size()];
                double dist = sqrt((p2.l-p3.l)*(p2.l-p3.l)+(p2.r-p3.r)*(p2.r-p3.r));
                Circle tmp = {p1.l, p1.r, dist};
                circles.push_back(tmp);
                int score = plotCircle(tmp, pixels, width, height,image,1);
                // cerr << score << "\n";
                if(score > pb){
                    candC = tmp;
                    CC = 1;
                    pb = score;
                }
            }
            else{
                pdd p1 = points[rng()%points.size()];
                pdd p2 = points[rng()%points.size()];
                Line tmp = {p1.l, p1.r, p2.l, p2.r};
                lines.push_back(tmp);
                int score = plotLine(tmp, pixels, width, height,image,1);
                if(score > pb){
                    candL = tmp;
                    CC = 0;
                    pb = score;
                }
            }
        }
        if(pb<0)continue;
        if(CC)
            plotCircle(candC, pixels, width, height, image, 0);
        else
            plotLine(candL, pixels, width, height, image, 0);
        if(i%100==0)
            cerr << "i: " << i << " pb: " << pb << " points#: " << points.size() << "\n";

        //roll random intersections
        int intersectionCoef = 10;
        for(int i = 0; i < 0; i++){
            int C = circles.size();
            int L = lines.size();
            int i1 = rng()%(C+L);
            int i2 = rng()%(C+L);
            if(i1<C&&i2<C){
                auto II = intersec(circles[i1],circles[i2]);
                // cerr << II.l.l << " " << II.l.r << "\n";
                // cerr << II.r.l << " " << II.r.r << "\n";
                ppp(II.l.l,II.l.r,pixels,width,height,0xFF0000);
                ppp(II.r.l,II.r.r,pixels,width,height,0xFF0000);
                if(II.l.l!=-1 && II.l.r!=-1 && abs(II.l.r)<5*width && abs(II.l.l)<5*height)
                if(!isecs.contains(II.l)){
                    points.push_back(norm(II.l));
                    isecs.insert(II.l);
                }
                if(II.r.l!=-1 && II.r.r!=-1 && abs(II.r.r)<5*width && abs(II.r.l)<5*height)
                if(!isecs.contains(II.r)){
                    points.push_back(norm(II.r));
                    isecs.insert(II.r);
                }
                i+=intersectionCoef;
            }
            if(i1<C&&i2>=C){
                // cerr << "cl\n";
                auto II = intersec(circles[i1],lines[i2-C]);
                // cerr << II.l.l << " " << II.l.r << "\n";
                // cerr << II.r.l << " " << II.r.r << "\n";
                ppp(II.l.l,II.l.r,pixels,width,height,0xFF0000);
                ppp(II.r.l,II.r.r,pixels,width,height,0xFF0000);
                if(II.l.l!=-1 && II.l.r!=-1 && abs(II.l.r)<5*width && abs(II.l.l)<5*height)
                if(!isecs.contains(II.l)){
                    points.push_back(norm(II.l));
                    isecs.insert(II.l);
                }
                if(II.r.l!=-1 && II.r.r!=-1 && abs(II.r.r)<5*width && abs(II.r.l)<5*height)
                if(!isecs.contains(II.r)){
                    points.push_back(norm(II.r));
                    isecs.insert(II.r);
                }
                i+=intersectionCoef;
            }
            if(i1>=C&&i2<C){
                // cerr << "lc\n";
                auto II = intersec(circles[i2],lines[i1-C]);
                // cerr << II.l.l << " " << II.l.r << "\n";
                // cerr << II.r.l << " " << II.r.r << "\n";
                ppp(II.l.l,II.l.r,pixels,width,height,0xFF0000);
                ppp(II.r.l,II.r.r,pixels,width,height,0xFF0000);
                if(II.l.l!=-1 && II.l.r!=-1 && abs(II.l.r)<5*width && abs(II.l.l)<5*height)
                if(!isecs.contains(II.l)){
                    points.push_back(norm(II.l));
                    isecs.insert(II.l);
                }
                if(II.r.l!=-1 && II.r.r!=-1 && abs(II.r.r)<5*width && abs(II.r.l)<5*height)
                if(!isecs.contains(II.r)){
                    points.push_back(norm(II.r));
                    isecs.insert(II.r);
                }
                i+=intersectionCoef;
            }
            if(i1>=C&&i2>=C){
                auto II = intersec(lines[i2-C],lines[i1-C]);
                // cerr << II.l << " " << II.r << "\n";
                ppp(II.l,II.r,pixels,width,height,0xFF0000);
                if(II.l!=-1 && II.r!=-1 && abs(II.l)<5*width && abs(II.r)<5*height)
                if(!isecs.contains(II)){
                    points.push_back(norm(II));
                    isecs.insert(II);
                }
                i+=intersectionCoef;
            }
        }
        if(debug)cerr << "endisec\n";
    }
    cerr << "saved image\n";
    saveBMP(fout, pixels, width, height); // Save the image

}
