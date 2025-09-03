const int DOUT_PINS[4] =  {2, 4, 6, 8};
const int SCK_PINS[4] =  {3, 5, 7, 9};

long tare_offsets[4];
long values[4];

long sums[4];

long calibration_map_mins[4];
long calibration_map_maxes[4];

long raw_readings[4];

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
}

void loop() {
  unsigned long timestamp = micros();
  for (int i = 0; i < 4; i++)
  {
    // values[i] = map(readSensor(DOUT_PINS[i], SCK_PINS[i]) - tare_offsets[i], calibration_map_mins[i], calibration_map_maxes[i], 0, 100);
    raw_readings[i] = readSensor(DOUT_PINS[i], SCK_PINS[i]) - tare_offsets[i];
    if (i == 0)
    {
      values[i] = (20000/(1.58*1000000)) * raw_readings[i];
    }
    else if (i == 1)
    {
      values[i] = (20000/(1.68*1000000)) * raw_readings[i];
    }
    else if (i == 2)
    {
      values[i] = (20000/(1.74 * 1000000)) * raw_readings[i];
    }
    else if (i == 3)
    {
      values[i] = (20000/(1.73 * 1000000)) * raw_readings[i];
    }
    else
    {
      values[i] = raw_readings[i];
    }
  }
  Serial.print(timestamp);
  Serial.print(',');
  Serial.print(values[0]);
  Serial.print(',');
  Serial.print(values[1]);
  Serial.print(',');
  Serial.print(values[2]);
  Serial.print(',');
  Serial.println(-values[3]);
}
