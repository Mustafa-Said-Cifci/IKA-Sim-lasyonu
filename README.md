# Otonom İKA (İnsansız Kara Aracı) Simülasyon Altyapısı

Bu proje, otonom kara araçlarının yazılım mimarisini C++ kullanarak modelleyen bir simülasyon çalışmasıdır.

Temel amacı, kısıtlı hafızaya (RAM) sahip elektronik ve gömülü sistemlerde araçların güvenli bir şekilde çalışmasını sağlamak ve hafıza taşması (segmentation fault) gibi sistem çökmelerini önleyecek ileri seviye nesne yönelimli kodlama tekniklerini uygulamaktır.

## Sistem Özellikleri

* Modüler Araç Mimarisi: Bütün araçların ortak özelliklerini tutan bir iskelet sistem kurulmuştur. Bu altyapı sayesinde projeye ileride hava (İHA) veya deniz (SİDA) araçları kod karmaşası yaratmadan kalıtım (inheritance) yoluyla eklenebilir.
* Dinamik Hafıza Yönetimi: Araçların telemetri ve sensör verileri, sadece ihtiyaç duyulduğu an hafızada yer kaplar. Sistemin işi bittiğinde bu veriler kalıntı bırakmadan silinir.
* Güvenli Klonlama: Sahadaki bir aracın verileri kopyalanmak istendiğinde, sistemin çökmesini önlemek için eski verinin üzerine yazılmaz; hafızada tamamen bağımsız ve izole yeni bir alan açılır (Deep Copy).
* Araç Birleştirme (Hibrit Mod): İki farklı aracın verileri matematiksel operatörler kullanılarak toplanabilir. Bu sayede batarya ve sensör kapasiteleri birleştirilmiş yeni bir donanım profili oluşturulabilir (Operator Overloading).

## Proje İçeriği ve Sınıf Hiyerarşisi

Sistem, birbirine entegre çalışan iki temel sınıf üzerinden yürütülmektedir:

1. TemelArac Sınıfı (Base Class): Aracın adı, toplam sensör kapasitesi gibi ana bilgileri ve sahadaki aktif araç sayısını tutan ana iskelet yapıdır.
2. ParsIka Sınıfı (Derived Class): Temel yapıyı kullanarak üretilen, kendine ait özel batarya sistemi olan ve saha görev komutlarını icra eden otonom araç sınıfıdır.

## Teknik Altyapı ve Sınıf Fonksiyonları

Sistemin kararlı çalışmasını sağlayan kritik fonksiyonlar ve üstlendikleri görevler aşağıda detaylandırılmıştır:

### Temel Sınıf Operasyonları
* Kurucu Fonksiyonlar (Constructors): Nesne oluşturulduğunda çalışır. Araç ismi ve sensör kapasitesi gibi verileri sisteme kaydeder. Dinamik dizi yapısını (telemetri alanı) bellekte o an tahsis eder.
* Sanal Yıkıcı Fonksiyon (Virtual Destructor): Araç sistemden silindiğinde devreye girer. Dinamik olarak ayrılan belleği işletim sistemine iade ederek sistemin gereksiz RAM tüketmesini (bellek sızıntısı) engeller.
* Kopyalama Yapıcısı (Copy Constructor): Bir aracın yedeği alınırken çalışır. Yeni araç için bellekte tamamen bağımsız bir sensör veri alanı oluşturarak adres çakışmalarını önler.
* Operatör Aşırı Yükleme (Operator+): İki farklı aracın donanımsal güçlerini birleştirmek için tasarlanmıştır. İsimleri uç uca ekler, batarya ve sensör kapasitelerini matematiksel olarak toplayarak yeni bir araç nesnesi döndürür.
* Görev İcra Fonksiyonu: Aracın kimlik bilgilerini ve operasyonel durumunu terminale yazdıran test fonksiyonudur.

### Küresel (Global) Yardımcı Fonksiyonlar
* Enerji Durumu Gösterici (Friend Function): Güvenlik protokolleri gereği dışarıya kapalı olan (protected/private) batarya bilgilerine güvenli bir şekilde erişir. Aracın iç verilerini korurken, harici telemetri ekranlarından takibini sağlar.
* Sistem Mesaj Yazıcısı (Template Function): Evrensel bir loglama yapısıdır. İçine metin veya sayı atılmasından bağımsız olarak veri tipini otomatik tanır ve sistem mesajlarını standart bir formatta ekrana basar.

## Nasıl Çalıştırılır?

Bu projeyi kendi bilgisayarınızda derlemek ve simülasyon çıktısını incelemek için komut satırı üzerinden şu adımları izleyebilirsiniz:

1. Projeyi bilgisayarınıza indirin:
git clone https://github.com/Mustafa-Said-Cifci/IKA-Sim-lasyonu.git

2. Proje klasörüne girin:
cd ika-simulasyon

3. Kodu derleyin:
g++ main.cpp -o ika_sim

4. Simülasyonu başlatın:
./ika_sim