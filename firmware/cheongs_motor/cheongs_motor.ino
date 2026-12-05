#include <WiFi.h>

// 1. Wi-Fi 設定
const char* ssid = "Suzannya";         
const char* password = "suzanna11111111"; 

// 2. 定義 3 組馬達腳位
const int stepPin1 = 19; // 馬達 1: 體溫計機構
const int dirPin1  = 21;

const int stepPin2 = 18; // 馬達 2: 傷口包紮/處理機構
const int dirPin2  = 5;

const int stepPin3 = 17; // 馬達 3: 輔助監測/給藥機構CSKPHC_AI_LAB
const int dirPin3  = 16;

// 3. 轉動步數與延遲設定 (若有 16 細分可改為 3200)
const int stepsPerRev = 200; 
const int pulseDelay = 2500; 

WiFiServer server(80);

// 通用馬達驅動函式
void runMotor(int stepPin, int dirPin, int dir, const char* info) {
  Serial.print("執行指令: ");
  Serial.println(info);

  digitalWrite(dirPin, dir);
  for (int i = 0; i < stepsPerRev; i++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(pulseDelay);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(pulseDelay);
  }
  Serial.println("轉動完成！\n");
}

void setup() {
  Serial.begin(115200);

  // 初始化腳位
  pinMode(stepPin1, OUTPUT);
  pinMode(dirPin1, OUTPUT);
  pinMode(stepPin2, OUTPUT);
  pinMode(dirPin2, OUTPUT);
  pinMode(stepPin3, OUTPUT);
  pinMode(dirPin3, OUTPUT);

  digitalWrite(stepPin1, LOW);
  digitalWrite(dirPin1, LOW);
  digitalWrite(stepPin2, LOW);
  digitalWrite(dirPin2, LOW);
  digitalWrite(stepPin3, LOW);
  digitalWrite(dirPin3, LOW);

  // 連線 Wi-Fi
  Serial.print("連線至 Wi-Fi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi 連線成功！");
  Serial.print("請在瀏覽器輸入控制網址: http://");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    String currentLine = "";
    String requestString = "";

    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        requestString += c;

        if (c == '\n') {
          if (currentLine.length() == 0) {

            // --- 判斷 API 請求 ---
            
            // 馬達 1: 體溫計 (方向已對調: 正轉為 LOW, 反轉為 HIGH)
            if (requestString.indexOf("GET /m1/fwd") != -1) {
              client.println("HTTP/1.1 200 OK\nContent-type:text/plain\n\nOK");
              client.stop();
              runMotor(stepPin1, dirPin1, LOW, "Motor 1 (Thermometer) - FWD");
              break;
            } else if (requestString.indexOf("GET /m1/rev") != -1) {
              client.println("HTTP/1.1 200 OK\nContent-type:text/plain\n\nOK");
              client.stop();
              runMotor(stepPin1, dirPin1, HIGH, "Motor 1 (Thermometer) - REV");
              break;
            }

            // 馬達 2: 傷口處理機構 (方向已對調: 正轉為 LOW, 反轉為 HIGH)
            else if (requestString.indexOf("GET /m2/fwd") != -1) {
              client.println("HTTP/1.1 200 OK\nContent-type:text/plain\n\nOK");
              client.stop();
              runMotor(stepPin2, dirPin2, LOW, "Motor 2 (Wound Care) - FWD");
              break;
            } else if (requestString.indexOf("GET /m2/rev") != -1) {
              client.println("HTTP/1.1 200 OK\nContent-type:text/plain\n\nOK");
              client.stop();
              runMotor(stepPin2, dirPin2, HIGH, "Motor 2 (Wound Care) - REV");
              break;
            }

            // 馬達 3: 輔助監測機構 (方向已對調: 正轉改為 LOW, 反轉改為 HIGH)
            else if (requestString.indexOf("GET /m3/fwd") != -1) {
              client.println("HTTP/1.1 200 OK\nContent-type:text/plain\n\nOK");
              client.stop();
              runMotor(stepPin3, dirPin3, LOW, "Motor 3 (Monitor) - FWD");
              break;
            } else if (requestString.indexOf("GET /m3/rev") != -1) {
              client.println("HTTP/1.1 200 OK\nContent-type:text/plain\n\nOK");
              client.stop();
              runMotor(stepPin3, dirPin3, HIGH, "Motor 3 (Monitor) - REV");
              break;
            }

            // --- 網頁控制介面 ---
            else {
              client.println("HTTP/1.1 200 OK");
              client.println("Content-type:text/html; charset=UTF-8\nConnection: close\n");
              client.println("<!DOCTYPE html><html><head><meta charset=\"UTF-8\">");
              client.println("<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
              client.println("<title>多馬達情境測試儀表板</title>");
              client.println("<style>");
              client.println("body { font-family: -apple-system, BlinkMacSystemFont, sans-serif; text-align: center; margin: 20px 10px; background: #eef2f6; }");
              client.println(".panel { max-width: 420px; margin: 0 auto; }");
              client.println(".card { background: white; padding: 20px; margin-bottom: 16px; border-radius: 14px; box-shadow: 0 4px 12px rgba(0,0,0,0.06); text-align: left; }");
              client.println(".card h3 { margin: 0 0 12px 0; font-size: 18px; color: #1e293b; display: flex; align-items: center; justify-content: space-between; }");
              client.println(".badge { font-size: 12px; padding: 4px 8px; border-radius: 6px; font-weight: bold; }");
              client.println(".badge-m1 { background: #fee2e2; color: #b91c1c; }");
              client.println(".badge-m2 { background: #fef3c7; color: #b45309; }");
              client.println(".badge-m3 { background: #dbeafe; color: #1d4ed8; }");
              client.println(".btn-group { display: flex; gap: 10px; }");
              client.println("button { flex: 1; padding: 12px; font-size: 15px; font-weight: bold; border: none; border-radius: 8px; cursor: pointer; transition: 0.1s; color: white; }");
              client.println("button:active { transform: scale(0.96); opacity: 0.85; }");
              client.println(".btn-fwd { background: #10b981; }");
              client.println(".btn-rev { background: #64748b; }");
              client.println("</style></head><body>");
              
              client.println("<div class=\"panel\">");
              client.println("<h2 style=\"color:#0f172a;\">多馬達情境測試控制台</h2>");
              
              // 卡片 1: 體溫計機構
              client.println("<div class=\"card\">");
              client.println("<h3>馬達 1：體溫計機構 <span class=\"badge badge-m1\">D19 / D21</span></h3>");
              client.println("<div class=\"btn-group\">");
              client.println("<button class=\"btn-fwd\" onclick=\"sendCmd('m1/fwd')\">正轉測試 ↻</button>");
              client.println("<button class=\"btn-rev\" onclick=\"sendCmd('m1/rev')\">反轉測試 ↺</button>");
              client.println("</div></div>");

              // 卡片 2: 傷口管理機構
              client.println("<div class=\"card\">");
              client.println("<h3>馬達 2：傷口管理/包紮機構 <span class=\"badge badge-m2\">D18 / D5</span></h3>");
              client.println("<div class=\"btn-group\">");
              client.println("<button class=\"btn-fwd\" onclick=\"sendCmd('m2/fwd')\">正轉測試 ↻</button>");
              client.println("<button class=\"btn-rev\" onclick=\"sendCmd('m2/rev')\">反轉測試 ↺</button>");
              client.println("</div></div>");

              // 卡片 3: 輔助監測機構
              client.println("<div class=\"card\">");
              client.println("<h3>馬達 3：輔助監測/用藥提醒 <span class=\"badge badge-m3\">D17 / D16</span></h3>");
              client.println("<div class=\"btn-group\">");
              client.println("<button class=\"btn-fwd\" onclick=\"sendCmd('m3/fwd')\">正轉測試 ↻</button>");
              client.println("<button class=\"btn-rev\" onclick=\"sendCmd('m3/rev')\">反轉測試 ↺</button>");
              client.println("</div></div>");

              client.println("</div>");

              // JavaScript 發送非同步指令
              client.println("<script>");
              client.println("function sendCmd(path) {");
              client.println("  fetch('/' + path);");
              client.println("}");
              client.println("</script>");
              client.println("</body></html>");
              break;
            }
          } else {
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }
    client.stop();
  }
}
