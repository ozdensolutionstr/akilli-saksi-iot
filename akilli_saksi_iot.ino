#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <ESP8266HTTPClient.h>

#define D0 16
#define D1 5
#define D2 4
#define D3 0
#define D4 2
#define D5 14
#define D6 12
#define D7 13
#define D8 15

const char* ssid = "WIFI_SSID_BURAYA";
const char* password = "WIFI_SIFRE_BURAYA";

const int nemSensorPin = A0;
const int rolePin = D1;
const int pompaDurumPin = D2;

int nemDegeri = 0;
bool otomatikSulama = true;
int minNemSeviyesi = 30;

ESP8266WebServer server(80);

void setup() {
  Serial.begin(115200);
  Wire.begin(D6, D5);
  
  pinMode(rolePin, OUTPUT);
  pinMode(pompaDurumPin, OUTPUT);
  digitalWrite(rolePin, LOW);
  digitalWrite(pompaDurumPin, LOW);

  Serial.println();
  Serial.print("Ağa Bağlanılıyor: ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi Bağlantısı Başarılı!");
  Serial.print("Alınan IP Adresi: ");
  Serial.println(WiFi.localIP());


  server.on("/", HTTP_GET, handleRoot);
  server.on("/nem", HTTP_GET, handleNemOku);
  server.on("/sulama/start", HTTP_POST, handleSulamaStart);
  server.on("/sulama/stop", HTTP_POST, handleSulamaStop);
  server.on("/mod", HTTP_POST, handleModDegistir);
  
  server.begin();
  Serial.println("HTTP server başlatıldı");
}

void loop() {
  server.handleClient();
  
  nemDegeri = map(analogRead(nemSensorPin), 1023, 0, 0, 100);
  
  if(otomatikSulama && nemDegeri < minNemSeviyesi && digitalRead(rolePin) == LOW) {
    otomatikSulamaYap();
  }
  
  delay(1000);
}

void otomatikSulamaYap() {
  digitalWrite(rolePin, HIGH);
  digitalWrite(pompaDurumPin, HIGH);
  Serial.println("1");
  Serial.println("Otomatik sulama başlatıldı.");
  delay(3000);
  digitalWrite(rolePin, LOW);
  digitalWrite(pompaDurumPin, LOW);
  Serial.println("Otomatik sulama tamamlandı.");
}

