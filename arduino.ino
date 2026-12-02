const int RELAY_PIN = 2;

// Reed switch cửa
const int DOOR1_PIN = 3;
const int DOOR2_PIN = 4;

const int SENSOR_PINS[30] = {
   5, 6, 7, 8, 9, 10, 11, 12,
  13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
  23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34
};

const int SENSOR_COUNT = 30;

int previousState[SENSOR_COUNT];

bool relayOn = false;
unsigned long relayStartTime = 0;

// Trạng thái cửa trước đó
bool previousDoorClosed = false;

void sendSensorStatus()
{
  for (int i = 0; i < SENSOR_COUNT; i++)
  {
    Serial.print("S");
    Serial.print(i + 1);
    Serial.print("=");

    Serial.print(previousState[i] == LOW ? 1 : 0);

    if (i < SENSOR_COUNT - 1)
    {
      Serial.print(",");
    }
  }

  Serial.println();
}

void setup()
{
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  // Reed switch
  pinMode(DOOR1_PIN, INPUT_PULLUP);
  pinMode(DOOR2_PIN, INPUT_PULLUP);

  for (int i = 0; i < SENSOR_COUNT; i++)
  {
    pinMode(SENSOR_PINS[i], INPUT_PULLUP);
    previousState[i] = digitalRead(SENSOR_PINS[i]);
  }

  // Trạng thái cửa ban đầu
  previousDoorClosed =
      (digitalRead(DOOR1_PIN) == LOW &&
       digitalRead(DOOR2_PIN) == LOW);

  sendSensorStatus();
}

void loop()
{
  // Nhận lệnh từ Raspberry
  if (Serial.available())
  {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd == "OPEN")
    {
      digitalWrite(RELAY_PIN, HIGH);
      relayOn = true;
      relayStartTime = millis();
    }
  }

  // Tự OFF relay sau 10 giây
  // if (relayOn && millis() - relayStartTime >= 10000)
  // {
  //   digitalWrite(RELAY_PIN, LOW);
  //   relayOn = false;
  // }

  // Kiểm tra trạng thái cửa
  bool doorClosed =
      (digitalRead(DOOR1_PIN) == LOW &&
       digitalRead(DOOR2_PIN) == LOW);

  
  if (doorClosed && !previousDoorClosed)
  {
    Serial.println("CLOSED");
    delay(20);
    digitalWrite(RELAY_PIN, LOW);
    relayOn = false;
    
  }

  previousDoorClosed = doorClosed;

  bool changed = false;

  // Kiểm tra thay đổi sensor
  for (int i = 0; i < SENSOR_COUNT; i++)
  {
    int currentState = digitalRead(SENSOR_PINS[i]);

    if (currentState != previousState[i])
    {
      previousState[i] = currentState;
      changed = true;
    }
  }

  // Chỉ gửi khi có thay đổi
  if (changed)
  {
    sendSensorStatus();
  }
  delay(20);
}
