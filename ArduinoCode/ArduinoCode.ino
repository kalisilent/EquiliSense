const int DOUT_PINS[4] =  {2, 4, 6, 8};
const int SCK_PINS[4] =  {3, 5, 7, 9};

long tare_offset = 0;
int bits_list[24];
long constant = 0;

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
  Serial.println("Taring...");
  delay(5000);

  // long sum = 0;
  // for (int i = 0; i < 100; i++) {
  //   sum += readSensor();
  // }
  // tare_offset = sum/100;
  // sum = 0;
  // for (int i = 0; i < 100; i++) {
  //   sum += (-readSensor() + tare_offset);
  // }
  // constant = sum/100; 
}

void loop() {
  // long value = (-readSensor() + tare_offset) / constant;
  // Serial.println(readSensor());
  for (int i = 0; i < 4; i++)
  {
    Serial.print("Sensor_");
    Serial.print(i);
    Serial.print(":");
    Serial.println(readSensor(DOUT_PINS[i], SCK_PINS[i]));
  }
}
