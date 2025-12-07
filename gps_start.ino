#include <SoftwareSerial.h>
#include <TinyGPS++.h>

// GPS wiring:
// GPS TX -> D2 (ESP RX)
// GPS RX -> D1 (ESP TX)

static const int RXPin = D2;
static const int TXPin = D1;
static const uint32_t GPSBaud = 9600;

TinyGPSPlus gps;
SoftwareSerial ss(RXPin, TXPin);  // Compatible with ESP8266 Core 3.1.2

void setup()
{
  delay(1000);
  Serial.begin(115200);
  ss.begin(GPSBaud);

  Serial.println("GPS Status Monitor Start...");
}

void loop()
{
  // Feed GPS data to TinyGPS++
  while (ss.available() > 0)
  {
    gps.encode(ss.read());
  }

  // Print data every 1 second
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 1000)
  {
    lastPrint = millis();

    Serial.println("--------------- GPS STATUS ---------------");

    // Satellites count
    Serial.print("Satellites: ");
    if (gps.satellites.isValid())
      Serial.println(gps.satellites.value());
    else
      Serial.println("No data");

    // HDOP (quality of signal)
    Serial.print("HDOP (quality): ");
    if (gps.hdop.isValid())
      Serial.println(gps.hdop.hdop());
    else
      Serial.println("No data");

    // Fix status
    Serial.print("Fix: ");
    if (gps.location.isValid())
      Serial.println("YES");
    else
      Serial.println("NO");

    // Latitude / Longitude
    Serial.print("Location: ");
    if (gps.location.isValid())
    {
      Serial.print(gps.location.lat(), 6);
      Serial.print(", ");
      Serial.println(gps.location.lng(), 6);
    }
    else
    {
      Serial.println("Not available");
    }

    // Altitude
    Serial.print("Altitude: ");
    if (gps.altitude.isValid())
    {
      Serial.print(gps.altitude.meters());
      Serial.println(" m");
    }
    else
    {
      Serial.println("Not available");
    }

    // Speed
    Serial.print("Speed: ");
    if (gps.speed.isValid())
    {
      Serial.print(gps.speed.kmph());
      Serial.println(" km/h");
    }
    else
    {
      Serial.println("Not available");
    }

    // Date and time
    Serial.print("Date: ");
    if (gps.date.isValid())
    {
      Serial.print(gps.date.year());
      Serial.print("/");
      Serial.print(gps.date.month());
      Serial.print("/");
      Serial.println(gps.date.day());
    }
    else
    {
      Serial.println("Not available");
    }

    Serial.print("Time: ");
    if (gps.time.isValid())
    {
      Serial.printf("%02d:%02d:%02d\n",
                    gps.time.hour(),
                    gps.time.minute(),
                    gps.time.second());
    }
    else
    {
      Serial.println("Not available");
    }

    Serial.println("------------------------------------------\n");
  }
}
