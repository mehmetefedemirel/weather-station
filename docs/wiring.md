# Devre Bağlantıları

Bu doküman Hava Bilgi Sistemi Prototipi için temel bağlantı yapısını gösterir.

## Devre Şeması

![Hava Bilgi Sistemi Devre Şeması](../images/weather-station-wiring.svg)

## Arduino Uno - DHT22

| DHT22 | Arduino Uno |
|---|---|
| VCC | 5V |
| GND | GND |
| DATA | D2 |

> Not: Bazı DHT22 modüllerinde DATA hattı için pull-up direnç modül üzerinde hazır bulunur. Sensör çıplak halde kullanılıyorsa DATA ile VCC arasına 10kΩ direnç eklenebilir.

## Arduino Uno - BMP280

| BMP280 | Arduino Uno |
|---|---|
| VCC | 3.3V / 5V* |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

> *BMP280 modülünün voltaj desteği modele göre değişebilir. Kullandığın modülün 5V uyumlu olduğundan emin ol.

## Arduino Uno - MQ135

| MQ135 | Arduino Uno |
|---|---|
| VCC | 5V |
| GND | GND |
| AO | A0 |

## Arduino Uno - 16x2 I2C LCD

| I2C LCD | Arduino Uno |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

## Arduino Uno - SD Kart Modülü

| SD Kart Modülü | Arduino Uno |
|---|---|
| VCC | 5V / 3.3V* |
| GND | GND |
| CS | D10 |
| MOSI | D11 |
| MISO | D12 |
| SCK | D13 |

> *SD kart modülünün voltaj seviyesi modele göre değişebilir. 5V uyumlu modül kullanmak Arduino Uno ile bağlantıyı kolaylaştırır.

## Dikkat Edilecek Noktalar

- BMP280 ve I2C LCD aynı I2C hattını kullanabilir. Bu nedenle ikisi de A4 ve A5 pinlerine bağlanır.
- BMP280 adresi bazı modüllerde `0x76`, bazı modüllerde `0x77` olabilir. Kod iki adresi de deneyecek şekilde hazırlanmıştır.
- MQ135 sensörü kalibrasyon gerektirebilir. Kodda sensörün ham analog değeri okunur.
- SD kart modülü ve sensörler birlikte kullanıldığında güç beslemesinin kararlı olması önemlidir.
- Bağlantılardan önce modüllerin çalışma voltajları kontrol edilmelidir.
