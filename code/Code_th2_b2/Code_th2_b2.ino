const int BUTTON_PIN = 2;
const int LED_PIN = 13;

// Chế độ hệ thống
bool isConfigMode = true;

// Cấu hình baudrate
const long BAUD_RATES[] = {9600, 115200};
int selectedBaud = 0;  // 0: 9600, 1: 115200

// Xử lý nút nhấn
unsigned long pressStart = 0;
bool isPressed = false;
int pressCount = 0;

// LED
unsigned long ledTimer = 0;
bool ledOn = false;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  
  Serial.begin(9600);
  
  Serial.println("=== CAU HINH UART BAUD ===");
  Serial.println("Nhan nut:");
  Serial.println("  1 lan -> 9600 bps");
  Serial.println("  2 lan -> 115200 bps");
  Serial.println("Giu =>3s de xac nhan");
}

void loop() {
  handleButton();
  updateLED();
  
  // Nhận dữ liệu khi đang vận hành
  if (!isConfigMode && Serial.available()) {
    String data = Serial.readStringUntil('\n');
    Serial.print("Nhan duoc: ");
    Serial.println(data);
  }
}

void handleButton() {
  bool btnState = (digitalRead(BUTTON_PIN) == LOW);
  
  // Bắt đầu nhấn
  if (btnState && !isPressed) {
    isPressed = true;
    pressStart = millis();
  }
  
  // Thả nút - nhấn ngắn
  if (!btnState && isPressed) {
    unsigned long duration = millis() - pressStart;
    
    if (duration < 3000 && isConfigMode) {
      pressCount++;
      
      if (pressCount == 1) {
        selectedBaud = 0;
        Serial.println("\n>>> Chon: 9600 bps");
      } else if (pressCount >= 2) {
        selectedBaud = 1;
        Serial.println(">>> Chon: 115200 bps");
        pressCount = 0;
      }
    }
    
    isPressed = false;
  }
  
  // Nhấn giữ > 3s
  if (isPressed && (millis() - pressStart >= 3000)) {
    isPressed = false;
    
    if (isConfigMode) {
      startRunningMode();
    } else {
      backToConfigMode();
    }
  }
}

void startRunningMode() {
  isConfigMode = false;
  
  // Đổi baudrate
  Serial.end();
  delay(100);
  Serial.begin(BAUD_RATES[selectedBaud]);
  
  Serial.println("\n=== CHE DO VAN HANH ===");
  
  // Hiển thị thông báo với tốc độ baud đang chạy
  if (selectedBaud == 0) {
    Serial.println(">>> Dang chay o Baud: 9600");
  } else {
    Serial.println(">>> Dang chay o Baud: 115200");
  }
  
  Serial.print("Baudrate: ");
  Serial.print(BAUD_RATES[selectedBaud]);
  Serial.println(" bps");
  Serial.println("Giu nut >3s de tro ve cau hinh\n");
  
  digitalWrite(LED_PIN, LOW);
  pressCount = 0;
}

void backToConfigMode() {
  isConfigMode = true;
  
  Serial.println("\n=== TRO VE CAU HINH ===");
  Serial.println("Nhan nut:");
  Serial.println("  1 lan => 9600 bps");
  Serial.println("  2 lan => 115200 bps\n");
  
  pressCount = 0;
}

void updateLED() {
  if (!isConfigMode) return;
  // Tốc độ nhấp nháy
  int interval = (pressCount == 0) ? 200 : 500;
  
  if (millis() - ledTimer >= interval) {
    ledTimer = millis();
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn);
  }
}