void handleRoot() {
  String html = "<html><head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<title>Akıllı Saksı Kontrol Paneli</title>";
  html += "<link href='https://fonts.googleapis.com/css2?family=Inter:wght@400;500;600;700&display=swap' rel='stylesheet'>";
  html += "<style>";
  html += "* { margin: 0; padding: 0; box-sizing: border-box; }";
  html += "body { font-family: 'Inter', sans-serif; background-color: #121212; color: #e0e0e0; line-height: 1.6; }";
  html += ".container { max-width: 800px; margin: 30px auto; padding: 0 15px; }";
  html += ".card { background-color: #1e1e1e; border-radius: 8px; padding: 25px; margin-bottom: 25px; box-shadow: 0 4px 12px rgba(0, 0, 0, 0.3); transition: transform 0.2s ease-in-out, box-shadow 0.2s ease-in-out; }";
  html += ".card:hover { transform: translateY(-3px); box-shadow: 0 6px 16px rgba(0, 0, 0, 0.4); }";
  html += "h1 { color: #ffffff; text-align: center; margin-bottom: 15px; font-size: 1.8em; font-weight: 600; letter-spacing: 0.5px; }";
  html += "h2 { color: #ffffff; margin-bottom: 15px; font-size: 1.4em; font-weight: 500; }";
  html += ".header-card { background: linear-gradient(135deg, #2c3e50 0%, #1a1a2e 100%); color: #ffffff; padding: 30px 25px; }";
  html += ".header-card h1 { color: #ffffff; margin-bottom: 5px; }";
  html += ".header-card p { text-align: center; font-size: 1em; opacity: 0.8; color: #bdc3c7; }";
  html += ".status-card { display: grid; grid-template-columns: repeat(auto-fit, minmax(180px, 1fr)); gap: 20px; margin-bottom: 30px; }";
  html += ".status-item { text-align: center; padding: 20px 15px; background-color: #2d2d2d; border-radius: 8px; display: flex; flex-direction: column; align-items: center; justify-content: center; transition: background-color 0.2s ease; }";
  html += ".status-item:hover { background-color: #333333; }";
  html += ".status-icon { font-size: 1.4em; margin-bottom: 12px; color: #4a69bd; }";
  html += ".status-label { color: #95a5a6; font-size: 0.8em; font-weight: 600; text-transform: uppercase; margin-bottom: 4px; letter-spacing: 1px; }";
  html += ".status-value { font-size: 1.6em; font-weight: 600; color: #ecf0f1; margin-bottom: 5px; }";
  html += ".status-subtext { font-size: 0.85em; color: #7f8c8d; }";
  html += ".switch-container { display: flex; align-items: center; justify-content: space-between; padding: 15px 0; border-bottom: 1px solid #2d2d2d; }";
  html += ".switch-container:last-child { border-bottom: none; }";
  html += ".switch-label { font-size: 1em; color: #bdc3c7; margin-right: 15px; }";
  html += ".switch { position: relative; display: inline-block; width: 60px; height: 34px; }";
  html += ".switch input { opacity: 0; width: 0; height: 0; }";
  html += ".slider { position: absolute; cursor: pointer; top: 0; left: 0; right: 0; bottom: 0; background-color: #4a4a4a; transition: .4s; }";
  html += ".slider:before { position: absolute; content: \"\"; height: 26px; width: 26px; left: 4px; bottom: 4px; background-color: white; transition: .4s; }";
  html += "input:checked + .slider { background-color: #2ecc71; }";
  html += "input:not(:checked) + .slider { background-color: #e74c3c; }";
  html += "input:focus + .slider { box-shadow: 0 0 1px #2ecc71; }";
  html += "input:checked + .slider:before { transform: translateX(26px); }";
  html += ".slider.round { border-radius: 34px; }";
  html += ".slider.round:before { border-radius: 50%; }";
  html += ".switch-status { font-size: 0.9em; font-weight: 600; padding: 5px 10px; border-radius: 4px; color: #ffffff; }";
  html += ".status-on { background-color: #27ae60; }";
  html += ".status-off { background-color: #c0392b; }";
  html += ".chart-container { width: 100%; height: 250px; margin-top: 30px; }";
  html += ".alert .status-icon { color: #e74c3c; }";
  html += ".alert .status-value { color: #e74c3c; }";
  html += ".upload-btn { padding: 12px 20px; background: linear-gradient(135deg, #3498db 0%, #2980b9 100%); color: white; border: none; border-radius: 6px; cursor: pointer; font-size: 1em; font-weight: 500; transition: all 0.2s ease; display: inline-block; }";
  html += ".upload-btn:hover { background: linear-gradient(135deg, #2980b9 0%, #2471a3 100%); transform: translateY(-2px); box-shadow: 0 4px 8px rgba(0,0,0,0.3); }";
  html += ".upload-btn:active { transform: translateY(0); box-shadow: 0 2px 4px rgba(0,0,0,0.3); }";
  html += ".file-input { margin-bottom: 15px; color: #bdc3c7; display: block; }";
  html += ".result-container { margin-top: 20px; padding: 15px; background-color: #2d2d2d; border-radius: 6px; min-height: 100px; white-space: pre-line; }";
  html += ".loading { text-align: center; font-style: italic; color: #95a5a6; }";
  html += "@media (max-width: 600px) { .container { margin-top: 15px; } h1 { font-size: 1.5em; } .card { padding: 20px; } .status-card { grid-template-columns: 1fr; } }";
  html += "</style>";
  html += "<script src='https://cdn.jsdelivr.net/npm/chart.js'></script>";
  html += "</head><body><div class='container'>";
  
  html += "<div class='card header-card'>";
  html += "<h1>Akıllı Saksı Sistemi</h1>";
  html += "<p>Toprak nemini izleyin ve sulamayı kontrol edin.</p>";
  html += "</div>";
  
  html += "<div class='card'>";
  html += "<div class='status-card'>";
  
  html += "<div class='status-item" + String(nemDegeri < minNemSeviyesi ? " alert" : "") + "'>";
  html += "<div class='status-icon'>NEM</div>";
  html += "<div class='status-label'>Toprak Nemi</div>";
  html += "<div class='status-value'>%" + String(nemDegeri) + "</div>";
  html += "<div class='status-subtext'>" + String(nemDegeri < minNemSeviyesi ? "Sulama Gerekiyor" : "Normal Seviyede") + "</div>";
  html += "</div>";
  
  html += "<div class='status-item'>";
  html += "<div class='status-icon'>" + String(otomatikSulama ? "OTO" : "MAN") + "</div>";
  html += "<div class='status-label'>Çalışma Modu</div>";
  html += "<div class='status-value'>" + String(otomatikSulama ? "Otomatik" : "Manuel") + "</div>";
  html += "<div class='status-subtext'>&nbsp;</div>";
  html += "</div>";
  
  html += "<div class='status-item'>";
  html += "<div class='status-icon'>" + String(digitalRead(rolePin) ? "AKTIF" : "PASIF") + "</div>";
  html += "<div class='status-label'>Sulama Durumu</div>";
  html += "<div class='status-value'>" + String(digitalRead(rolePin) ? "Aktif" : "Beklemede") + "</div>";
  html += "<div class='status-subtext'>&nbsp;</div>";
  html += "</div>";
  
  html += "</div>";
  
  html += "<div class='card'>";
  html += "<h2>Kontroller</h2>";

  bool sulamaAktif = digitalRead(rolePin) == HIGH;
  html += "<div class='switch-container'>";
  html += "  <span class='switch-label'>Manuel Sulama</span>";
  html += "  <label class='switch'>";
  html += "    <input type='checkbox' id='manual-switch' " + String(sulamaAktif ? "checked" : "") + " onchange='toggleManualWatering(this.checked)'>";
  html += "    <span class='slider round'></span>";
  html += "  </label>";
  html += "  <span id='manual-switch-status' class='switch-status " + String(sulamaAktif ? "status-on" : "status-off") + "'>" + String(sulamaAktif ? "AÇIK" : "KAPALI") + "</span>";
  html += "</div>";

  html += "<div class='switch-container'>";
  html += "  <span class='switch-label'>Otomatik Mod</span>";
  html += "  <label class='switch'>";
  html += "    <input type='checkbox' id='auto-switch' " + String(otomatikSulama ? "checked" : "") + " onchange='toggleAutoMode()'>";
  html += "    <span class='slider round'></span>";
  html += "  </label>";
  html += "  <span id='auto-switch-status' class='switch-status " + String(otomatikSulama ? "status-on" : "status-off") + "'>" + String(otomatikSulama ? "AÇIK" : "KAPALI") + "</span>";
  html += "</div>";

  html += "</div>";

  html += "<div class='card'>";
  html += "<div class='chart-container'>";
  html += "<canvas id='nemGrafik'></canvas>";
  html += "</div>";
  html += "</div>";
  
  html += "<div class='card'>";
  html += "<h2>Bitki Analizi</h2>";
  html += "<p style='margin-bottom: 15px; color: #95a5a6;'>Bitkinin fotoğrafını yükleyerek türünü ve durumunu öğrenin</p>";
  html += "<input type='file' id='plant-image-input' accept='image/*' class='file-input'>";
  html += "<button id='analyze-button' class='upload-btn'>Fotoğrafı Analiz Et</button>";
  html += "<div id='analysis-result' class='result-container'>Bir bitki fotoğrafı yükleyerek analiz edin.</div>";
  html += "</div>";

  html += "<script>";
  html += "let nemVerileri = [];";
  html += "let nemGrafik;";
  html += "let selectedFile = null;";
  
  html += "function grafikGuncelle(yeniDeger) {";
  html += "  const zaman = new Date().toLocaleTimeString([], { hour: '2-digit', minute: '2-digit', second: '2-digit' });";
  html += "  nemVerileri.push({x: zaman, y: yeniDeger});";
  html += "  if(nemVerileri.length > 15) nemVerileri.shift();";
  html += "  if(nemGrafik) { nemGrafik.update(); }";
  html += "}";
  
  html += "async function toggleManualWatering(isChecked) {";
  html += "  const endpoint = isChecked ? '/sulama/start' : '/sulama/stop';";
  html += "  try {";
  html += "    const response = await fetch(endpoint, {method: 'POST'});";
  html += "    if(response.ok) { setTimeout(() => location.reload(), 300); } else { console.error('Manuel sulama değiştirilemedi. Durum:', response.status); location.reload(); }";
  html += "  } catch(e) { console.error('Manuel sulama hatası:', e); location.reload(); }";
  html += "}";

  html += "async function toggleAutoMode() {";
  html += "  try {";
  html += "    const response = await fetch('/mod', {method: 'POST'});";
  html += "    if(response.ok) { setTimeout(() => location.reload(), 300); } else { console.error('Otomatik mod değiştirilemedi.'); location.reload(); }";
  html += "  } catch(e) { console.error('Mod değiştirme hatası:', e); location.reload(); }";
  html += "}";

  html += "async function nemOku() {";
  html += "  try { const response = await fetch('/nem'); const nem = await response.text(); grafikGuncelle(parseInt(nem)); } catch(e) { console.error('Nem okuma hatası:', e); }";
  html += "}";
  
  html += "document.getElementById('plant-image-input').addEventListener('change', function(event) {";
  html += "  selectedFile = event.target.files[0];";
  html += "  if(selectedFile) {";
  html += "    document.getElementById('analysis-result').textContent = 'Fotoğraf seçildi: ' + selectedFile.name;";
  html += "    document.getElementById('analyze-button').style.backgroundColor = '#2ecc71';";
  html += "  }";
  html += "});";

  html += "document.getElementById('analyze-button').addEventListener('click', analyzePlantImage);";
  
  html += "async function analyzePlantImage() {";
  html += "  const resultDiv = document.getElementById('analysis-result');";
  html += "  if (!selectedFile) {";
  html += "    resultDiv.textContent = 'Lütfen önce bir bitki fotoğrafı seçin.';";
  html += "    return;";
  html += "  }";
  
  html += "  resultDiv.innerHTML = '<div class=\"loading\">Bitki analiz ediliyor, lütfen bekleyin...</div>';";
  html += "  document.getElementById('analyze-button').disabled = true;";
  html += "  document.getElementById('analyze-button').style.opacity = '0.7';";
  
  html += "  const apiKey = 'API_ANAHTARINIZ_BURAYA';"; 
  html += "  const apiUrl = 'https://generativelanguage.googleapis.com/v1/models/gemini-2.0-flash:generateContent?key=' + apiKey;";
  
  html += "  const reader = new FileReader();";
  html += "  reader.onloadend = async function() {";
  html += "    const base64Data = reader.result.split(',')[1];";
  
  html += "    const requestBody = {";
  html += "      contents: [{";
  html += "        parts: [";
  html += "          { text: 'Bitkinin türünü söyle , Bu bitkinin türünü tespit et ve durumunu değerlendir. Toprak nemi, ışık ihtiyacı, genel sağlık durumu hakkında özet bilgi ver. Cevabı Türkçe olarak ver.' },";
  html += "          { inline_data: { mime_type: selectedFile.type, data: base64Data } }";
  html += "        ]";
  html += "      }]";
  html += "    };";
  
  html += "    try {";
  html += "      const response = await fetch(apiUrl, {";
  html += "        method: 'POST',";
  html += "        headers: { 'Content-Type': 'application/json' },";
  html += "        body: JSON.stringify(requestBody)";
  html += "      });";
  
  html += "      if (!response.ok) {";
  html += "        const errorText = await response.text();";
  html += "        resultDiv.innerHTML = 'API hatası: ' + errorText;";
  html += "        console.error('API hatası:', errorText);";
  html += "      } else {";
  html += "        const data = await response.json();";
  html += "        if (data.candidates && data.candidates[0] && data.candidates[0].content) {";
  html += "          const text = data.candidates[0].content.parts[0].text;";
  html += "          const formattedText = text.replace(/\\*\\*(.*?)\\*\\*/g, function(match, text) {";
  html += "            return '<strong>' + text.toUpperCase() + '</strong>';";
  html += "          }).replace(/\\n/g, '<br>');";
  html += "          resultDiv.innerHTML = formattedText;";
  html += "        } else {";
  html += "          resultDiv.innerHTML = 'Analiz sonucu alınamadı. API yanıt formatı beklenenden farklı.';";
  html += "          console.error('Beklenmedik yanıt formatı:', data);";
  html += "        }";
  html += "      }";
  html += "    } catch (error) {";
  html += "      resultDiv.innerHTML = 'Analiz sırasında bir hata oluştu: ' + error.message;";
  html += "      console.error('Analiz hatası:', error);";
  html += "    } finally {";
  html += "      document.getElementById('analyze-button').disabled = false;";
  html += "      document.getElementById('analyze-button').style.opacity = '1';";
  html += "    }";
  html += "  };";
  
  html += "  reader.onerror = function(error) {";
  html += "    resultDiv.innerHTML = 'Dosya okuma hatası: ' + error;";
  html += "    document.getElementById('analyze-button').disabled = false;";
  html += "    document.getElementById('analyze-button').style.opacity = '1';";
  html += "  };";
  
  html += "  reader.readAsDataURL(selectedFile);";
  html += "}";
  
  html += "window.onload = function() {";
  html += "  const ctx = document.getElementById('nemGrafik').getContext('2d');";
  html += "  nemGrafik = new Chart(ctx, {";
  html += "    type: 'line',";
  html += "    data: {";
  html += "      datasets: [{";
  html += "        label: 'Nem Değişimi (%)',";
  html += "        data: nemVerileri,";
  html += "        borderColor: '#3498db',";
  html += "        backgroundColor: 'rgba(52, 152, 219, 0.1)',";
  html += "        borderWidth: 2,";
  html += "        pointBackgroundColor: '#3498db',";
  html += "        pointRadius: 3,";
  html += "        tension: 0.3,";
  html += "        fill: true";
  html += "      }]";
  html += "    },";
  html += "    options: {";
  html += "      responsive: true,";
  html += "      maintainAspectRatio: false,";
  html += "      scales: {";
  html += "        y: { beginAtZero: true, max: 100, grid: { color: 'rgba(255,255,255,0.05)' }, ticks: { color: '#95a5a6' } },";
  html += "        x: { grid: { display: false }, ticks: { color: '#95a5a6' } }";
  html += "      },";
  html += "      plugins: {";
  html += "        legend: { display: true, position: 'bottom', labels: { color: '#e0e0e0' } }";
  html += "      }";
  html += "    }";
  html += "  });";
  html += "  nemOku();";
  html += "  setInterval(nemOku, 5000);";
  html += "};";
  html += "</script></div></body></html>";
  
  server.send(200, "text/html", html);
}

