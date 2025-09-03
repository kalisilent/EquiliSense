const int DOUT_PINS[4] =  {2, 4, 6, 8};
const int SCK_PINS[4] =  {3, 5, 7, 9};

long tare_offsets[4];
long values[4];

long sums[4];

long calibration_map_mins[4];
long calibration_map_maxes[4];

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
      if (i == 0) {
        count -= coefficient;
      }
      else {
        count += coefficient;
      }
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

  delay(2000);
  Serial.println("Taring...");

  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 100; j++)
    {
      sums[i] += readSensor(DOUT_PINS[i], SCK_PINS[i]);
      delay(10);
    }
    tare_offsets[i] = sums[i] / 100;
  }

  Serial.println("Taring Complete");

  // Calibration
  for (int i = 0; i < 4; i++)
  {
    Serial.print("Remove any weight from sensor ");
    Serial.println(i+1);
    delay(5000);
    Serial.println("Calibrating min...");
    long min_c = 0;
    for (int j = 0; j < 100; j++)
    {
      min_c += readSensor(DOUT_PINS[i], SCK_PINS[i]) - tare_offsets[i];
    }
    min_c = min_c / 100;
    calibration_map_mins[i] = min_c;
    Serial.println("Calibrated Minimum Value");
    delay(1000);
    Serial.println("Now place a known weight on the sensor");
    delay(5000);
    Serial.println("Calibrating...");
    long max_c = 0;
    for (int j = 0; j < 100; j++)
    {
      max_c += readSensor(DOUT_PINS[i], SCK_PINS[i]) - tare_offsets[i];
    }
    max_c = max_c / 100;
    calibration_map_maxes[i] = max_c;
    Serial.println("Calibrated Maximum Value");
    delay(1000);
  }
}

void loop() {
  unsigned long timestamp = micros();
  for (int i = 0; i < 4; i++)
  {
    values[i] = map(readSensor(DOUT_PINS[i], SCK_PINS[i]) - tare_offsets[i], calibration_map_mins[i], calibration_map_maxes[i], 0, 100);
    // values[i] = readSensor(DOUT_PINS[i], SCK_PINS[i]) - tare_offsets[i];
  }
  Serial.print(timestamp);
  Serial.print(',');
  Serial.print(-values[0]);
  Serial.print(',');
  Serial.print(-values[1]);
  Serial.print(',');
  Serial.print(-values[2]);
  Serial.print(',');
  Serial.println(values[3]);
}
