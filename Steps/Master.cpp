#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>
//
using namespace std;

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

    draw_ellipse(pixels, 500, 300, 6, 4);
    draw_stem(pixels, 505, 265, 300, 2);

    out<<"P6\n1440 1080\n255\n";//header oluşturma
    out.write(reinterpret_cast<const char*>(pixels.data()), size);
    // reinterpret_cast, "bellekteki veriye hiç dokunma, sadece derleyiciye onu farklı bir tipmiş gibi yorumla de" gibi bi şey
    
}