void handleNemOku() {
  server.send(200, "text/plain", String(nemDegeri));
}

void handleSulamaStart() {
  if (!otomatikSulama) {
     digitalWrite(rolePin, HIGH);
     digitalWrite(pompaDurumPin, HIGH);
     Serial.println("1");
     server.send(200, "text/plain", "Manuel Sulama Basladi");
     Serial.println("Manuel sulama başlatıldı.");
  } else {
     server.send(403, "text/plain", "Otomatik mod aktifken manuel sulama yapilamaz.");
  }
}

void handleSulamaStop() {
  digitalWrite(rolePin, LOW);
  digitalWrite(pompaDurumPin, LOW);
  server.send(200, "text/plain", "Manuel Sulama Durduruldu");
  Serial.println("Manuel sulama durduruldu.");
}

void handleModDegistir() {
  otomatikSulama = !otomatikSulama;
  if (digitalRead(rolePin) == HIGH) {
      digitalWrite(rolePin, LOW);
      digitalWrite(pompaDurumPin, LOW);
      Serial.println("Mod değiştirildi, manuel sulama durduruldu.");
  }
  server.send(200, "text/plain", String(otomatikSulama ? "Otomatik" : "Manuel"));
  Serial.print("Çalışma modu değiştirildi: ");
  Serial.println(otomatikSulama ? "Otomatik" : "Manuel");
}