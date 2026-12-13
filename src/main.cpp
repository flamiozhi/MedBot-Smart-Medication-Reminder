#define BLYNK_TEMPLATE_ID "TMPL3cuLABOQS"
#define BLYNK_TEMPLATE_NAME "Medbot"
#define BLYNK_FIRMWARE_VERSION "0.1.0"

#define BLYNK_PRINT Serial
#define APP_DEBUG
#define USE_ESP32_DEV_MODULE

#define REED_PIN  33
#define PIN_RED   14
#define PIN_GREEN 12
#define PIN_BLUE  13
#define BUZZER_PIN 2

#define NOTE_C4 262
#define NOTE_E4 330
#define NOTE_G4 392

#define EATNOWORNOEAT 15000

void setColor(int R, int G, int B);
void second_core_functions(void * parameter);

const char * Pacman = "Pacman:d=4,o=5,b=112:32b,32p,32b6,32p,32f#6,32p,32d#6,32p,32b6,32f#6,16p,16d#6,16p,32c6,32p,32c7,32p,32g6,32p,32e6,32p,32c7,32g6,16p,16e6,16p,32b,32p,32b6,32p,32f#6,32p,32d#6,32p,32b6,32f#6,16p,16d#6,16p,32d#6,32e6,32f6,32p,32f6,32f#6,32g6,32p,32g6,32g#6,32a6,32p,32b.6";

#include "BlynkEdgent.h"
#include <time.h>
#include <anyrtttl.h>
#include <binrtttl.h>
#include <pitches.h>

// ===============================
// MEDICATION SCHEDULE
// ===============================

int setHour = -1;
int setMinute = -1;
int setSecond = -1;

bool scheduledDays[7] = {false, false, false, false, false, false, false};

bool medicationAlarmActive = false;

// To prevent the alarm from triggering repeatedly
int lastTriggeredMinute = -1;
int lastTriggeredDay = -1;

bool medicineMissed = false;
unsigned long medicine_time = 0;


// ===============================
// BLYNK CONNECTED
// ===============================

BLYNK_CONNECTED()
{
  Blynk.sendInternal("rtc", "sync");
}


// ===============================
// GET MEDICATION TIME FROM V1
// ===============================

BLYNK_WRITE(V1)
{
  TimeInputParam t(param);

  if (t.hasStartTime())
  {
    setHour = t.getStartHour();
    setMinute = t.getStartMinute();
    setSecond = t.getStartSecond();

    Serial.println("===== MEDICATION SCHEDULE =====");

    Serial.print("Time: ");
    Serial.print(setHour);
    Serial.print(":");
    Serial.print(setMinute);
    Serial.print(":");
    Serial.println(setSecond);
  }

  // Clear previous schedule
  for (int i = 0; i < 7; i++)
  {
    scheduledDays[i] = false;
  }

  // Blynk:
  // 1 = Monday
  // 2 = Tuesday
  // 3 = Wednesday
  // 4 = Thursday
  // 5 = Friday
  // 6 = Saturday
  // 7 = Sunday

  for (int i = 1; i <= 7; i++)
  {
    if (t.isWeekdaySelected(i))
    {
      int espDay;

      if (i == 7)
        espDay = 0;       // Sunday
      else
        espDay = i;       // Monday=1 ... Saturday=6

      scheduledDays[espDay] = true;

      Serial.print("Blynk day ");
      Serial.print(i);
      Serial.print(" -> ESP32 day ");
      Serial.println(espDay);
    }
  }

  Serial.println("==============================");
}

BLYNK_WRITE(V0) {   
  // Called when virtual pin V2 is updated from the Blynk.App
  // V2 is a datastream of data type String assigned to a   
  // Blynk.App ZeRGBa widget.
  int r = param[0].asInt();
  int g = param[1].asInt();
  int b = param[2].asInt();

  setColor(r, g, b);
} // BLYNK_WRITE(V2)

// ===============================
// BLYNK RTC
// ===============================

BLYNK_WRITE(InternalPinRTC)
{
  time_t unixTime = param.asLong();

  // Set ESP32 system clock
  struct timeval tv;
  tv.tv_sec = unixTime;
  tv.tv_usec = 0;

  settimeofday(&tv, NULL);

  Serial.println("RTC synchronized!");
}


// ===============================
// MEDICINE ALARM FUNCTION
// ===============================

