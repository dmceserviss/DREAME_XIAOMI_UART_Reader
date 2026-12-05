// В ядре STM32 3.1.0 для аппаратного UART на пинах PA3 (RX) и PA2 (TX) используется класс Uart
Uart RobotSerial(PA3, PA2);

#define BUF_SIZE 256
char lineBuffer[BUF_SIZE];
uint16_t lineIndex = 0;

unsigned long lastBlink = 0;
bool ledState = false;

void setup() {
  pinMode(PC13, OUTPUT);
  digitalWrite(PC13, HIGH);

  // Встроенный USB-порт платы STM32 (связь с ПК)
  Serial.begin(115200);
  // Порт для подключения к роботу (PA3 = RX, PA2 = TX)
  RobotSerial.begin(115200);

  // Ждем открытия монитора порта на ПК (до 3 секунд)
  unsigned long startWait = millis();
  while (!Serial && (millis() - startWait < 3000)) {
    delay(10);
  }

  while (RobotSerial.available()) {
    RobotSerial.read();
  }

  Serial.println(F("\r\n=================================================="));
  Serial.println(F("   МОНИТОР DREAME L10 ULTRA ЗАПУЩЕН (PA3 -> USB)   "));
  Serial.println(F("   Синий светодиод мигает = плата работает        "));
  Serial.println(F("   Подключите GND и PA3 к роботу и включите его   "));
  Serial.println(F("=================================================="));
}

void loop() {
  if (millis() - lastBlink >= 300) {
    lastBlink = millis();
    ledState = !ledState;
    digitalWrite(PC13, ledState ? LOW : HIGH);
  }

  // Чтение логов от робота и отправка в ПК по USB
  while (RobotSerial.available() > 0) {
    char c = (char)RobotSerial.read();
    Serial.write(c);

    if (c == '\n') {
      lineBuffer[lineIndex] = '\0';
      analyzeLogLine(lineBuffer);
      lineIndex = 0;
    } else if (c != '\r' && lineIndex < (BUF_SIZE - 1)) {
      lineBuffer[lineIndex++] = c;
    }
  }

  // Передача команд с клавиатуры ПК в консоль робота
  while (Serial.available() > 0) {
    RobotSerial.write(Serial.read());
  }
}

void analyzeLogLine(char* line) {
  for (uint16_t i = 0; line[i]; i++) {
    line[i] = tolower((unsigned char)line[i]);
  }

  if (strstr(line, "sboot is starting") != NULL) {
    Serial.println(F("\r\n[!] ПОДСКАЗКА: Запущен первичный загрузчик (SBOOT)."));
  }
  else if (strstr(line, "dram") != NULL && (strstr(line, "fail") != NULL || strstr(line, "err") != NULL)) {
    Serial.println(F("\r\n[!!!] ОШИБКА: Сбой оперативной памяти (DRAM)."));
  }
  else if (strstr(line, "ubi error") != NULL || strstr(line, "ecc error") != NULL) {
    Serial.println(F("\r\n[!!!] ОШИБКА: Повреждение флеш-памяти (NAND/UBI)."));
  }
  else if (strstr(line, "kernel panic") != NULL) {
    Serial.println(F("\r\n[!!!] ОШИБКА: Kernel Panic (остановка ядра Linux)."));
  }
  else if (strstr(line, "u-boot") != NULL) {
    Serial.println(F("\r\n[OK] ПОДСКАЗКА: Загрузчик U-Boot стартовал!"));
  }
}
