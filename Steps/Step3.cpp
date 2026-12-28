/*
g++ Steps/Master.cpp -o build/master.exe
.\build\master.exe
ffmpeg -y -i build/cikti.ppm build/cikti.png
*/


#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>

using namespace std;

struct System
{
    int xStart, xEnd, trebleY, bassY;
};

vector<System> idk = {
    {330, 1155, 231, 312},
    {330, 1155, 385, 466},
    {330, 1155, 538, 620},
    {330, 1155, 692, 773},
    {330, 1155, 846, 927}
};

void detect_staves(const vector<uint8_t>& pixels)
{
    for(int y=0; y<1079; y++)
    {   
        bool staffLine = false;
        int blackPixelCount = 0;
        for(int x=0; x<1439; x++)
        {   
            int idx = (y * 1440 + x) * 3;
            if(pixels[idx]<128 && pixels[idx+1]<128 && pixels[idx+2]<128) blackPixelCount++;
            if(blackPixelCount>600) staffLine = true;
        }
        if(staffLine) cout<<y<<endl;
    }   
}

void detect_x(const vector<uint8_t>& pixels)
{
    for(int x=0; x<1439; x++)
    {   
        bool lineX = false;
        int blackPixelCount = 0;
        for(int y=0; y<1079; y++)
        {   
            int idx = (y * 1440 + x) * 3;
            if(pixels[idx]<128 && pixels[idx+1]<128 && pixels[idx+2]<128) blackPixelCount++;
            if(blackPixelCount>120) lineX = true;
        }
        if(lineX) cout<<x<<endl;
    }   
}



void set_pixel(vector<uint8_t>& pixels, int x, int y, uint8_t color)
{
    if (x < 0 || x >= 1440 || y < 0 || y >= 1080) return;
    int idx = (y*1440+x) * 3;
    pixels[idx  ] = color;
    pixels[idx+1] = color;
    pixels[idx+2] = color;
}

void draw_ellipse(vector<uint8_t>& pixels, int cx, int cy, int rx, int ry)
{
    for(int dy = -ry;dy<=ry;dy++)
    {
        for (int dx= -rx;dx<=rx; dx++)
        {
            if ((dx * dx) / double(rx * rx) + (dy * dy) / double(ry * ry) <= 1.0)
            {
                set_pixel(pixels, cx + dx, cy + dy, 0);
            }
        }
    }
    return; 
}

void draw_stem(vector<uint8_t>& pixels, int x, int y1, int y2, int thickness)
{
    for (int y = y1; y<y2;y++)
    {
        for(int t = 0; t<thickness;t++)
        {
            set_pixel(pixels, x + t, y, 0);
        }
    }
    return;
}

int main()
{
    ifstream file("build/sheet_bg.rgb", ios::binary); //dosya okuması
    if(!file) //dosya açık mı değil mi kontrolü
    {
        cout<<"File not open. \n";
        return 1;
    }
    ofstream out("build/cikti.ppm", ios::binary); //yeni dosya üret
    
    size_t size = 1440 * 1080 * 3; 
    vector<uint8_t> pixels(size);     // bellekte 1440x1080x3 baytlık alan oluştur
    file.read(reinterpret_cast<char*>(pixels.data()), size); //file.read(adres, kaç_bayt)

    detect_staves(pixels);
    cout<<endl;
    detect_x(pixels);

    for(int i=0; i<5; i++)
    {
        for(int x=idk[i].xStart; x<=idk[i].xEnd;x+=20)
        {
            draw_ellipse(pixels, x, idk[i].trebleY, 6, 4);
            draw_ellipse(pixels, x, idk[i].bassY, 6, 4);

            draw_stem(pixels, x+5, idk[i].trebleY-25, idk[i].trebleY, 2);
            draw_stem(pixels, x+5, idk[i].bassY-25, idk[i].bassY, 2);
        }
    }
    //draw_ellipse(pixels, 500, 300, 6, 4);
    //draw_stem(pixels, 505, 265, 300, 2);

    out<<"P6\n1440 1080\n255\n";//header oluşturma
    out.write(reinterpret_cast<const char*>(pixels.data()), size);
    // reinterpret_cast, "bellekteki veriye hiç dokunma, sadece derleyiciye onu farklı bir tipmiş gibi yorumla de" gibi bi şey
    
}