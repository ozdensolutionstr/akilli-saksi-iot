# 🌱 Akıllı Saksı IoT Sistemi

ESP8266 tabanlı, WiFi destekli akıllı saksı sulama sistemi. Toprak nem seviyesini sürekli izler, otomatik veya manuel sulama yapar, modern web arayüzü sunar ve Gemini AI ile bitki analizi yapabilir.

## 📋 Proje Özeti

Bu proje, IoT teknolojilerini kullanarak bitki bakımını otomatikleştiren bir sistemdir. Toprak nem sensörü ile sürekli nem ölçümü yapar, belirlenen eşik değerin altına düştüğünde otomatik olarak sulama yapar veya kullanıcının manuel kontrolüne açıktır. Modern web arayüzü sayesinde tüm kontrol ve izleme işlemleri internet üzerinden yapılabilir.

## ✨ Özellikler

### 🔧 Temel Özellikler
- **Otomatik Nem Ölçümü**: Toprak nem seviyesini sürekli olarak ölçer (%0-100)
- **Otomatik Sulama**: Nem minimum seviyenin altına düştüğünde otomatik sulama başlatır
- **Manuel Kontrol**: Web arayüzü üzerinden manuel sulama başlatma/durdurma
- **Çift Mod Sistemi**: Otomatik ve Manuel mod arasında geçiş yapılabilir
- **Güvenlik Kontrolü**: Otomatik mod aktifken manuel sulama devre dışı bırakılır

### 🌐 Web Arayüzü
- **Modern Koyu Tema**: Göz dostu, modern ve responsive tasarım
- **Gerçek Zamanlı İzleme**: Anlık nem değeri, çalışma modu ve sulama durumu görüntülenir
- **İnteraktif Grafikler**: Chart.js ile nem değişim grafiği (son 15 ölçüm)
- **Switch Kontrolleri**: Modern toggle switch'ler ile kolay kontrol
- **Mobil Uyumlu**: Tüm cihazlardan erişilebilir responsive tasarım

### 🤖 AI Destekli Bitki Analizi
- **Fotoğraf Yükleme**: Bitki fotoğrafı yükleyerek analiz yapabilme
- **Gemini AI Entegrasyonu**: Google Gemini 2.0 Flash API ile bitki türü tespiti
- **Detaylı Raporlama**: Bitki türü, sağlık durumu, nem ve ışık ihtiyaçları hakkında bilgi

### 🔌 RESTful API
- **Endpoint'ler**: Nem okuma, sulama kontrolü ve mod değiştirme için API
- **HTTP Metodları**: GET ve POST metodları ile RESTful yapı

## 🛠️ Teknik Detaylar

### Kullanılan Bileşenler
- **ESP8266 (NodeMCU)**: WiFi modülü ve mikrodenetleyici
- **Toprak Nem Sensörü (Analog)**: A0 pinine bağlı analog nem sensörü
- **Röle Modülü**: D1 pinine bağlı, pompa kontrolü için
- **LED Göstergesi**: D2 pinine bağlı, pompa durum göstergesi

### Pin Bağlantıları

| Bileşen | Pin | GPIO | Açıklama |
|---------|-----|------|----------|
| Toprak Nem Sensörü | A0 | - | Analog nem ölçümü |
| Röle Modülü | D1 | GPIO5 | Pompa kontrolü |
| Durum LED'i | D2 | GPIO4 | Pompa durum göstergesi |
| I2C SDA | D6 | GPIO12 | I2C veri hattı |
| I2C SCL | D5 | GPIO14 | I2C saat hattı |

### Yazılım Mimarisi

#### Ana Fonksiyonlar
- `setup()`: WiFi bağlantısı, pin konfigürasyonu ve web sunucusu başlatma
- `loop()`: Ana döngü - nem ölçümü ve otomatik sulama kontrolü
- `otomatikSulamaYap()`: Otomatik sulama işlemini gerçekleştirir (3 saniye)

