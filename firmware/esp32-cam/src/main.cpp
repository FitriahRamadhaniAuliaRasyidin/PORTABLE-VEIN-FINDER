#include <Arduino.h>
#include <WiFi.h>
#include "esp_camera.h"
#include "esp_http_server.h"
#include "camera_pins.h"

// Default access point credentials are placeholders only.
// For local development, create secrets.h (ignored by Git) with:
// #define WIFI_AP_SSID "your-device-name"
// #define WIFI_AP_PASSWORD "your-password-8chars-min"
#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #define WIFI_AP_SSID "PortableVeinFinder"
  #define WIFI_AP_PASSWORD "change-me-123"
#endif

static httpd_handle_t camera_httpd = nullptr;
static httpd_handle_t stream_httpd = nullptr;
static const char *STREAM_CONTENT_TYPE = "multipart/x-mixed-replace;boundary=frame";
static const char *STREAM_BOUNDARY = "\r\n--frame\r\n";
static const char *STREAM_PART = "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n";

static const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!doctype html><html lang="id"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Portable Vein Finder</title>
<style>body{font-family:Arial,sans-serif;background:#f4f5f7;color:#17243a;margin:0;padding:20px;text-align:center}
main{max-width:900px;margin:auto;background:white;padding:20px;border-radius:14px}
img{width:100%;max-width:800px;background:#111;min-height:180px;object-fit:contain}
small{display:block;margin-top:12px;color:#555}</style></head>
<body><main><h2>Portable Vein Finder</h2><p>ESP32-CAM / OV2640 - Local Wi-Fi stream</p>
<img id="stream" alt="Live camera stream"><small id="status">Menghubungkan ke kamera...</small></main>
<script>const host=location.hostname||'192.168.4.1';document.getElementById('stream').src='http://'+host+':81/stream';
document.getElementById('stream').onload=()=>document.getElementById('status').textContent='Streaming aktif';
document.getElementById('stream').onerror=()=>document.getElementById('status').textContent='Stream belum tersedia. Periksa koneksi dan firmware.';</script>
</body></html>)rawliteral";

static esp_err_t index_handler(httpd_req_t *req) {
  httpd_resp_set_type(req, "text/html; charset=utf-8");
  return httpd_resp_send(req, INDEX_HTML, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t stream_handler(httpd_req_t *req) {
  esp_err_t res = httpd_resp_set_type(req, STREAM_CONTENT_TYPE);
  if (res != ESP_OK) return res;
  httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
  while (true) {
    camera_fb_t *fb = esp_camera_fb_get();
    if (!fb) {
      Serial.println("Gagal memperoleh frame kamera");
      res = ESP_FAIL;
      break;
    }
    res = httpd_resp_send_chunk(req, STREAM_BOUNDARY, strlen(STREAM_BOUNDARY));
    if (res == ESP_OK) {
      char part[64];
      const size_t hlen = snprintf(part, sizeof(part), STREAM_PART, fb->len);
      res = httpd_resp_send_chunk(req, part, hlen);
    }
    if (res == ESP_OK) {
      res = httpd_resp_send_chunk(req, reinterpret_cast<const char *>(fb->buf), fb->len);
    }
    esp_camera_fb_return(fb);
    if (res != ESP_OK) break;  // browser disconnected or transmission failed
  }
  return res;
}

static void start_servers() {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.server_port = 80;
  config.ctrl_port = 32768;
  httpd_uri_t index_uri = { .uri = "/", .method = HTTP_GET, .handler = index_handler, .user_ctx = nullptr };
  if (httpd_start(&camera_httpd, &config) == ESP_OK) {
    httpd_register_uri_handler(camera_httpd, &index_uri);
  }

  config.server_port = 81;
  config.ctrl_port = 32769;
  httpd_uri_t stream_uri = { .uri = "/stream", .method = HTTP_GET, .handler = stream_handler, .user_ctx = nullptr };
  if (httpd_start(&stream_httpd, &config) == ESP_OK) {
    httpd_register_uri_handler(stream_httpd, &stream_uri);
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("\nPortable Vein Finder - boot");

  camera_config_t camera_config = {};
  camera_config.ledc_channel = LEDC_CHANNEL_0;
  camera_config.ledc_timer = LEDC_TIMER_0;
  camera_config.pin_d0 = Y2_GPIO_NUM;
  camera_config.pin_d1 = Y3_GPIO_NUM;
  camera_config.pin_d2 = Y4_GPIO_NUM;
  camera_config.pin_d3 = Y5_GPIO_NUM;
  camera_config.pin_d4 = Y6_GPIO_NUM;
  camera_config.pin_d5 = Y7_GPIO_NUM;
  camera_config.pin_d6 = Y8_GPIO_NUM;
  camera_config.pin_d7 = Y9_GPIO_NUM;
  camera_config.pin_xclk = XCLK_GPIO_NUM;
  camera_config.pin_pclk = PCLK_GPIO_NUM;
  camera_config.pin_vsync = VSYNC_GPIO_NUM;
  camera_config.pin_href = HREF_GPIO_NUM;
  camera_config.pin_sccb_sda = SIOD_GPIO_NUM;
  camera_config.pin_sccb_scl = SIOC_GPIO_NUM;
  camera_config.pin_pwdn = PWDN_GPIO_NUM;
  camera_config.pin_reset = RESET_GPIO_NUM;
  camera_config.xclk_freq_hz = 20000000;
  camera_config.pixel_format = PIXFORMAT_JPEG;
  camera_config.frame_size = psramFound() ? FRAMESIZE_VGA : FRAMESIZE_QVGA;
  camera_config.jpeg_quality = 12;
  camera_config.fb_count = psramFound() ? 2 : 1;

  esp_err_t err = esp_camera_init(&camera_config);
  if (err != ESP_OK) {
    Serial.printf("Inisialisasi kamera gagal: 0x%x\n", err);
    return;
  }

  WiFi.mode(WIFI_AP);
  if (!WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASSWORD)) {
    Serial.println("Gagal mengaktifkan Wi-Fi AP");
    return;
  }
  Serial.print("Wi-Fi AP aktif. SSID: "); Serial.println(WIFI_AP_SSID);
  Serial.print("Buka browser: http://"); Serial.println(WiFi.softAPIP());
  start_servers();
}

void loop() {
  delay(1000);
}
