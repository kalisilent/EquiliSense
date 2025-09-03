const int DOUT_PINS[4] =  {2, 4, 6, 8};
const int SCK_PINS[4] =  {3, 5, 7, 9};

int bits_list[24];
long tare_offset[4];
long constant[4];

long readSensor(int dout, int sck)
{
  while (digitalRead(dout) == HIGH) {}
  long count = 0;
  long coefficient = 16777216;

  for (int i = 0; i < 24; i++)
  {
    digitalWrite(sck, HIGH);
    delayMicroseconds(1);
    digitalWrite(sck, LOW);
    delayMicroseconds(1);

    if (digitalRead(dout) == HIGH)
    {
      bits_list[i] = 1;
      if (i == 0) {
        count -= coefficient;
      }
      else {
        count += coefficient;
      }
    }
    else
    {
      bits_list[i] = 0;
    }

    coefficient /= 2;
  }

  digitalWrite(sck, HIGH);
  delayMicroseconds(1);
  digitalWrite(sck, LOW);
  delayMicroseconds(1);

  return count;
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++)
  {
    pinMode(DOUT_PINS[i], INPUT);
    pinMode(SCK_PINS[i], OUTPUT);
  }
  Serial.println("Started");
  // Serial.println("Taring...");
  // delay(5000);

  // for (int i = 0; i < 4; i++)
  // {
  //   long sum = 0;
  //   for (int j = 0; j < 100; j++)
  //   {
  //     sum += readSensor(DOUT_PINS[i], SCK_PINS[i]);
  //   }
  //   tare_offset[i] = sum / 100;
  //   sum = 0;
  // }
}

void loop() {
  for (int i = 0; i < 4; i++)
  {
    Serial.print("Sensor_");
    Serial.print(i);
    Serial.print(":");
    // Serial.println((readSensor(DOUT_PINS[i], SCK_PINS[i]) - tare_offset[i]));
    Serial.println(readSensor(DOUT_PINS[i], SCK_PINS[i]));
  }
  // Serial.println("Running");
  // if (Serial.available() > 0)
  // {
  //   String text = Serial.readString();
  //   if (text.startsWith("readSensor")) {
  //     char c = text[11];
  //     int i = c - '0';
  //     Serial.println(readSensor(DOUT_PINS[i-1], SCK_PINS[i-1]));
  //   }
  // }
}