#### Web Sunucusu İşleyicileri
- `handleRoot()`: Ana web arayüzü HTML sayfası
- `handleNemOku()`: Nem değeri API endpoint'i
- `handleSulamaStart()`: Manuel sulama başlatma endpoint'i
- `handleSulamaStop()`: Manuel sulama durdurma endpoint'i
- `handleModDegistir()`: Otomatik/Manuel mod değiştirme endpoint'i

### Çalışma Mantığı

#### Otomatik Mod
1. Sistem her saniye toprak nem değerini ölçer
2. Nem değeri minimum seviyenin (varsayılan %30) altına düştüğünde kontrol yapılır
3. Eğer röle kapalıysa (sulama aktif değilse) otomatik sulama başlatılır
4. Röle 3 saniye süreyle açık kalır (pompa çalışır)
5. Süre dolduğunda röle kapatılır ve LED söner

#### Manuel Mod
1. Otomatik mod devre dışı bırakılır
2. Kullanıcı web arayüzünden manuel sulama switch'ini açabilir
3. Switch açıldığında `/sulama/start` endpoint'ine POST isteği gönderilir
4. Röle açılır ve pompa çalışmaya başlar
5. Kullanıcı istediği zaman switch'i kapatarak `/sulama/stop` ile durdurabilir

#### Mod Değiştirme Güvenliği
- Otomatik mod aktifken manuel sulama başlatılamaz (403 hatası)
- Mod değiştirildiğinde eğer manuel sulama aktifse otomatik olarak durdurulur

### Web Arayüzü Özellikleri

#### Durum Kartları
- **Nem Durumu**: Anlık nem yüzdesi ve uyarı durumu
- **Çalışma Modu**: Otomatik/Manuel mod gösterimi
- **Sulama Durumu**: Aktif/Beklemede durumu

#### Kontrol Paneli
- **Manuel Sulama Switch**: Toggle ile açma/kapama
- **Otomatik Mod Switch**: Toggle ile mod değiştirme
- Her switch'in yanında görsel durum göstergesi (yeşil/kırmızı)

#### Grafik Özellikleri
- Chart.js kütüphanesi ile dinamik çizgi grafiği
- Son 15 ölçümü gösterir (FIFO mantığı)
- Her 5 saniyede bir otomatik güncellenir
- Responsive tasarım ile tüm ekran boyutlarına uyumlu

#### Bitki Analizi
- Drag & drop veya seçim ile fotoğraf yükleme
- Base64 encoding ile fotoğrafı Gemini API'ye gönderme
- API anahtarını kod içinde tanımlama gereklidir
- Türkçe yanıt alabilme

## 🌐 API Endpoints

### `GET /`
Ana kontrol paneli HTML sayfasını döndürür.

### `GET /nem`
Mevcut nem değerini yüzde olarak döndürür.

**Örnek Yanıt:**
```
45
```

### `POST /sulama/start`
Manuel mod aktifken sulama işlemini başlatır.

**Örnek Yanıt (Başarılı):**
```
Manuel Sulama Basladi
```

**Örnek Yanıt (Hata):**
```
Otomatik mod aktifken manuel sulama yapilamaz.
```
*HTTP Status: 403*

### `POST /sulama/stop`
Manuel sulama işlemini durdurur.

**Örnek Yanıt:**
```
Manuel Sulama Durduruldu
```

### `POST /mod`
Otomatik ve Manuel mod arasında geçiş yapar.

**Örnek Yanıt:**
```
Otomatik
```
veya
```
Manuel
```

## ⚙️ Yapılandırma

### WiFi Ayarları
Kod içinde WiFi SSID ve şifresini ayarlayın:

```cpp
const char* ssid = "WIFI_SSID_BURAYA";
const char* password = "WIFI_SIFRE_BURAYA";
```

### Minimum Nem Seviyesi
Otomatik sulama için eşik değeri:

```cpp
int minNemSeviyesi = 30;  // Minimum nem seviyesi (%)
```

