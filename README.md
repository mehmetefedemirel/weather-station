# Hava Bilgi Sistemi Prototipi

Arduino Uno, DHT22, BMP280, MQ135, SD kart modülü ve 16x2 LCD ekran kullanılarak sıcaklık, nem, basınç ve hava kalitesi verilerini toplayan çevresel ölçüm prototipi.

## Proje Amacı

Bu projenin amacı, farklı çevresel sensörlerden gelen verileri tek bir mikrodenetleyici üzerinde toplamak, kullanıcıya anlık olarak göstermek ve ileride analiz edilebilecek şekilde kayıt altına alınabilecek bir veri toplama altyapısı oluşturmaktır.

Proje; çoklu sensör okuma, veri işleme, LCD ekran kullanımı ve SD kart ile veri kaydı mantığını öğrenmek için geliştirilmiştir.

## Kullanılan Bileşenler

| Bileşen | Görev |
|---|---|
| Arduino Uno | Ana kontrol birimi |
| DHT22 | Sıcaklık ve nem ölçümü |
| BMP280 | Basınç ölçümü |
| MQ135 | Hava kalitesi / gaz seviyesi ölçümü |
| 16x2 I2C LCD | Anlık verileri gösterme |
| SD kart modülü | Ölçüm verilerini kayıt altına alma |
| Jumper kablolar | Devre bağlantıları |
| Harici güç / USB | Sistemi besleme |

## Çalışma Mantığı

1. Arduino, DHT22 sensöründen sıcaklık ve nem bilgisini okur.
2. BMP280 sensöründen basınç verisi alınır.
3. MQ135 sensöründen analog hava kalitesi değeri okunur.
4. Ölçülen değerler seri monitöre ve LCD ekrana yazdırılır.
5. SD kart modülü aktifse veriler `data.csv` dosyasına kayıt edilir.
6. Sistem belirli aralıklarla ölçüm döngüsünü tekrarlar.

## Gerekli Arduino Kütüphaneleri

Arduino IDE üzerinden aşağıdaki kütüphaneler kurulmalıdır:

- DHT sensor library by Adafruit
- Adafruit Unified Sensor
- Adafruit BMP280 Library
- LiquidCrystal I2C

Arduino IDE içinde:

```text
Tools / Araçlar → Manage Libraries / Kütüphaneleri Yönet → Kütüphane adını ara → Install
```

## Varsayılan Yazılım Ayarları

Kod içinde ölçüm aralığı örnek olarak **5 saniye** ayarlanmıştır.

```cpp
const unsigned long MEASUREMENT_INTERVAL_MS = 5000;
```

MQ135 sensörü analog olarak **A0** pininden okunur. SD kart modülünde CS pini örnek olarak **D10** seçilmiştir.

```cpp
const int MQ135_PIN = A0;
const int SD_CS_PIN = 10;
```

## Bağlantı Özeti

| Modül | Arduino Uno Bağlantısı |
|---|---|
| DHT22 DATA | D2 |
| MQ135 AO | A0 |
| BMP280 SDA | A4 |
| BMP280 SCL | A5 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| SD CS | D10 |
| SD MOSI | D11 |
| SD MISO | D12 |
| SD SCK | D13 |

Daha detaylı bağlantı açıklaması için: [`docs/wiring.md`](docs/wiring.md)

## Devre Şeması

![Hava Bilgi Sistemi Devre Şeması](images/weather-station-wiring.svg)

## Dosya Yapısı

```text
weather-station/
├── README.md
├── code/
│   └── weather_station.ino
├── docs/
│   └── wiring.md
└── images/
    └── weather-station-wiring.svg
```

## Test ve Sonuç

Sistem, sensörlerden alınan verilerin Arduino tarafından okunması, LCD ekrana aktarılması ve SD kart modülüne kayıt edilebilecek yapıda düzenlenmesi üzerine test edilmiştir. Test sürecinde sıcaklık, nem, basınç ve hava kalitesi değerlerinin tek bir sistemde toplanabildiği gözlemlenmiştir.

Bu prototip, çevresel izleme ve veri toplama sistemleri için temel bir altyapı sunar. Gelecek aşamada kablosuz veri aktarımı, web paneli ve grafiksel veri analizi eklenerek daha kapsamlı bir izleme sistemine dönüştürülebilir.

## Gelecek Geliştirmeler

- MQ135 sensörü için daha kararlı kalibrasyon
- ESP32 ile kablosuz veri aktarımı
- Web dashboard entegrasyonu
- Grafiksel veri analizi
- Daha düzenli veri kayıt formatı
- Harici kutu tasarımı ve taşınabilir güç yönetimi

## Geliştirici

**Mehmet Efe Demirel**  
Mekatronik Mühendisliği Öğrencisi  
Otomotiv • Otomasyon • Gömülü Sistemler
