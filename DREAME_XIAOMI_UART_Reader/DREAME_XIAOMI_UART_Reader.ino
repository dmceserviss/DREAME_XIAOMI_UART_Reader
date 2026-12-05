Uart PcSerial(PA10, PA9);
Uart RobotSerial(PA3, PA2);

#define BUF_SIZE 256
char lineBuffer[BUF_SIZE];
uint16_t lineIndex = 0;

unsigned long lastBlink = 0;
bool ledState = false;

void setup() {
  pinMode(PC13, OUTPUT);
  digitalWrite(PC13, HIGH);

  PcSerial.begin(115200);
  RobotSerial.begin(115200);

  delay(100);
  while (RobotSerial.available()) {
    RobotSerial.read();
  }

  PcSerial.println(F("\r\n=================================================="));
  PcSerial.println(F("   МОНИТОР DREAME L10 ULTRA ЗАПУЩЕН (PA3 -> PA9)   "));
  PcSerial.println(F("   Синий светодиод мигает = плата работает        "));
  PcSerial.println(F("   Подключите GND и PA3 к роботу и включите его   "));
  PcSerial.println(F("=================================================="));
}

void loop() {
  if (millis() - lastBlink >= 300) {
    lastBlink = millis();
    ledState = !ledState;
    digitalWrite(PC13, ledState ? LOW : HIGH);
  }

  while (RobotSerial.available() > 0) {
    char c = (char)RobotSerial.read();
    PcSerial.write(c);

    if (c == '\n') {
      lineBuffer[lineIndex] = '\0';
      analyzeLogLine(lineBuffer);
      lineIndex = 0;
    } else if (c != '\r' && lineIndex < (BUF_SIZE - 1)) {
      lineBuffer[lineIndex++] = c;
    }
  }
}

void analyzeLogLine(char* line) {
  for (uint16_t i = 0; line[i]; i++) {
    line[i] = tolower((unsigned char)line[i]);
  }

  if (strstr(line, "sboot is starting") != NULL) {
    PcSerial.println(F("\r\n[!] ПОДСКАЗКА: Запущен первичный загрузчик (SBOOT)."));
  }
  else if (strstr(line, "dram") != NULL && (strstr(line, "fail") != NULL || strstr(line, "err") != NULL)) {
    PcSerial.println(F("\r\n[!!!] ОШИБКА: Сбой оперативной памяти (DRAM)."));
  }
  else if (strstr(line, "ubi error") != NULL || strstr(line, "ecc error") != NULL) {
    PcSerial.println(F("\r\n[!!!] ОШИБКА: Повреждение флеш-памяти (NAND/UBI)."));
  }
  else if (strstr(line, "kernel panic") != NULL) {
    PcSerial.println(F("\r\n[!!!] ОШИБКА: Kernel Panic (остановка ядра Linux)."));
  }
  else if (strstr(line, "u-boot") != NULL) {
    PcSerial.println(F("\r\n[OK] ПОДСКАЗКА: Загрузчик U-Boot стартовал!"));
  }
}