void triggerMedicineAlarm()
{
  medicationAlarmActive = true;

  Serial.println("********************************");
  Serial.println("       MEDICINE TIME!");
  Serial.println("********************************");

  medicine_time = millis();

  Blynk.virtualWrite(V2, 1);
  delay(1000);
  Blynk.virtualWrite(V2, 0);
}

void checkReedSensor()
{
  int reedState = digitalRead(REED_PIN);

  //Serial.print("Reed State: ");
  //Serial.println(reedState);

  if(medicationAlarmActive && reedState == HIGH)
  {

    medicationAlarmActive = false;

    Serial.println("==============================");
    Serial.println("MEDICINE DETECTED!");
    Serial.println("REED = 0");
    Serial.println("ALARM OFF");
    Serial.println("==============================");
    Blynk.virtualWrite(V4, 1);
    delay(1000);
    Blynk.virtualWrite(V4, 0);
  }

  if(medicineMissed && reedState == HIGH)
  {
    medicineMissed = false;

    Serial.println("==============================");
    Serial.println("U MAY EAT NOW!");
    Serial.println("==============================");
    Blynk.virtualWrite(V4, 1);
    delay(1000);
    Blynk.virtualWrite(V4, 0);
  }
}
// ===============================
// CHECK MEDICATION TIME
// ===============================

void checkMedicationTime()
{
  time_t now = time(nullptr);

  struct tm timeInfo;
  localtime_r(&now, &timeInfo);

  int currentHour = timeInfo.tm_hour;
  int currentMinute = timeInfo.tm_min;
  int currentDay = timeInfo.tm_wday;

  // ===============================
  // CHECK IF TODAY IS SCHEDULED
  // ===============================

  if (!scheduledDays[currentDay])
    return;

  // ===============================
  // CHECK MEDICATION TIME
  // ===============================

  if (currentHour == setHour &&
      currentMinute == setMinute)
  {
    if (lastTriggeredMinute != currentMinute ||
        lastTriggeredDay != currentDay)
    {
      triggerMedicineAlarm();

      lastTriggeredMinute = currentMinute;
      lastTriggeredDay = currentDay;
    }
  }
}

void setColor(int R, int G, int B) {
  analogWrite(PIN_RED,   map(R, 0, 255, 255, 0));
  analogWrite(PIN_GREEN, map(G, 0, 255, 255, 0));
  analogWrite(PIN_BLUE,  map(B, 0, 255, 255, 0));
}

// ===============================
// SETUP
// ===============================

void setup()
{
  Serial.begin(115200);
  
  xTaskCreate(
    second_core_functions,/* Task function. */
    "SECOND_CORE",        /* String with name of task. */
    8192,                /* Stack size in bytes. */
    NULL,                 /* Parameter passed as input of the task */
    1,                    /* Priority of the task. */
    NULL                 /* Task handle. */
  ); 

  pinMode(REED_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  BlynkEdgent.begin();
}


// ===============================
// LOOP
// ===============================

void loop()
{
  BlynkEdgent.run();

  checkMedicationTime();
  checkReedSensor();

  if(medicationAlarmActive && millis() - medicine_time > EATNOWORNOEAT && !medicineMissed) //no eat go away
  {
    medicineMissed = true;
    Blynk.virtualWrite(V3, 1);
    delay(1000);
    Blynk.virtualWrite(V3, 0);
  }

  if(medicationAlarmActive && !medicineMissed) //eat now
  {
    setColor(0, 255, 0);
    if(!anyrtttl::nonblocking::isPlaying())
    {
      anyrtttl::nonblocking::begin(BUZZER_PIN, Pacman);
    }
    delay(500);
    setColor(0, 0, 0);
    delay(500);
  }
  else if(medicationAlarmActive && medicineMissed) //medicine missed
  {
    setColor(255, 0, 0);
    delay(500);
    setColor(0, 0, 0);
    delay(500);
  }
  else // medicine taken
  {
    setColor(0, 0, 255);
    delay(500);
    setColor(0, 0, 0);
    delay(2000);
  }
}

void second_core_functions(void * parameter) {

  while(true)
  {
    if(anyrtttl::nonblocking::isPlaying()) anyrtttl::nonblocking::play();
    vTaskDelay(10 / portTICK_PERIOD_MS);
  } 
}