### Sulama Süresi
Otomatik sulama süresi (milisaniye):

```cpp
delay(3000);  // 3 saniye (3000 ms)
```

### Gemini API Anahtarı
Bitki analizi için Google Gemini API anahtarı:

Web arayüzündeki JavaScript kodunda:
```javascript
const apiKey = 'API_ANAHTARINIZ_BURAYA';
```

**Not:** API anahtarını güvenli bir şekilde saklayın. Üretim ortamında environment variable kullanın.

## 📊 Sistem Akışı

```
Başlangıç
    ↓
WiFi Bağlantısı
    ↓
Web Sunucusu Başlatma
    ↓
┌─────────────────┐
│   Ana Döngü     │
│  (Her saniye)   │
└─────────────────┘
    ↓
Nem Ölçümü
    ↓
┌─────────────────┐
│ Otomatik Mod?   │
└─────────────────┘
    ↓
    ├─→ Evet → Nem < Min? → Evet → Otomatik Sulama (3 sn)
    │                              ↓
    │                          Sulama Tamamlandı
    │
    └─→ Hayır → Manuel Kontrol Bekliyor
                 ↓
            Web Arayüzü Kontrolü
```

## 🔒 Güvenlik Notları

1. **WiFi Kimlik Bilgileri**: WiFi şifresini kod içinde saklamak güvenlik riski oluşturabilir. Üretim ortamında güvenli bir yapılandırma yöntemi kullanın.

2. **API Anahtarları**: Gemini API anahtarını client-side kodda saklamak güvenlik riski oluşturur. Backend proxy kullanarak API anahtarını koruyun.

3. **Web Arayüzü**: Şu anda kimlik doğrulama mekanizması yoktur. Herkes IP adresini bilirse sisteme erişebilir.

4. **Sulama Güvenliği**: Sistem sulama süresini ve minimum nem seviyesini kontrol eder, ancak aşırı sulamayı önlemek için ek güvenlik mekanizmaları eklenebilir.

## 🚀 Gelecek Geliştirmeler

- [ ] Kimlik doğrulama sistemi (kullanıcı adı/şifre)
- [ ] Veritabanı entegrasyonu (nem geçmişi kaydı)
- [ ] E-posta/SMS bildirimleri
- [ ] Çoklu bitki desteği
- [ ] I2C sensör entegrasyonu (OLED ekran için hazır)
- [ ] OTA (Over-The-Air) güncelleme desteği
- [ ] MQTT entegrasyonu (IoT platform entegrasyonu)
- [ ] Zamanlayıcı tabanlı sulama
- [ ] Backend proxy ile API anahtarı koruması
- [ ] Mobil uygulama entegrasyonu

## 📚 Kullanılan Kütüphaneler

```cpp
#include <ESP8266WiFi.h>        // WiFi bağlantısı
#include <ESP8266WebServer.h>   // Web sunucusu
#include <Wire.h>               // I2C iletişimi (gelecekte kullanım için)
#include <ESP8266HTTPClient.h>  // HTTP istemci (gelecekte kullanım için)
```

### Web Kütüphaneleri
- **Chart.js**: Grafik çizimi için (CDN üzerinden yüklenir)
- **Google Fonts (Inter)**: Modern tipografi için
- **Google Gemini API**: Bitki analizi için

## 📝 Lisans

Bu proje eğitim amaçlı geliştirilmiştir.

## 🤝 Katkıda Bulunma

Proje geliştirmeye açıktır. Önerileriniz ve katkılarınız için issue açabilir veya pull request gönderebilirsiniz.

---

**Not**: Bu sistem toprak nem sensörü, röle modülü ve su pompası ile birlikte kullanılmak üzere tasarlanmıştır. Elektriksel bağlantıları yaparken güvenlik önlemlerini almayı unutmayın. 12V veya 24V pompa kullanıyorsanız uygun güç kaynağı ve röle kullanın.

**Geliştirici**: Işık Üniversitesi IoT Projesi

