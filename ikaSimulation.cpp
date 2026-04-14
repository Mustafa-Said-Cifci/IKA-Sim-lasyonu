#include <iostream>
#include <string>
using namespace std;

class TemelArac{
    public :
        virtual void gorevIcraet() = 0;
        static int aktifAracSayisi;
        TemelArac() = default;
        TemelArac(string ad , int boyut);
        ~TemelArac();

    protected :
        string modelAdi;
        int veriBoyutu;
        double *telemetriVerisi;
};

class ParsIka : public TemelArac{
    public :
        ParsIka(string ad , double mah , int boyut);
        ParsIka(const ParsIka &kaynak);
        ParsIka operator+(const ParsIka &kaynak);
        void gorevIcraet();
        friend void enerjiSeviyesiGoster(const ParsIka&);
    
    private :
        double bataryaKapasite;
};

int TemelArac :: aktifAracSayisi = 0;

TemelArac :: TemelArac(string ad , int boyut) : modelAdi(ad) , veriBoyutu(boyut){
    telemetriVerisi = new double[boyut];
    for(int i = 0 ; i < boyut ; i++)
        telemetriVerisi[i] = 0;
    aktifAracSayisi++;
}

TemelArac :: ~TemelArac(){
    delete[] telemetriVerisi;
    aktifAracSayisi--;
}

ParsIka :: ParsIka(string ad , double mah , int boyut) : TemelArac(ad , boyut) , bataryaKapasite(mah) {}


ParsIka :: ParsIka(const ParsIka &kaynak) : TemelArac(kaynak.modelAdi , kaynak.veriBoyutu){
    bataryaKapasite = kaynak.bataryaKapasite;
    for(int i = 0 ; i < veriBoyutu ; i++)
        telemetriVerisi[i] = kaynak.telemetriVerisi[i];
}

ParsIka ParsIka :: operator+(const ParsIka &kaynak){
    string ad1 = modelAdi + kaynak.modelAdi;
    int boyut1 = veriBoyutu + kaynak.veriBoyutu;
    double batarya1 = bataryaKapasite + kaynak.bataryaKapasite;
    return ParsIka(ad1 , batarya1 , boyut1);
}

void ParsIka :: gorevIcraet(){
    cout << modelAdi << " goreve basladi!" << endl;
}


template <class T>
void sistemMesajiYazdir(T mesaj){
    cout << mesaj << endl;    
}

void enerjiSeviyesiGoster(const ParsIka &kaynak){
    cout << kaynak.bataryaKapasite << endl;
}

int main() {
   
    sistemMesajiYazdir("Simulasyon Baslatiliyor...");
    sistemMesajiYazdir(2026);

    ParsIka* ika1 = new ParsIka("PARS-Alpha", 5, 5000.0f);
    
    ika1->gorevIcraet();

    enerjiSeviyesiGoster(*ika1);

    sistemMesajiYazdir("Ika1 kopyalaniyor (Ika2 olusturuluyor)...");
    ParsIka ika2 = *ika1; 
    ika2.gorevIcraet();

    sistemMesajiYazdir("Ika1 ve Ika2 birlestiriliyor (Hibrit Mod)...");
    ParsIka hibrit = *ika1 + ika2; 
    hibrit.gorevIcraet();
    enerjiSeviyesiGoster(hibrit);

    cout << "Sistemdeki Toplam Arac Sayisi: " << TemelArac::aktifAracSayisi << endl;

    sistemMesajiYazdir("Ika1 siliniyor...");
    delete ika1; 

    cout << "Kalan Arac Sayisi: " << TemelArac::aktifAracSayisi << endl;

    sistemMesajiYazdir("Simulasyon Tamamlandi.");
    
    return 0;
}

