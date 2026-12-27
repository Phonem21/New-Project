#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>

using namespace std;

int main()
{
    // a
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

    out<<"P6\n1440 1080\n255\n";//header oluşturma
    out.write(reinterpret_cast<const char*>(pixels.data()), size);
    // reinterpret_cast, "bellekteki veriye hiç dokunma, sadece derleyiciye onu farklı bir tipmiş gibi yorumla de" gibi bi şey
    
}